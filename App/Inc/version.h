/* version.h —— 固件版本号：改这一处，开机打印和以后 0x04 读版本共用 */
#ifndef APP_VERSION_H
#define APP_VERSION_H

#define APP_VER_MAJOR  0
#define APP_VER_MINOR  1
#define APP_VER_PATCH  0

/* 把宏拼成 "0.1.0" 字符串（两步展开，直接 #x 不会展开宏） */
#define APP_VER_STR_(x) #x
#define APP_VER_STR(x)  APP_VER_STR_(x)
#define APP_VER_STR_FULL \
    APP_VER_STR(APP_VER_MAJOR) "." APP_VER_STR(APP_VER_MINOR) "." APP_VER_STR(APP_VER_PATCH)

#endif /* APP_VERSION_H */
