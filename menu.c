/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：menu.c
 * 作者：cx537
 * 创建日期：2025-09-12
 *
 * 描述：
 *    系统菜单显示和用户选项处理功能实现。
 */

#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include "manager_system.h"
#include "user_io.h"
#include "user_control.h"

/**
 * @brief 显示 root 用户的功能界面。
 * @details 函数通过标准输出打印 root 用户的功能菜单，并且每次打印前都会清空屏幕。
 * @param[in] user_name 指向用户名字符串的指针，函数将其打印在菜单上。
 */
void menu_show(const char *user_name) {
    system("cls");

    printf("  欢迎使用商品管理系统（By cx537）\n");
    printf("当前账号：%s\n", user_name);
    printf("---------------------------------\n");
    printf("|\t1.查看所有商品\t\t|\n");
    printf("|\t2.查询指定商品\t\t|\n");
    printf("---------------------------------\n");
    printf("|\t3.录入新增商品\t\t|\n");
    printf("|\t4.修改商品信息\t\t|\n");
    printf("|\t5.删除已有商品\t\t|\n");
    printf("|\t6.排序已有商品\t\t|\n");
    printf("---------------------------------\n");
    printf("|\t7.修改账号密码\t\t|\n");
    printf("|\t8.添加新的用户\t\t|\n");
    printf("|\t9.删除指定用户\t\t|\n");
    printf("|\t10.修改用户权限\t\t|\n");
    printf("|\t11.查看所有用户\t\t|\n");
    printf("---------------------------------\n");
    printf("|\t12.退出当前登录\t\t|\n");
    printf("|\t0.退出管理系统\t\t|\n");
    printf("---------------------------------\n");
}