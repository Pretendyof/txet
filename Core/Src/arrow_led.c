#include "arrow_led.h"

/* 每个方向的4帧动画序列 */
static const uint16_t anim_frames[4][ANIM_FRAMES] = {
    /* ARROW_UP */
    { ARROW_UP_FRAME0,    ARROW_UP_FRAME1,
      ARROW_UP_FRAME2,    ARROW_UP_FRAME3    },
    /* ARROW_DOWN */
    { ARROW_DOWN_FRAME0,  ARROW_DOWN_FRAME1,
      ARROW_DOWN_FRAME2,  ARROW_DOWN_FRAME3  },
    /* ARROW_LEFT */
    { ARROW_LEFT_FRAME0,  ARROW_LEFT_FRAME1,
      ARROW_LEFT_FRAME2,  ARROW_LEFT_FRAME3  },
    /* ARROW_RIGHT */
    { ARROW_RIGHT_FRAME0, ARROW_RIGHT_FRAME1,
      ARROW_RIGHT_FRAME2, ARROW_RIGHT_FRAME3 },
};

static ArrowDir current_dir  = ARROW_OFF;  /* 当前方向 */
static uint8_t  frame_idx    = 0;          /* 当前帧 0..3 */
static uint16_t tick_period  = 120;        /* 每帧毫秒, 默认120ms */
static uint32_t tick_counter = 0;          /* 毫秒计数器 */

/* ============================================================
 * GPIO 初始化 — PA0~PA6 推挽输出, 50MHz (裸寄存器操作)
 * ============================================================ */
void ArrowLED_Init(void)
{
    /* 使能 GPIOA 时钟 (APB2 总线) */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    /*
     * CRL 控制 PA0~PA7, 每引脚4位: [CNF1:CNF0:MODE1:MODE0]
     * 推挽输出50MHz = 0b0011 = 0x3
     * PA0~PA6 设为 0x3, PA7 保持默认 (0x4 = 浮空输入)
     */
    GPIOA->CRL = (GPIOA->CRL & 0xF0000000) | 0x03333333;

    /* 初始全灭 */
    GPIOA->BRR = LED_ALL;
}

/* ============================================================
 * 切换箭头方向
 * ============================================================ */
void ArrowLED_SetDir(ArrowDir dir)
{
    current_dir  = dir;
    frame_idx    = 0;
    tick_counter = 0;

    if (dir == ARROW_OFF) {
        GPIOA->BRR = LED_ALL;
    }
}

/* ============================================================
 * 每毫秒调用一次 (放在 SysTick 中断或主循环定时器中)
 * 按 tick_period 节拍推进动画帧
 * ============================================================ */
void ArrowLED_Tick(void)
{
    if (current_dir >= ARROW_OFF) return;

    tick_counter++;
    if (tick_counter >= tick_period) {
        tick_counter = 0;

        /* 先关全部, 再亮当前帧 */
        GPIOA->BRR  = LED_ALL;
        GPIOA->BSRR = anim_frames[current_dir][frame_idx];

        /* 循环 0 → 1 → 2 → 3 → 0 ... */
        frame_idx++;
        if (frame_idx >= ANIM_FRAMES) {
            frame_idx = 0;
        }
    }
}

/* ============================================================
 * 调整动画速度
 * ============================================================ */
void ArrowLED_SetSpeed(uint16_t msPerFrame)
{
    if (msPerFrame < 20)  msPerFrame = 20;
    if (msPerFrame > 2000) msPerFrame = 2000;
    tick_period = msPerFrame;
}

/* ============================================================
 * 全灭所有LED
 * ============================================================ */
void ArrowLED_Off(void)
{
    current_dir = ARROW_OFF;
    GPIOA->BRR = LED_ALL;
}
