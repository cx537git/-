/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：main.c
 * 作者：cx537
 * 创建日期：2025-12-03
 *
 * 描述：
 *    商品管理系统主程序入口，负责系统初始化、用户登录验证、菜单显示和功能调度。
 */

#include <io.h>
#include <stdio.h>
#include <stdlib.h>

#include "data_utils.h"
#include "file_account_io.h"
#include "file_merchandise_io.h"
#include "manager_system.h"
#include "menu.h"
#include "user_control.h"
#include "user_io.h"

int main(void) {
    setbuf(stdout, 0);
    system("@chcp 65001");

    // 初始化用户表并获取现有用户信息。
    account_table activated_account_table;
    activated_account_table.user_max_quantity = 20;
    activated_account_table.user_exist_quantity = 0;
    activated_account_table.account_table = malloc(sizeof(account_info) * activated_account_table.user_max_quantity);
    const char *file_account_path = get_file_full_path("\\accounts.txt");
    file_account_get(file_account_path, &activated_account_table);
    user_root_protect(&activated_account_table);

    // 初始化账号，获取用户账号信息。
    account_info user_account;
    int user_index = user_login(&user_account, &activated_account_table);

    // 初始化仓库并获取现有商品。
    warehouse activated_warehouse;
    activated_warehouse.total_quantity = 1;
    activated_warehouse.end_quantity = 0;
    activated_warehouse.warehouse_address = malloc(sizeof(merchandise) * activated_warehouse.total_quantity);
    char *file_path = get_file_full_path("\\merchandise_data.csv");
    file_data_read(file_path, &activated_warehouse);
    const int merchandise_init_quantity = activated_warehouse.end_quantity;

    // 初始化日志
    const char *file_log_path = get_file_full_path("\\mms_log.txt");
    FILE *log_file = fopen(file_log_path, "a");
    if (log_file == NULL) {
        printf("警告：日志初始化失败，请确保日志文件处于关闭状态并重新打开应用！\n");
        system("pause");
        return 1;
    }

    int option = 0, modify_flag = 0, execute_flag = 0;

    do {
        menu_show(user_account.user_name);
        get_int("请输入您要进行的操作编号：", &option);

        execute_flag = 0;
        if (option == 0) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                printf("已退出。");
                execute_flag = 1;
            }
        }
        else if (option == 1) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                merchandise_browse(&activated_warehouse, user_account.user_name, log_file);
                execute_flag = 1;
            }
        }
        else if (option == 2) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                merchandise_query(&activated_warehouse, user_account.user_name, log_file);
                execute_flag = 1;
            }
        }
        else if (option == 3) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                merchandise_entering(&activated_warehouse, user_account.user_name, log_file);
                execute_flag = 1;
            }
        }
        else if (option == 4) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                merchandise_modify(&activated_warehouse, user_account.user_name, log_file);
                execute_flag = 1;
            }
        }
        else if (option == 5) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                merchandise_delete(&activated_warehouse, &modify_flag, user_account.user_name, log_file);
                execute_flag = 1;
            }
        }
        else if (option == 6) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                merchandise_sort(&activated_warehouse, &modify_flag, user_account.user_name, log_file);
                execute_flag = 1;
            }
        }
        else if (option == 7) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                user_password_modify(user_index, &activated_account_table);
                execute_flag = 1;
            }
        }
        else if (option == 8) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                user_account_add(user_index, &activated_account_table);
                execute_flag = 1;
            }
        }
        else if (option == 9) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                user_account_delete(user_index, &activated_account_table);
                execute_flag = 1;
            }
        }
        else if (option == 10) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                user_privilege_modify(user_index, &activated_account_table);
                execute_flag = 1;
            }
        }
        else if (option == 11) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                user_show_all(&activated_account_table);
                execute_flag = 1;
            }
        }
        else if (option == 12) {
            if (user_privilege_check(user_index, option, &activated_account_table)) {
                user_index = user_login(&user_account, &activated_account_table);
                execute_flag = 1;
            }
        }
        else {
            execute_flag = 1;
        }

        if (execute_flag == 0) {
            printf("提示：当前账号无权限操作！\n");
            system("pause");
        }
    } while (option);

    // 结束后善后功能
    int data_save_status = 0;
    int account_save_status = 0;
    do {
        if (activated_warehouse.end_quantity > merchandise_init_quantity) {
            data_save_status = file_data_add(file_path, &activated_warehouse, merchandise_init_quantity);
        }
        else if (activated_warehouse.end_quantity < merchandise_init_quantity || modify_flag) {
            data_save_status = file_data_write(file_path, &activated_warehouse);
        }

        account_save_status = file_account_write(file_account_path, &activated_account_table);

        if (data_save_status) {
            printf("异常：数据文件保存失败，请确保文件处于关闭状态并回车重试！");
            system("pause");
        }
        if (account_save_status) {
            printf("异常：用户文件保存失败，请确保文件处于关闭状态并回车重试！");
            system("pause");
        }
    } while (data_save_status && account_save_status);

    free(file_path);
    free(activated_account_table.account_table);
    free(activated_warehouse.warehouse_address);

    int count = 0;
    while (fclose(log_file) == EOF && count < 3) {
        printf("警告：日志无法正常保存，请确保日志文件处于关闭状态！\n");
        count++;
        system("pause");
    }

    return 0;
}