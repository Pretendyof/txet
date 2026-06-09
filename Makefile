# ================================================================
#  箭头指示灯 — STM32F103C8T6  (arm-none-eabi-gcc)
# ================================================================
TARGET   := arrow_led
MCU      := cortex-m3
CHIP     := STM32F103xB

# --- 工具链 (Windows 下使用 arm-gnu-toolchain) ---
CC       := arm-none-eabi-gcc
AS       := arm-none-eabi-as
LD       := arm-none-eabi-gcc
OBJCOPY  := arm-none-eabi-objcopy
SIZE     := arm-none-eabi-size

# --- 源文件 ---
C_SRCS   := Core/Src/main.c         \
            Core/Src/arrow_led.c    \
            Core/Src/system_stm32f10x.c

ASM_SRCS := startup_stm32f103xb.s

# --- 头文件路径 ---
INC_DIRS := -I Core/Inc

# --- 编译选项 ---
CFLAGS   := -mcpu=$(MCU) -mthumb -mfloat-abi=soft
CFLAGS   += -O2 -g -Wall -Wextra
CFLAGS   += -D$(CHIP) -DSTM32F10X_MD
CFLAGS   += $(INC_DIRS)
CFLAGS   += -fdata-sections -ffunction-sections

# --- 汇编选项 ---
ASFLAGS  := -mcpu=$(MCU) -mthumb -mfloat-abi=soft

# --- 链接选项 ---
LDFLAGS  := -mcpu=$(MCU) -mthumb -mfloat-abi=soft
LDFLAGS  += -specs=nosys.specs -specs=nano.specs
LDFLAGS  += -T STM32F103C8Tx_FLASH.ld
LDFLAGS  += -Wl,--gc-sections -Wl,-Map=$(TARGET).map

# --- 产物 ---
OBJ_DIR  := build
C_OBJS   := $(addprefix $(OBJ_DIR)/, $(notdir $(C_SRCS:.c=.o)))
ASM_OBJS := $(addprefix $(OBJ_DIR)/, $(notdir $(ASM_SRCS:.s=.o)))
OBJS     := $(ASM_OBJS) $(C_OBJS)

# ============================================================
#  构建规则
# ============================================================
.PHONY: all clean flash

all: $(TARGET).elf $(TARGET).hex $(TARGET).bin
	@$(SIZE) $(TARGET).elf
	@echo [OK] Build complete: $(TARGET).hex, $(TARGET).bin

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: Core/Src/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.s | $(OBJ_DIR)
	$(AS) $(ASFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -o $@

%.hex: %.elf
	$(OBJCOPY) -O ihex $< $@

%.bin: %.elf
	$(OBJCOPY) -O binary $< $@

# --- 烧录 (ST-Link / OpenOCD) ---
flash: $(TARGET).bin
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
	        -c "init" -c "halt" \
	        -c "flash write_image erase $(TARGET).bin 0x08000000" \
	        -c "reset run" -c "shutdown"

# --- 清理 ---
clean:
	rm -rf $(OBJ_DIR) $(TARGET).elf $(TARGET).hex $(TARGET).bin $(TARGET).map
