/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：basic_manager_system.h
 * 作者：cx537
 * 创建日期：2025-09-13
 *
 * 描述：
 *    商品管理系统基础功能函数声明头文件，包含商品增删改查等核心操作的函数原型。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_BASIC_MANAGER_SYSTEM_H
#define MERCHANDISEMANAGEMENTSYSTEM_BASIC_MANAGER_SYSTEM_H

#include <stdio.h>
#include "data_utils.h"

int basic_merchandise_add(warehouse *warehouse, char* user_name, FILE* log_file);
void basic_merchandise_browse(const warehouse *warehouse, char* user_name, FILE* log_file);
int basic_merchandise_query(const warehouse *warehouse, char* user_name, FILE* log_file);
int basic_merchandise_delete(warehouse *warehouse, int *modify_flag, char* user_name, FILE* log_file);
int basic_merchandise_modify(warehouse *warehouse, char* user_name, FILE* log_file);
int basic_merchandise_sort(warehouse *warehouse, int *modify_flag, char* user_name, FILE* log_file);
int check_repeated_id(const warehouse *warehouse, int new_id);
void merchandise_info_print(merchandise *warehouse_address, int location_number);
int warehouse_adjust(warehouse *warehouse, bool adjust_flag);
int warehouse_capacity_check(warehouse *warehouse);
static int adjust_quantity(warehouse *warehouse, bool adjust_flag);
static int adjust_warehouse_storage(warehouse *warehouse);



#endif //MERCHANDISEMANAGEMENTSYSTEM_BASIC_MANAGER_SYSTEM_H