/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：sort_algorithm.h
 * 作者：cx537
 * 创建日期：2025-09-21
 *
 * 描述：
 *    排序算法函数声明头文件，包含各种商品信息排序算法的函数原型。
 */

#ifndef MERCHANDISEMANAGEMENTSYSTEM_SORT_ALGORITHM_H
#define MERCHANDISEMANAGEMENTSYSTEM_SORT_ALGORITHM_H

#include "data_utils.h"

void insertion_sorting_id(const warehouse *warehouse);
void insertion_sorting_name(const warehouse *warehouse);
void insertion_sorting_category(const warehouse *warehouse);
void insertion_sorting_price(const warehouse *warehouse);
void insertion_sorting_stock_quantity(const warehouse *warehouse);
void insertion_sorting_production_date(const warehouse *warehouse);
void insertion_sorting_shelf_life(const warehouse *warehouse);

#endif //MERCHANDISEMANAGEMENTSYSTEM_SORT_ALGORITHM_H