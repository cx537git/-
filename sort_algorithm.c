/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：sort_algorithm.c
 * 作者：cx537
 * 创建日期：2025-09-21
 *
 * 描述：
 *    各种排序算法的实现，用于对商品信息按不同属性进行排序。
 */

#include "sort_algorithm.h"
#include <string.h>

/**
 * @brief 根据商品编码对商品数组进行升序排序。
 * @details 该函数采用插入排序算法对商品进行升序排序，
 *          排序过程通过直接移动 merchandise 结构体完成，确保所有商品数据同步更新，
 *          时间复杂度：平均与最坏情况为 O(n²)，最好情况（已有序）为 O(n)。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 数组中元素顺序。
 */
void insertion_sorting_id(const warehouse *warehouse) {
    for (int i = 1; i < warehouse->end_quantity; i++) {
        const int current_value = warehouse->warehouse_address[i].id;
        const merchandise current_address = warehouse->warehouse_address[i];
        int j = i - 1;

        while (j >= 0 && warehouse->warehouse_address[j].id > current_value) {
            warehouse->warehouse_address[j + 1] = warehouse->warehouse_address[j];
            j--;
        }

        warehouse->warehouse_address[j + 1] = current_address;
    }
}

/**
 * @brief 根据商品名称对商品数组进行升序排序。
 * @details 该函数采用插入排序算法对商品进行升序排序，
 *          排序过程通过直接移动 merchandise 结构体完成，确保所有商品数据同步更新，
 *          时间复杂度：平均与最坏情况为 O(n²)，最好情况（已有序）为 O(n)。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 数组中元素顺序。
 */
void insertion_sorting_name(const warehouse *warehouse) {
    for (int i = 1; i < warehouse->end_quantity; i++) {
        const char *current_value = warehouse->warehouse_address[i].name;
        const merchandise current_address = warehouse->warehouse_address[i];
        int j = i - 1;

        while (j >= 0 && strcmp(warehouse->warehouse_address[j].name, current_value) > 0) {
            warehouse->warehouse_address[j + 1] = warehouse->warehouse_address[j];
            j--;
        }

        warehouse->warehouse_address[j + 1] = current_address;
    }
}

/**
 * @brief 根据商品分类对商品数组进行升序排序。
 * @details 该函数采用插入排序算法对商品进行升序排序，
 *          排序过程通过直接移动 merchandise 结构体完成，确保所有商品数据同步更新，
 *          时间复杂度：平均与最坏情况为 O(n²)，最好情况（已有序）为 O(n)。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 数组中元素顺序。
 */
void insertion_sorting_category(const warehouse *warehouse) {
    for (int i = 1; i < warehouse->end_quantity; i++) {
        const char *current_value = warehouse->warehouse_address[i].category;
        const merchandise current_address = warehouse->warehouse_address[i];
        int j = i - 1;

        while (j >= 0 && strcmp(warehouse->warehouse_address[j].category, current_value) > 0) {
            warehouse->warehouse_address[j + 1] = warehouse->warehouse_address[j];
            j--;
        }

        warehouse->warehouse_address[j + 1] = current_address;
    }
}

/**
 * @brief 根据商品价格对商品数组进行升序排序。
 * @details 该函数采用插入排序算法对商品进行升序排序，
 *          排序过程通过直接移动 merchandise 结构体完成，确保所有商品数据同步更新，
 *          时间复杂度：平均与最坏情况为 O(n²)，最好情况（已有序）为 O(n)。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 数组中元素顺序。
 */
void insertion_sorting_price(const warehouse *warehouse) {
    for (int i = 1; i < warehouse->end_quantity; i++) {
        const double current_value = warehouse->warehouse_address[i].price;
        const merchandise current_address = warehouse->warehouse_address[i];
        int j = i - 1;

        while (j >= 0 && warehouse->warehouse_address[j].price > current_value) {
            warehouse->warehouse_address[j + 1] = warehouse->warehouse_address[j];
            j--;
        }

        warehouse->warehouse_address[j + 1] = current_address;
    }
}

/**
 * @brief 根据商品库存数量对商品数组进行升序排序。
 * @details 该函数采用插入排序算法对商品进行升序排序，
 *          排序过程通过直接移动 merchandise 结构体完成，确保所有商品数据同步更新，
 *          时间复杂度：平均与最坏情况为 O(n²)，最好情况（已有序）为 O(n)。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 数组中元素顺序。
 */
void insertion_sorting_stock_quantity(const warehouse *warehouse) {
    for (int i = 1; i < warehouse->end_quantity; i++) {
        const int current_value = warehouse->warehouse_address[i].stock_quantity;
        const merchandise current_address = warehouse->warehouse_address[i];
        int j = i - 1;

        while (j >= 0 && warehouse->warehouse_address[j].stock_quantity > current_value) {
            warehouse->warehouse_address[j + 1] = warehouse->warehouse_address[j];
            j--;
        }

        warehouse->warehouse_address[j + 1] = current_address;
    }
}

/**
 * @brief 根据商品生产日期对商品数组进行升序排序。
 * @details 该函数采用插入排序算法对商品进行升序排序，
 *          排序过程通过直接移动 merchandise 结构体完成，确保所有商品数据同步更新，
 *          时间复杂度：平均与最坏情况为 O(n²)，最好情况（已有序）为 O(n)。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 数组中元素顺序。
 */
void insertion_sorting_production_date(const warehouse *warehouse) {
    for (int i = 1; i < warehouse->end_quantity; i++) {
        const int current_value = warehouse->warehouse_address[i].production_date;
        const merchandise current_address = warehouse->warehouse_address[i];
        int j = i - 1;

        while (j >= 0 && warehouse->warehouse_address[j].production_date > current_value) {
            warehouse->warehouse_address[j + 1] = warehouse->warehouse_address[j];
            j--;
        }

        warehouse->warehouse_address[j + 1] = current_address;
    }
}

/**
 * @brief 根据商品保质期对商品数组进行升序排序。
 * @details 该函数采用插入排序算法对商品进行升序排序，
 *          排序过程通过直接移动 merchandise 结构体完成，确保所有商品数据同步更新，
 *          时间复杂度：平均与最坏情况为 O(n²)，最好情况（已有序）为 O(n)。
 * @param[in, out] warehouse 指向 warehouse 结构体的指针，函数将修改其 warehouse_address 数组中元素顺序。
 */
void insertion_sorting_shelf_life(const warehouse *warehouse) {
    for (int i = 1; i < warehouse->end_quantity; i++) {
        const int current_value = warehouse->warehouse_address[i].shelf_life;
        const merchandise current_address = warehouse->warehouse_address[i];
        int j = i - 1;

        while (j >= 0 && warehouse->warehouse_address[j].shelf_life > current_value) {
            warehouse->warehouse_address[j + 1] = warehouse->warehouse_address[j];
            j--;
        }

        warehouse->warehouse_address[j + 1] = current_address;
    }
}