/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：manager_system.h
 * 作者：cx537
 * 创建日期：2025-09-15
 *
 * 描述：
 *    商品管理系统主要功能函数声明头文件，包含商品管理各项操作的函数原型。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_MANAGER_SYSTEM_H
#define MERCHANDISEMANAGEMENTSYSTEM_MANAGER_SYSTEM_H

#include <stdio.h>
#include "data_utils.h"

int merchandise_entering(warehouse *warehouse, char* user_name, FILE* log_path);
void merchandise_browse(const warehouse *warehouse, char* user_name, FILE* log_file);
void merchandise_query(const warehouse *warehouse, char* user_name, FILE* log_file);
void merchandise_delete(warehouse *warehouse, int *modify_flag, char* user_name, FILE* log_file);
void merchandise_modify(warehouse *warehouse, char* user_name, FILE* log_file);
void merchandise_sort(warehouse *warehouse, int *modify_flag, char* user_name, FILE* log_file);

#endif //MERCHANDISEMANAGEMENTSYSTEM_MANAGER_SYSTEM_H