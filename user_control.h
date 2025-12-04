/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：user_control.h
 * 作者：cx537
 * 创建日期：2025-09-29
 *
 * 描述：
 *    用户控制功能函数声明头文件，包含用户登录、权限检查、账户管理等功能的函数原型。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_USER_LOGIN_H
#define MERCHANDISEMANAGEMENTSYSTEM_USER_LOGIN_H

#include "data_utils.h"

int user_login(account_info *account, account_table *account_table);
int user_privilege_check(int user_index, int p_location, const account_table *account_table);
int user_password_modify(int user_index, account_table *account_table);
int user_account_add(int user_index, account_table *account_table);
int user_account_delete(int user_index, account_table *account_table);
void user_root_protect(account_table *account_table);
int user_privilege_modify(int user_index, account_table *account_table);
void user_show_all(const account_table *account_table);
static int get_user_index(const char *user_name, const account_table *account_table);
static void user_get_account(account_info *account);
static int user_verify_account(const account_info *account, const account_table *account_table);

#endif //MERCHANDISEMANAGEMENTSYSTEM_USER_LOGIN_H