/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：log_fun.c
 * 作者：cx537
 * 创建日期：2025-10-18
 *
 * 描述：
 *    日志功能实现，提供获取当前时间戳的功能。
 */

#include "log_fun.h"

#include <time.h>

/**
 * @brief 获取当前时间。
 * @return 返回字符串格式：星期,月,日,小时:分:秒,年
 */
char* current_time(void) {
    time_t timer;

    time( &timer );
    const struct tm* now = localtime(&timer);

    return asctime(now);
}