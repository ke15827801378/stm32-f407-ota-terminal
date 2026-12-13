#include "app_uart.h"
#include "app_dbg.h"   /* Dbg_Printf（统计行用） */
#include "usart.h"    /* huart1 的 extern 声明（CubeMX 生成） */
#include "main.h"     /* HAL_UART_* / HAL_GetTick / USART1 */

#define APP_UART_RING_SIZE  1024u   /* 必须是 2 的幂：靠 & (SIZE-1) 取模 */
#define APP_UART_ECHO       1       /* 1 = 调试回显；P4 协议任务接管后改成 0 */

static uint8_t  s_ring[APP_UART_RING_SIZE];
static volatile uint16_t s_head;    /* 只由中断写 */
static volatile uint16_t s_tail;    /* 只由主循环写 */
static uint8_t  s_rx_byte;          /* HAL 每收 1 字节的落点 */
static volatile uint32_t s_rx_total;  /* 累计收到的字节数（只看不重置） */
static volatile uint32_t s_rx_drop;   /* 环冲满被丢掉的字节数 */
static volatile uint32_t s_err_cnt;   /* HAL_UART_ErrorCallback 进来几次（ORE 等） */

/* 中断里调用：入环冲，满了就丢并计数 */
static void ring_put(uint8_t b)
{
    uint16_t next = (uint16_t)((s_head + 1u) & (APP_UART_RING_SIZE - 1u));
    if (next == s_tail) {          /* 满：留一个空位区分空/满 */
        s_rx_drop++;
    } else {
        s_ring[s_head] = b;
        s_head = next;
    }
}

void App_Uart_Init(void)
{
    s_head = 0;
    s_tail = 0;
    s_rx_total = 0;
    s_rx_drop = 0;
    s_err_cnt = 0;
    HAL_UART_Receive_IT(&huart1, &s_rx_byte, 1);   /* 武装接收：收 1 字节进中断 */
}

uint32_t App_Uart_Read(uint8_t *buf, uint32_t max)
{
    uint32_t n = 0;
    while (n < max && s_tail != s_head) {
        buf[n++] = s_ring[s_tail];
        s_tail = (uint16_t)((s_tail + 1u) & (APP_UART_RING_SIZE - 1u));
    }
    return n;
}

uint32_t App_Uart_Write(const uint8_t *data, uint32_t len)
{
    /* HAL 的长度参数是 uint16_t：一帧超过 65535 B 才需要分段，这里最大 1 KB */
    if (HAL_UART_Transmit(&huart1, (uint8_t *)data, (uint16_t)len, 1000) != HAL_OK) {
        return 0;
    }
    return len;
}

/* HAL 收完 1 字节的回调：入环冲，然后重新武装 —— 不重挂就只能收 1 个字节 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        ring_put(s_rx_byte);
        s_rx_total++;
        HAL_UART_Receive_IT(&huart1, &s_rx_byte, 1);
    }
}

/* 错误回调（ORE 等）：清标志 + 重挂，否则接收中断永久关着 */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1) {
        s_err_cnt++;
        __HAL_UART_CLEAR_OREFLAG(huart);
        HAL_UART_Receive_IT(&huart1, &s_rx_byte, 1);
    }
}

void App_Uart_Poll(void)
{
    uint8_t buf[64];
    uint32_t n;
    static uint32_t s_last_stat;

    while ((n = App_Uart_Read(buf, sizeof(buf))) > 0u) {
#if APP_UART_ECHO
        App_Uart_Write(buf, n);    /* 原样回显：发什么回什么 */
#endif
    }

    uint32_t now = HAL_GetTick();
    if ((now - s_last_stat) >= 2000u) {
        s_last_stat = now;
        Dbg_Printf("stat rx=%lu drop=%lu err=%lu\r\n",
                   (unsigned long)s_rx_total,
                   (unsigned long)s_rx_drop,
                   (unsigned long)s_err_cnt);
    }
}
