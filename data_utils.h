/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：data_utils.h
 * 作者：cx537
 * 创建日期：2025-09-12
 *
 * 描述：
 *    数据结构定义和常量定义头文件，包含商品、仓库、账户等核心数据结构。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_DATA_UTILS_H
#define MERCHANDISEMANAGEMENTSYSTEM_DATA_UTILS_H

#define MAX_INPUT 100                 /**< 用户最大输入限制 */
#define INFO_LENGTH_LIMIT 100         /**< 商品名称和类别名称的文本长度限制 */


/**
 * @brief 商品信息结构体，用于存储商品的各项基本属性，表示一件商品
 */
typedef struct Merchandise {
    int id;                           /**< 商品唯一标识符 */
    char name[INFO_LENGTH_LIMIT+1];     /**< 商品名称 */
    char category[INFO_LENGTH_LIMIT+1]; /**< 商品所属类别 */
    double price;                     /**< 商品价格 */
    int stock_quantity;               /**< 当前库存数量 */
    int production_date;              /**< 生产日期（格式：YYYYMMDD） */
    int shelf_life;                   /**< 保质期（通常以天为单位，为 0 表示无保质期） */
} merchandise;

/**
 * @brief 仓库结构体，用于存储商品的库存信息
 */
typedef struct Warehouse {
    int total_quantity;               /**< 仓库中商品最大存储量，必须大于等于 1 */
    int end_quantity;                 /**< 仓库中现有商品数量（该值永远代表空商品位），必须大于等于 1 */
    merchandise *warehouse_address;   /**< 指向商品信息数组的指针，用于表示商品仓库 */
} warehouse;

/**
 * @brief 布尔值枚举，用于表示真或假
 */
typedef enum {
    false = 0,
    true = 1
} bool;

#define USER_MAX_LENGTH (200+1)
#define USER_NAME_LENGTH (100+1)
#define USER_PASSWORD_LENGTH (200+1)
#define USER_PRIVILEGE_LENGTH (13+1)
#define DEFAULT_ROOT_PRIVILEGE "1111111111111"  /*< 用户权限标志，每一位对应其位置编号的指令*/
#define DEFAULT_USER_PRIVILEGE "1110000100001"  /*< 用户权限标志，每一位对应其位置编号的指令*/

/**
 * @brief 账户结构体，用于存储用户账户信息
 */
typedef struct Account{
    char user_name[USER_NAME_LENGTH];  /**< 用户名 */
    char user_pwd[USER_PASSWORD_LENGTH];  /**< 用户密码 */
    char user_privilege[USER_PRIVILEGE_LENGTH];  /*< 用户权限，10位权限加一位终止位 */
} account_info;

/**
 * @brief 账户表结构体，用于存储用户账户信息
 */
typedef struct AccountTable{
    int user_max_quantity;  /**< 账户最大数量 */
    int user_exist_quantity;  /**< 账户当前数量 */
    account_info *account_table; /**< 账户信息数组 */
} account_table;

#endif //MERCHANDISEMANAGEMENTSYSTEM_DATA_UTILS_H