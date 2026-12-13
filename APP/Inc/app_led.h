/* app_led.h —— 板载 LED0（PE5）的闪烁驱动 */
#ifndef APP_LED_H
#define APP_LED_H

#include <stdint.h>

/* 初始化：记录起点、清计数、先把灯灭掉 */
void App_Led_Init(void);

/* 主循环里反复调用：每 500 ms 翻转一次（亮 500 ms + 灭 500 ms = 1 Hz） */
void App_Led_Poll(void);

#endif /* APP_LED_H */
