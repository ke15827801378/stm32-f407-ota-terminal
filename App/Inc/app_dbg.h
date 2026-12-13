/* app_dbg.h —— 调试打印（走 USART1）。不重定向 printf，也不支持浮点 */
#ifndef APP_DBG_H
#define APP_DBG_H

#include <stdint.h>

/* 开机 banner：打印固件版本号（验证串口发送链路） */
void App_Dbg_Init(void);

/* 格式化打印，单行最长 127 字符（超出截断）。返回实际发出的字节数 */
int Dbg_Printf(const char *fmt, ...);

#endif /* APP_DBG_H */
