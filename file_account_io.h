/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：file_account_io.h
 * 作者：cx537
 * 创建日期：2025-10-17
 *
 * 描述：
 *    账户信息文件读写操作函数声明头文件，包含账户数据的加载和保存功能。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_FILE_ACCOUNT_IO_H
#define MERCHANDISEMANAGEMENTSYSTEM_FILE_ACCOUNT_IO_H

#include "data_utils.h"

int file_account_get(const char* file_name, account_table* target_account_table);
int file_account_write(const char* file_name, const account_table* target_account_table);
static void complete_user_field(account_info* target_account_info, int index, int missing_pwd, int missing_privilege);

#endif //MERCHANDISEMANAGEMENTSYSTEM_FILE_ACCOUNT_IO_H