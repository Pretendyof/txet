#include "arrow_led.h"

volatile uint32_t sys_tick_ms = 0;   /* 毫秒计数器, SysTick中断递增 */

/* SysTick 中断 — 每1ms触发一次 */
void SysTick_Handler(void)
{
    sys_tick_ms++;
    ArrowLED_Tick();   /* 驱动动画 */
}

/* 简易毫秒延时 (在SysTick启动前使用) */
static void delay_ms(uint32_t ms)
{
    uint32_t start = sys_tick_ms;
    while ((sys_tick_ms - start) < ms);
}

/* ============================================================
 * 主函数 — 循环展示四个方向的箭头
 * ============================================================ */
int main(void)
{
    /* 初始化 SysTick, 1ms 中断间隔 (使用8MHz HSI时钟) */
    if (SysTick_Config(SystemCoreClock / 1000)) {
        while (1);  /* 配置失败则卡死 */
    }

    ArrowLED_Init();
    ArrowLED_SetSpeed(120);  /* 120ms/帧, 4帧循环 ≈ 480ms 一个动画周期 */

    while (1)
    {
        /* --- 向上箭头 ↑ (2秒) --- */
        ArrowLED_SetDir(ARROW_UP);
        delay_ms(2000);

        /* --- 向下箭头 ↓ (2秒) --- */
        ArrowLED_SetDir(ARROW_DOWN);
        delay_ms(2000);

        /* --- 向左箭头 ← (2秒) --- */
        ArrowLED_SetDir(ARROW_LEFT);
        delay_ms(2000);

        /* --- 向右箭头 → (2秒) --- */
        ArrowLED_SetDir(ARROW_RIGHT);
        delay_ms(2000);

        /* --- 全灭停顿 (500ms) --- */
        ArrowLED_Off();
        delay_ms(500);
    }
}
