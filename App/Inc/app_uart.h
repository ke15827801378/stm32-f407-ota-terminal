/* app_uart.h —— USART1（调试口）：中断收字节进环形缓冲，主循环取走 */
#ifndef APP_UART_H
#define APP_UART_H

#include <stdint.h>

/* 启动接收中断（必须在 MX_USART1_UART_Init 之后调用） */
void App_Uart_Init(void);

/* 调试用：把环冲里的字节取出来原样回显，每 2 s 打一行统计 */
void App_Uart_Poll(void);

/* 阻塞发送（115200 下 1 KB ≈ 89 ms，别在中断里调） */
uint32_t App_Uart_Write(const uint8_t *data, uint32_t len);

/* 从环冲取最多 max 个字节，返回实际取到的个数（P6 协议解析会用它） */
uint32_t App_Uart_Read(uint8_t *buf, uint32_t max);

#endif /* APP_UART_H */
