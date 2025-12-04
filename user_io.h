/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：user_io.h
 * 作者：cx537
 * 创建日期：2025-09-13
 *
 * 描述：
 *    用户输入处理函数声明头文件，包含安全用户输入获取方法的函数原型。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_USER_IO_H
#define MERCHANDISEMANAGEMENTSYSTEM_USER_IO_H

void get_int(char* text, int* target);
void get_double(char *text, double *target);
void get_string(char *text, char *target, int max_count);
int get_input(char *user_input, int max_count);
void clear_input_buffer(void);


#endif //MERCHANDISEMANAGEMENTSYSTEM_USER_IO_H