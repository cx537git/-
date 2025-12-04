/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：manager_system.c
 * 作者：cx537
 * 创建日期：2025-09-15
 *
 * 描述：
 *    商品管理系统的主要业务逻辑封装，提供商品录入、浏览、查询、删除、修改和排序等功能的高层接口。
 */


#include "manager_system.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "basic_manager_system.h"
#include "user_io.h"

/**
 * @brief 循环录入商品信息。
 * @details 该函数循环调用 basic_merchandise_add 函数添加商品，在每次添加前检查仓库容量，
 *          容量不足时尝试扩容，扩容失败则返回错误。
 *          该行为会被记录到日志中。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其成员以添加新商品。
 * @param[in] user_name 指向用户名的指针，用于日志记录。
 * @param[in, out] log_path 指向日志文件的指针，函数将向其写入内容。
 * @retval 0 商品录入正常结束。
 * @retval 1 仓库扩容失败。
 */
int merchandise_entering(warehouse *warehouse, char* user_name, FILE* log_path) {
    char input_flag[2];

    do {
        system("cls");
        if (warehouse_capacity_check(warehouse) == 1) {
            printf("异常：空间不足，无法扩容添加新商品！\n");
            return 1;
        }
        if (basic_merchandise_add(warehouse, user_name, log_path) == 0) return 0;

        get_string("是否继续录入？(y/n)", input_flag, 2);
    } while (tolower(input_flag[0]) == 'y');

    return 0;
}

/**
 * @brief 浏览所有商品信息。
 * @details 该函数清屏后调用 basic_merchandise_browse 函数显示所有商品信息，
 *          并暂停等待用户操作。
 *          该行为会被记录到日志中。
 * @param[in] warehouse 指向 warehouse 结构体的指针，函数将访问其成员以显示商品信息。
 * @param[in] user_name 指向用户名的指针，用于日志记录。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 */
void merchandise_browse(const warehouse *warehouse, char* user_name, FILE* log_file) {
    system("cls");
    basic_merchandise_browse(warehouse, user_name, log_file);
    system("pause");
}

/**
 * @brief 循环查询商品信息。
 * @details 该函数循环调用 basic_merchandise_query 函数查询商品信息，
 *          直到用户选择退出。
 *          该行为会被记录到日志中。
 * @param[in] warehouse 指向 warehouse 结构体的指针，函数将访问其成员以查询商品信息。
 * @param[in] user_name 指向用户名的指针，用于日志记录。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 */
void merchandise_query(const warehouse *warehouse, char* user_name, FILE* log_file) {
    char query_flag[2];

    do {
        system("cls");
        switch (basic_merchandise_query(warehouse, user_name, log_file)) {
            case 0: return;
            default: break;
        }
        get_string("是否继续查询？(y/n)", query_flag, 2);
    } while (tolower(query_flag[0]) == 'y');
}

/**
 * @brief 循环删除指定商品。
 * @details 该函数循环调用 basic_merchandise_delete 函数删除指定商品，
 *          删除完成后检查仓库容量是否需要缩小，并根据检查结果进行操作。
 *          该行为会被记录到日志中。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其成员以删除商品。
 * @param[out] modify_flag 指向修改标志的指针，当商品被删除时会被置为1。
 * @param[in] user_name 指向用户名的指针，用于日志记录。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 */
void merchandise_delete(warehouse *warehouse, int *modify_flag, char* user_name, FILE* log_file) {
    char delete_flag[2];

    do {
        system("cls");
        if (basic_merchandise_delete(warehouse, modify_flag, user_name, log_file) == 0) break;

        get_string("是否继续删除？(y/n)", delete_flag, 2);
    } while (tolower(delete_flag[0]) == 'y');

    warehouse_capacity_check(warehouse);
}

/**
 * @brief 循环修改商品信息。
 * @details 该函数循环调用 basic_merchandise_modify 函数修改商品信息，
 *          并根据返回值提示用户操作结果，直到用户选择退出。
 *          该行为会被记录到日志中。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其成员以更新商品信息。
 * @param[in] user_name 指向用户名的指针，用于日志记录。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 */
void merchandise_modify(warehouse *warehouse, char* user_name, FILE* log_file) {
    char modify_flag[2];

    do {
        system("cls");
        switch (basic_merchandise_modify(warehouse, user_name, log_file)) {
            case 0: return;
            case 2: printf("警告：没有找到对应的信息编号\n！"); break;
            case 3: printf("警告：没有找到对应的商品 ID\n"); break;
            default: break;
        }
        get_string("是否继续更改商品信息？(y/n)", modify_flag, 2);
    } while (tolower(modify_flag[0]) == 'y');
}

/**
 * @brief 商品排序的封装方法。
 * @details 该函数循环调用 basic_merchandise_sort 函数对商品进行排序，
 *          并根据排序结果正序或倒序显示商品信息，直到用户选择退出。
 *          该行为会被记录到日志中。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 成员。
 * @param[out] modify_flag 指向修改标志的指针，如果排序结果需要保存到文件，其会被置为1。
 * @param[in] user_name 指向用户名的指针，用于日志记录。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 */
void merchandise_sort(warehouse *warehouse, int *modify_flag, char* user_name, FILE* log_file) {
    char sort_flag[2];

    do {
        system("cls");
        switch (basic_merchandise_sort(warehouse, modify_flag, user_name, log_file)) {
            case 0: return;
            case 1: {
                for (int i = 0; i < warehouse->end_quantity; i++) {
                    merchandise_info_print(warehouse->warehouse_address, i);
                }
                break;
            }
            case 2: {
                for (int i = warehouse->end_quantity - 1; i >= 0; i--) {
                    merchandise_info_print(warehouse->warehouse_address, i);
                }
            }
            default: break;
        }
        get_string("是否继续选择其它依据进行排序？(y/n)", sort_flag, 2);
    } while (tolower(sort_flag[0]) == 'y');
}