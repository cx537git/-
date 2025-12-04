/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：menu.h
 * 作者：cx537
 * 创建日期：2025-09-12
 *
 * 描述：
 *    菜单显示功能函数声明头文件，包含系统菜单显示和用户选项处理的函数原型。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_MENU_H
#define MERCHANDISEMANAGEMENTSYSTEM_MENU_H

#include "data_utils.h"

void menu_show(const char *user_name);
int menu_select_root(warehouse *warehouse, account_info *user_account, account_table *account_table, int *modify_flag);

#endif //MERCHANDISEMANAGEMENTSYSTEM_MENU_H