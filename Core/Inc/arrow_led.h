#ifndef __ARROW_LED_H
#define __ARROW_LED_H

#include "stm32f10x.h"

/* ============================================================
 * 硬件引脚定义 — 7个LED, 连接到 PA0~PA6
 * ============================================================
 * 物理布局 (菱形排列, 中心为LED_C):
 *
 *           ● LED_N    (PA0 — 北/上)
 *     ● LED_NW  ● LED_NE   (PA1/PA2 — 西北/东北)
 *     ● LED_W   ● LED_C  ● LED_E  (PA3/PA4/PA5 — 西/中/东)
 *           ● LED_S    (PA6 — 南/下)
 *
 * 共计 7 颗 LED, 可组合出 ↑ ↓ ← → 四个方向的箭头指示
 * ============================================================ */
#define LED_PORT            GPIOA

#define LED_PIN_N           (1 << 0)   /* PA0 上 */
#define LED_PIN_NW          (1 << 1)   /* PA1 左上 */
#define LED_PIN_NE          (1 << 2)   /* PA2 右上 */
#define LED_PIN_W           (1 << 3)   /* PA3 左 */
#define LED_PIN_C           (1 << 4)   /* PA4 中心 */
#define LED_PIN_E           (1 << 5)   /* PA5 右 */
#define LED_PIN_S           (1 << 6)   /* PA6 下 */

#define LED_ALL             0x007F     /* PA0~PA6 7个引脚 */

/* 箭头方向 */
typedef enum {
    ARROW_UP    = 0,
    ARROW_DOWN  = 1,
    ARROW_LEFT  = 2,
    ARROW_RIGHT = 3,
    ARROW_OFF   = 4
} ArrowDir;

/* ============================================================
 * 每个方向的 4 帧动画序列 (每帧 = 该帧要点亮的 LED 位掩码)
 * 逐帧滚动产生方向流动感
 * ============================================================ */
#define ANIM_FRAMES  4

/* ↑ 上箭头: 底部 → 顶部 流动 */
#define ARROW_UP_FRAME0      (LED_PIN_S)
#define ARROW_UP_FRAME1      (LED_PIN_W | LED_PIN_C | LED_PIN_E)
#define ARROW_UP_FRAME2      (LED_PIN_NW | LED_PIN_C | LED_PIN_NE)
#define ARROW_UP_FRAME3      (LED_PIN_N | LED_PIN_NW | LED_PIN_NE)

/* ↓ 下箭头: 顶部 → 底部 流动 */
#define ARROW_DOWN_FRAME0    (LED_PIN_N)
#define ARROW_DOWN_FRAME1    (LED_PIN_NW | LED_PIN_C | LED_PIN_NE)
#define ARROW_DOWN_FRAME2    (LED_PIN_W | LED_PIN_C | LED_PIN_E)
#define ARROW_DOWN_FRAME3    (LED_PIN_S | LED_PIN_W | LED_PIN_E)

/* ← 左箭头: 右侧 → 左侧 流动 */
#define ARROW_LEFT_FRAME0    (LED_PIN_E)
#define ARROW_LEFT_FRAME1    (LED_PIN_NE | LED_PIN_C | LED_PIN_S)
#define ARROW_LEFT_FRAME2    (LED_PIN_N | LED_PIN_C | LED_PIN_S)
#define ARROW_LEFT_FRAME3    (LED_PIN_W | LED_PIN_NW)

/* → 右箭头: 左侧 → 右侧 流动 */
#define ARROW_RIGHT_FRAME0   (LED_PIN_W)
#define ARROW_RIGHT_FRAME1   (LED_PIN_NW | LED_PIN_C | LED_PIN_S)
#define ARROW_RIGHT_FRAME2   (LED_PIN_N | LED_PIN_C | LED_PIN_S)
#define ARROW_RIGHT_FRAME3   (LED_PIN_E | LED_PIN_NE)

/* ============================================================
 * API 函数
 * ============================================================ */
void  ArrowLED_Init(void);                     /* 初始化 GPIO */
void  ArrowLED_SetDir(ArrowDir dir);           /* 切换方向 */
void  ArrowLED_Tick(void);                     /* 动画帧步进, 需每ms调用 */
void  ArrowLED_SetSpeed(uint16_t msPerFrame);  /* 调速, ms/帧 */
void  ArrowLED_Off(void);                      /* 全灭 */

#endif /* __ARROW_LED_H */
