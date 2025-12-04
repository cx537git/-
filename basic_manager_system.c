/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：basic_manager_system.c
 * 作者：cx537
 * 创建日期：2025-09-13
 *
 * 描述：
 *    商品管理系统的核心功能实现，包括商品的增删改查、排序等基本操作。
 */

#include "basic_manager_system.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_utils.h"
#include "log_fun.h"
#include "sort_algorithm.h"
#include "user_io.h"

/**
 * @brief 录入一个商品。
 * @details 该函数通过标准输入向用户获取所有新商品参数，并将其录入仓库最后一位，
 *          商品 id 不能重复，如果用户指定的商品编码为负数则退出添加程序。
 *          该行为会被记录到日志中。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将为其 warehouse_address 成员添加新元素。
 * @param[in] user_name 指向用户名的指针，函数将其值写入日志中。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 * @retval 0 用户主动取消录入。
 * @retval 1 商品成功录入。
 */
int basic_merchandise_add(warehouse *warehouse, char* user_name, FILE* log_file) {
    int temp_id, temp_production_date, repeat_flag;
    int year_flag, month_flag, day_flag;

    do {
        get_int("请输入商品编码（输入负数可退出）：", &temp_id);
        if (temp_id < 0) return 0;
        repeat_flag = check_repeated_id(warehouse, temp_id);
        if (repeat_flag == 1) printf("警告：当前商品 ID 已存在，请重新输入！\n");
    } while (repeat_flag);

    warehouse->warehouse_address[warehouse->end_quantity].id = temp_id;
    get_string("请输入商品名称：", warehouse->warehouse_address[warehouse->end_quantity].name, INFO_LENGTH_LIMIT);
    get_string("请输入商品类别：", warehouse->warehouse_address[warehouse->end_quantity].category, INFO_LENGTH_LIMIT);
    get_double("请输入商品价格：", &warehouse->warehouse_address[warehouse->end_quantity].price);
    get_int("请输入库存数量：", &warehouse->warehouse_address[warehouse->end_quantity].stock_quantity);
    do {
        get_int("请输入生产日期：", &temp_production_date);
        const int year = (temp_production_date / 10000000 % 10) * 1000 + (temp_production_date / 1000000 % 10) * 100 + (temp_production_date / 100000 % 10) * 10 + (temp_production_date / 10000 % 10);
        const int month = (temp_production_date / 1000 % 10) * 10 + (temp_production_date / 100 % 10);
        const int day = (temp_production_date / 10 % 10) * 10 + (temp_production_date % 10);
        if (year > 0 && year < 9999) {
            year_flag = 0;
        }
        else {
            printf("警告：年份只能取 0 到 9999，请重新输入。\n");
            year_flag = 1;
        }
        if (month > 0 && month < 13) {
            month_flag = 0;
        }
        else {
            printf("警告：月份只能取 1 到 12 月，请重新输入。\n");
            month_flag = 1;
        }
        if (day > 0 && day < 32) {
            day_flag = 0;
        }
        else {
            printf("警告：日数只能取 1 到 31 日，请重新输入。\n");
            day_flag = 1;
        }
    } while (year_flag || month_flag || day_flag);

    warehouse->warehouse_address[warehouse->end_quantity].production_date = temp_production_date;
    get_int("请输入保质期：", &warehouse->warehouse_address[warehouse->end_quantity].shelf_life);

    warehouse->end_quantity++;

    fprintf(log_file, "%s INFO: %s 添加 ID 为 %d 的商品。\n", current_time(), user_name, temp_id);

    return 1;
}

/**
 * @brief 打印所有商品信息。
 * @details 该函数通过数组遍历的方式调用商品打印方法将所有商品信息按指定格式打印，如果没有商品则输出“当前无商品。”。
 *          该行为会被记录到日志中。
 * @param[in] warehouse 指向 warehouse 结构体的指针，函数将访问其 warehouse_address 成员的所有元素。
 * @param[in] user_name 指向用户名的指针，函数将其值写入日志中。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 */
void basic_merchandise_browse(const warehouse *warehouse, char* user_name, FILE* log_file) {
    if (warehouse->end_quantity) {
        for (int i = 0; i < warehouse->end_quantity; i++) {
            merchandise_info_print(warehouse->warehouse_address, i);
        }
        fprintf(log_file, "%s INFO: %s 查看了商品信息。\n", current_time(), user_name);
    }
    else printf("当前无商品。\n");
}

/**
 * @brief 根据指定条件查找商品。
 * @details 该函数通过标准输入获取用户的查询需求（查询条件和条件参数），
 *          然后通过遍历商品数组进行匹配，
 *          对于每个匹配成功的商品，立刻调用打印函数输出其信息，
 *          如果用户指定的条件编码为负数则退出查询程序。
 *          该行为会被记录到日志中。
 * @param[in] warehouse 指向 warehouse 结构体的指针，函数将访问其成员。
 * @param[in] user_name 指向用户名的指针，函数将其值写入日志中。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。

 * @retval 0 用户主动取消查询。
 * @retval 1 查询完成（无论是否找到商品）。
 */
int basic_merchandise_query(const warehouse *warehouse, char* user_name, FILE* log_file) {
    int query_condition, search_flag = 0;

    printf("查询条件：1.编号 2.名称 3.分类 4.价格 5.库存数量 6.生产日期 7.保质期\n");
    do {
        get_int("请选择商品的查询条件编号（输入负数可退出）：", &query_condition);
        if (query_condition < 0) return 0;
        if (query_condition < 1 || query_condition > 7) printf("警告：没有该条件编号，请重新输入！\n");
    } while (query_condition < 1 || query_condition > 7);

    if (query_condition == 1) {
        int id;
        get_int("请输入商品编号：", &id);
        fprintf(log_file, "%s INFO: %s 搜索了商品 ID 为 %d 的商品。\n", current_time(), user_name, id);
        for (int i = 0; i < warehouse->end_quantity; i++) {
            if (warehouse->warehouse_address[i].id == id) {
                merchandise_info_print(warehouse->warehouse_address, i);
                search_flag = 1;
            }
        }
        if (!search_flag) printf("没有找到对应商品！\n");
    }
    else if (query_condition == 2) {
        char name[INFO_LENGTH_LIMIT];
        get_string("请输入商品名称：", name, INFO_LENGTH_LIMIT);
        fprintf(log_file, "%s INFO: %s 搜索了商品名称为 %s 的商品。\n", current_time(), user_name, name);
        for (int i = 0; i < warehouse->end_quantity; i++) {
            if (strcmp(warehouse->warehouse_address[i].name, name) == 0) {
                merchandise_info_print(warehouse->warehouse_address, i);
                search_flag = 1;
            }
        }
        if (!search_flag) printf("没有找到对应商品！\n");
    }
    else if (query_condition == 3) {
        char category[INFO_LENGTH_LIMIT];
        get_string("请输入商品分类：", category, INFO_LENGTH_LIMIT);
        fprintf(log_file, "%s INFO: %s 搜索了商品分类为 %s 的商品。\n", current_time(), user_name, category);
        for (int i = 0; i < warehouse->end_quantity; i++) {
            if (strcmp(warehouse->warehouse_address[i].category, category) == 0) {
                merchandise_info_print(warehouse->warehouse_address, i);
                search_flag = 1;
            }
        }
        if (!search_flag) printf("没有找到对应商品！\n");
    }
    else if (query_condition == 4) {
        double price;
        get_double("请输入商品价格：", &price);
        fprintf(log_file, "%s INFO: %s 搜索了商品价格为 %.2f 的商品。\n", current_time(), user_name, price);
        for (int i = 0; i < warehouse->end_quantity; i++) {
            if (warehouse->warehouse_address[i].price == price) {
                merchandise_info_print(warehouse->warehouse_address, i);
                search_flag = 1;
            }
        }
        if (!search_flag) printf("没有找到对应商品！\n");
    }
    else if (query_condition == 5) {
        int stock_quantity;
        get_int("请输入商品库存数量：", &stock_quantity);
        fprintf(log_file, "%s INFO: %s 搜索了商品数量为 %d 的商品。\n", current_time(), user_name, stock_quantity);
        for (int i = 0; i < warehouse->end_quantity; i++) {
            if (warehouse->warehouse_address[i].stock_quantity == stock_quantity) {
                merchandise_info_print(warehouse->warehouse_address, i);
                search_flag = 1;
            }
        }
        if (!search_flag) printf("没有找到对应商品！\n");
    }
    else if (query_condition == 6) {
        int production_date;
        get_int("请输入商品生产日期：", &production_date);
        fprintf(log_file, "%s INFO: %s 搜索了商品生产日期为 %d 的商品。\n", current_time(), user_name, production_date);
        for (int i = 0; i < warehouse->end_quantity; i++) {
            if (warehouse->warehouse_address[i].production_date == production_date) {
                merchandise_info_print(warehouse->warehouse_address, i);
                search_flag = 1;
            }
        }
        if (!search_flag) printf("没有找到对应商品！\n");
    }
    else if (query_condition == 7) {
        int shelf_life;
        get_int("请输入商品保质期：", &shelf_life);
        fprintf(log_file, "%s INFO: %s 搜索了商品保质期为 %d 的商品。\n", current_time(), user_name, shelf_life);
        for (int i = 0; i < warehouse->end_quantity; i++) {
            if (warehouse->warehouse_address[i].shelf_life == shelf_life) {
                merchandise_info_print(warehouse->warehouse_address, i);
                search_flag = 1;
            }
        }
        if (!search_flag) printf("没有找到对应商品！\n");
    }
    return 1;
}

/**
 * @brief 通过商品 id 删除指定商品。
 * @details 该函数通过标准输入获取指定的商品编号，
 *          通过数组遍历方式找到指定商品位置，以该位置为起点将后面所有商品前移覆盖，
 *          结束后将商品计数（end_quantity）减一并将写入标志置 1 触发结束后写入，
 *          如果用户指定的商品编码为负数或者找不到商品时不做任何操作直接退出。
 *          该行为会被记录到日志中。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将删除其 warehouse_address 成员的指定元素。
 * @param modify_flag 指向写入标志的整形指针，函数将修改其值。
 * @param user_name 指向用户名的指针，函数将其值写入日志中。
 * @param log_file 指向日志文件的指针，函数将向其写入内容。
 * @param[in] user_name 指向用户名的指针，函数将其值写入日志中。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 * @retval 0 用户主动取消删除。
 * @retval 1 商品信息删除成功。
 * @retval 2 没有找到指定商品。
 */
int basic_merchandise_delete(warehouse *warehouse, int *modify_flag, char* user_name, FILE* log_file) {
    int delete_id;
    int start_flag = 0;
    get_int("请输入商品编码（输入负数可退出）：", &delete_id);
    if (delete_id < 0) return 0;

    for (int i = 0; i < warehouse->end_quantity; i++) {
        if (warehouse->warehouse_address[i].id == delete_id) {
            start_flag = 1;
        }
        if (start_flag && i < warehouse->end_quantity - 1) {
            warehouse->warehouse_address[i] = warehouse->warehouse_address[i + 1];
        }
    }
    if (start_flag) {
        warehouse->end_quantity--;
        *modify_flag = 1;
        fprintf(log_file, "%s INFO: %s 删除了 ID 为 %d 的商品。\n", current_time(), user_name, delete_id);
        return 1;
    }

    return 2;
}

/**
 * @brief 通过商品 id 修改指定商品信息。
 * @details 该函数通过标准输入获取用户的商品修改要求（商品编号、修改信息编号和新商品属性值），
 *          通过数组遍历找到相应商品并修改其属性值，找不到时不修改任何信息并返回，
 *          如果用户指定的商品编码为负数则退出修改程序。
 *          该行为会被记录到日志中。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 成员。
 * @param[in] user_name 指向用户名的指针，函数将其值写入日志中。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 * @retval 0 用户主动取消修改。
 * @retval 1 商品信息修改成功。
 * @retval 2 商品信息编号错误。
 * @retval 3 没有找到对应商品。
 */
int basic_merchandise_modify(warehouse *warehouse, char* user_name, FILE* log_file) {
    int modify_id, info_flag;
    get_int("请输入商品编码（输入负数可退出）：", &modify_id);
    if (modify_id < 0) return 0;
    printf("可修改信息：1.编号 2.名称 3.分类 4.价格 5.库存数量 6.生产日期 7.保质期\n");
    do {
        get_int("请选择要修改信息编号：", &info_flag);
    } while (info_flag < 1 || info_flag > 7);

    fprintf(log_file, "%s INFO: %s 更改了 ID 为 %d 的信息。\n", current_time(), user_name, modify_id);

    for (int i = 0; i < warehouse->end_quantity; i++) {
        if (warehouse->warehouse_address[i].id == modify_id) {
            switch (info_flag) {
                case 1: {
                    int temp_id;
                    get_int("请输入新的商品编码：", &temp_id);
                    while (check_repeated_id(warehouse, temp_id) || temp_id < 0) {
                        if (temp_id < 0) printf("警告：商品 ID 不能小于 0，请重新输入！\n");
                        printf("警告：当前商品 ID 已存在，请重新输入！\n");
                        get_int("请输入新的商品编码：", &temp_id);
                    }
                    warehouse->warehouse_address[i].id = temp_id;
                    return 1;
                }
                case 2: {
                    get_string("请输入新的商品名称：", warehouse->warehouse_address[i].name, INFO_LENGTH_LIMIT);
                    return 1;
                }
                case 3: {
                    get_string("请输入新的商品类别：", warehouse->warehouse_address[i].category, INFO_LENGTH_LIMIT);
                    return 1;
                }
                case 4: {
                    get_double("请输入商品价格：", &warehouse->warehouse_address[i].price);
                    return 1;
                }
                case 5: {
                    get_int("请输入新的库存数量：", &warehouse->warehouse_address[i].stock_quantity);
                    return 1;

                }
                case 6: {
                    get_int("请输入新的生产日期：", &warehouse->warehouse_address[i].production_date);
                    return 1;
                }
                case 7: {
                    get_int("请输入新的保质期：", &warehouse->warehouse_address[i].shelf_life);
                    return 1;
                }
                default: return 2;
            }
        }
    }
    return 3;
}

/**
 * @brief 根据指定商品属性对商品进行排序。
 * @details 该函数通过标准输入获取用户的排序要求（排序依据、顺序方向及是否保存），
 *          调用相应的插入排序算法对商品数据进行排序，
 *          如果用户的排序依据为负数，则退出排序流程。
 *          该行为会被记录到日志中。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，其 warehouse_address 数组成员将被排序函数修改。
 * @param[out] modify_flag 指向整数的指针，用于返回用户是否要求将排序结果保存到文件的标志（1 保存，0 不保存）。
 * @param[in] user_name 指向用户名的指针，函数将其值写入日志中。
 * @param[in, out] log_file 指向日志文件的指针，函数将向其写入内容。
 * @retval 0 用户自行退出排序。
 * @retval 1 将排序结果按升序输出。
 * @retval 2 将排序结果按降序输出。
 */
int basic_merchandise_sort(warehouse *warehouse, int *modify_flag, char *user_name, FILE* log_file) {
    int info_flag, order_flag;
    char save_flag[2];

    printf("排序依据（输入负数可退出）：1.编号 2.名称 3.分类 4.价格 5.库存数量 6.生产日期 7.保质期\n");
    do {
        get_int("请选择依据编号：", &info_flag);
        if (info_flag < 0) return 0;
        if (info_flag < 1 || info_flag > 7) printf("警告：没有该依据编号，请重新输入！\n");
    } while (info_flag < 1 || info_flag > 7);

    printf("顺序选择：1.正序 2.倒序\n");
    do {
        get_int("请选择顺序编号：", &order_flag);
        if (order_flag < 1 || order_flag > 2) printf("警告：没有该顺序编号，请重新输入！\n");
    } while (order_flag < 1 || order_flag > 2);

    get_string("是否将排序结果保存到文件(y/n)", save_flag, 2);

    fprintf(log_file, "%s INFO: %s 对商品做了排序。\n", current_time(), user_name);

    if (tolower(save_flag[0]) == 'y') *modify_flag = 1;
    else *modify_flag = 0;

    if (info_flag == 1) {
        insertion_sorting_id(warehouse);
    }
    else if (info_flag == 2) {
        insertion_sorting_name(warehouse);
    }
    else if (info_flag == 3) {
        insertion_sorting_category(warehouse);
    }
    else if (info_flag == 4) {
        insertion_sorting_price(warehouse);
    }
    else if (info_flag == 5) {
        insertion_sorting_stock_quantity(warehouse);
    }
    else if (info_flag == 6) {
        insertion_sorting_production_date(warehouse);
    }
    else if (info_flag == 7) {
        insertion_sorting_shelf_life(warehouse);
    }

    return order_flag;
}

/**
 * @brief 检查指定的商品 id 在仓库中是否存在。
 * @details 此函数通过遍历商品列表，确保新商品的 id 唯一性，避免数据重复。
 * @param[in] warehouse 指向 warehouse 结构体的指针，用于获取所有商品的 id 字段。
 * @param[in] new_id 用于与现有商品 id 字段比较的整形值，原则上不应该是负数。
 * @retval 0 new_id 没有与现有商品 id 重复。
 * @retval 1 new_id 与现有商品 id 重复。
 * @note warehouse->end_quantity 应该正确指向数组最后一位，否则会导致数组越界访问与垃圾值匹配返回错误结果。
 */
int check_repeated_id(const warehouse *warehouse, const int new_id) {
    for (int i = 0; i < warehouse->end_quantity; i++) {
        if (new_id == warehouse->warehouse_address[i].id) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief 打印仓库中指定位置的商品信息。
 * @details 此函数根据给定的位置索引，通过数组索引访问的方式从商品数组中获取对应商品的信息，并将其所有成员按照固定格式打印到标准输出。
 *          如果商品的保质期(shelf_life)为0，则输出"保质期【无】"。
 * @param[in] warehouse_address 指向 merchandise 结构体数组的指针。
 * @param[in] location_number 要打印的商品在数组中的位置索引，该值应该在 0 和 warehouse->end_quantity 之间（包含二者）。
 * @return 无。
 * @note 函数内部直接使用数组索引访问，调用者需确保 location_number 的合法性，否则会导致数组越界得到垃圾值。
 */
void merchandise_info_print(merchandise *warehouse_address, const int location_number) {
    printf("编号【%d】，名称【%s】，分类【%s】，价格【%.2f】，库存数量【%d】，生产日期【%d】，",
        warehouse_address[location_number].id,
        warehouse_address[location_number].name,
        warehouse_address[location_number].category,
        warehouse_address[location_number].price,
        warehouse_address[location_number].stock_quantity,
        warehouse_address[location_number].production_date);
    if (warehouse_address[location_number].shelf_life) {
        printf("保质期【%d个月】\n", warehouse_address[location_number].shelf_life);
    }
    else {
        printf("保质期【无】\n");
    }
}

/**
 * @brief 检查仓库的存储情况并决定是否扩容或缩小。
 * @details 该函数检查 warehouse 结构体中的 end_quantity 字段是否大于 total_quantity 字段，
 *          如果是则将当前 total_quantity 扩大 2 倍并重新分配空间，
 *          如果不是则检查 end_quantity 字段是否已经小于 total_quantity 字段的二分之一，
 *          如果是则将当前 total_quantity 缩小到原本的二分之一并重新分配空间。
 *          如果不是则表明仓库空间无需调整。
 * @param[in] warehouse 指向 warehouse 结构体的指针，用于获取并判断目标仓库存储情况。
 * @retval 0 扩容或缩小成功，或无需变动。
 * @retval 1 扩容失败。
 * @retval 2 缩小失败。
 */
int warehouse_capacity_check(warehouse *warehouse) {
    if (warehouse->end_quantity >= warehouse->total_quantity) {
        if (warehouse_adjust(warehouse, 1)) {
            return 1;
        }
    }
    else if (warehouse->end_quantity < warehouse->total_quantity / 2) {
        if (warehouse_adjust(warehouse, 0)) {
            return 2;
        }
    }

    return 0;
}

/**
 * @brief 调整仓库可存放商品数量。
 * @details 该函数根据 adjust_flag 的值，对仓库的总容量进行扩容或减半操作，
 *          - 加倍操作：若当前容量未超过 INT_MAX 的一半，则容量翻倍；否则设置为 INT_MAX。
 *          - 减半操作：若当前容量大于1，则执行整数除法（截断小数部分）；否则容量保持为1。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 total_quantity 字段。
 * @param[in] adjust_flag 布尔类型标志，为 true 时尝试扩容，为 false 尝试减半。
 * @return 可存放商品数量有变动时返回 1，没有则返回 0。
 * @note 总容量最大值只能是 INT_MAX 表示的值，最小值只能是 1。
 */

static int adjust_quantity(warehouse *warehouse, const bool adjust_flag) {
    const int check_quantity = warehouse->total_quantity;

    if (adjust_flag) {
        if (warehouse->total_quantity > INT_MAX / 2) warehouse->total_quantity = INT_MAX;
        else warehouse->total_quantity *= 2;
    }
    else {
        if (warehouse->total_quantity <= 1) warehouse->total_quantity = 1;
        else warehouse->total_quantity /= 2;
    }

    if (warehouse->total_quantity == check_quantity) return 0;
    return 1;
}

/**
 * @brief 调整仓库的存储空间。
 * @details 该函数依据仓库总容量（total_quantity），使用 realloc 重新分配存储商品数据的存储空间，
 *          如果分配失败保持原有仓库不变。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 成员。
 * @return 调整成功返回 0，失败返回 1。
 */
static int adjust_warehouse_storage(warehouse *warehouse) {
    merchandise *temp_warehouse_address = realloc(warehouse->warehouse_address, sizeof(merchandise) * warehouse->total_quantity);
    if (temp_warehouse_address == NULL) {
        return 1;
    }
    warehouse->warehouse_address = temp_warehouse_address;
    return 0;
}

/**
 * @brief 调整仓库商品可存放空间。
 * @details 该函数根据 adjust_flag 的值使用 adjust_quantity 方法对仓库总容量（total_quantity）进行扩容或减半，
 *          然后调用 adjust_warehouse_storage 方法对仓库存储空间进行调整。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将其共享给工作方法。
 * @param[in] adjust_flag 布尔类型标志，为 true 时进行扩容，为 false 时进行减半。
 * @return 调整成功时返回 0，否则返回 1。
 * @note 如果仓库总容量没有变动，不会对仓库空间进行调整。
 */
int warehouse_adjust(warehouse *warehouse, const bool adjust_flag) {
    const int original_quantity = warehouse->total_quantity;

    if (adjust_quantity(warehouse, adjust_flag)) {
        if (adjust_warehouse_storage(warehouse)) {
            warehouse->total_quantity = original_quantity;
            return 1;
        }
    }
    return 0;
}
