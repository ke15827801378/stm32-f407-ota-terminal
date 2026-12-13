#include "app_led.h"
#include "main.h"   /* GPIOE / GPIO_PIN_5 / HAL_GetTick / HAL_GPIO_* 都在这里 */

#define APP_LED_PORT       GPIOE
#define APP_LED_PIN        GPIO_PIN_5      /* 板载 LED0，低电平点亮 */
#define APP_LED_PERIOD_MS  500u            /* 500 ms 翻转一次 → 1 Hz */

static uint32_t s_last_tick;   /* 上次翻转的时刻（HAL_GetTick，ms） */
static uint32_t s_blink_cnt;   /* 翻转次数：断点调试就看它 +1 */

void App_Led_Init(void)
{
    s_last_tick = HAL_GetTick();
    s_blink_cnt = 0;

    /* PE5 低电平点亮：先写高 = 先灭，第一次翻转后亮 */
    HAL_GPIO_WritePin(APP_LED_PORT, APP_LED_PIN, GPIO_PIN_SET);
}

void App_Led_Poll(void)
{
    uint32_t now = HAL_GetTick();

    /* 用 >= 而不是 ==：调试暂停、主循环被别的事拖慢，都不会错过这一拍 */
    if ((now - s_last_tick) >= APP_LED_PERIOD_MS) {
        s_last_tick = now;
        s_blink_cnt++;
        HAL_GPIO_TogglePin(APP_LED_PORT, APP_LED_PIN);
    }
}
