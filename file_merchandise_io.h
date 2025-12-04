/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：file_merchandise_io.h
 * 作者：cx537
 * 创建日期：2025-09-12
 *
 * 描述：
 *    商品信息文件读写操作函数声明头文件，包含商品数据的加载和保存功能。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_FILE_IO_H
#define MERCHANDISEMANAGEMENTSYSTEM_FILE_IO_H

#include "data_utils.h"

void file_data_read(const char* file_name, warehouse *warehouse);
int file_data_add(const char* file_name, const warehouse *warehouse, int start_row);
int file_data_write(const char* file_name, const warehouse *warehouse);
void file_get_int(char *token, int *target);
void file_get_double(char *token, double *target);
void remove_space(char *string);
char* get_file_full_path(const char *file_name);

#endif //MERCHANDISEMANAGEMENTSYSTEM_FILE_IO_H