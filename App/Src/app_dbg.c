#include "app_dbg.h"
#include "app_uart.h"
#include "version.h"
#include <stdarg.h>
#include <stdio.h>

int Dbg_Printf(const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    if (n <= 0) {
        return 0;
    }
    if (n > (int)sizeof(buf) - 1) {
        n = (int)sizeof(buf) - 1;      /* 截断，别把 buf 之外的内存发出去 */
    }
    return (int)App_Uart_Write((const uint8_t *)buf, (uint32_t)n);
}

void App_Dbg_Init(void)
{
    Dbg_Printf("\r\n=== fw %s ===\r\n", APP_VER_STR_FULL);
}
