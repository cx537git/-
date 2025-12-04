/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：file_merchandise_io.c
 * 作者：cx537
 * 创建日期：2025-09-12
 *
 * 描述：
 *    商品信息的文件读写操作实现，包括从CSV文件加载商品数据和将商品数据保存到文件。
 */

#include "file_merchandise_io.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "basic_manager_system.h"

/**
 * @brief 从文件中读取商品数据到仓库中
 * @details 该函数需要传入数据文件路径及 warehouse 类型指针，
 *          成功获取文件内容后，其会将标准数据内容读取至 warehouse->address 仓库，
 *          如果文件为空则直接关闭文件。
 * @param[in] file_name 数据文件路径
 * @param[in, out] warehouse 指向仓库结构体的指针，函数将读取的数据存入其中
 * @return 无返回值
 */
void file_data_read(const char* file_name, warehouse *warehouse) {
    char file_line[MAX_INPUT];
    FILE *file = fopen(file_name, "r");

    if (file != NULL) {
        // 将标题行去除
        fgets(file_line, MAX_INPUT, file);

        while (fgets(file_line, MAX_INPUT, file)) {
            warehouse_capacity_check(warehouse);

            char *token = strtok(file_line, ",");
            if (token == NULL) continue;
            file_get_int(token, &warehouse->warehouse_address[warehouse->end_quantity].id);

            token = strtok(NULL, ",");
            if (token == NULL) continue;
            snprintf(warehouse->warehouse_address[warehouse->end_quantity].name, MAX_INPUT, "%s", token);

            token = strtok(NULL, ",");
            if (token == NULL) continue;
            snprintf(warehouse->warehouse_address[warehouse->end_quantity].category, MAX_INPUT, "%s", token);

            token = strtok(NULL, ",");
            if (token == NULL) continue;
            file_get_double(token, &warehouse->warehouse_address[warehouse->end_quantity].price);

            token = strtok(NULL, ",");
            if (token == NULL) continue;
            file_get_int(token, &warehouse->warehouse_address[warehouse->end_quantity].stock_quantity);

            token = strtok(NULL, ",");
            if (token == NULL) continue;
            file_get_int(token, &warehouse->warehouse_address[warehouse->end_quantity].production_date);

            token = strtok(NULL, ",");
            if (token == NULL) continue;
            file_get_int(token, &warehouse->warehouse_address[warehouse->end_quantity].shelf_life);

            warehouse->end_quantity++;
        }
        fclose(file);
    }
}

/**
 * @brief 向文件中追加写入商品数据
 * @details 该函数需要传入数据文件路径、warehouse类型指针和写入起始行，
 *          成功通过追加读写方式打开文件后，其会将标准数据内容写入到文件下一行中，
 *          当文件不存在首次创建时会先写入标题栏，
 * @param[in] file_name 数据文件路径
 * @param[in] warehouse 指向仓库结构体的指针
 * @param[in] start_row 写入起始行号
 * @retval 0 追加成功
 * @retval 1 文件无法打开导致追加失败
 */
int file_data_add(const char* file_name, const warehouse *warehouse, const int start_row) {
    int file_exist_flag = 0;
    if (access(file_name, 0) != 0) {
        file_exist_flag = 1;
    }
    FILE *file = fopen(file_name, "a+");

    if (file != NULL) {
        if (file_exist_flag) {
            fprintf(file, "%s\n", "编号,名称,分类,价格,库存数量,生产日期,保质期");
        }
        else {
            if (!fseek(file, -1, SEEK_END)) {
                if (fgetc(file) != '\n') {
                    fseek(file, 0, SEEK_END);
                    fputc('\n', file);
                }
            }
            fseek(file, 0, SEEK_END);
        }

        for (int i = start_row; i < warehouse->end_quantity; i++) {
            fprintf(file, "%i,%s,%s,%lf,%d,%d,%d\n",
                warehouse->warehouse_address[i].id,
                warehouse->warehouse_address[i].name,
                warehouse->warehouse_address[i].category,
                warehouse->warehouse_address[i].price,
                warehouse->warehouse_address[i].stock_quantity,
                warehouse->warehouse_address[i].production_date,
                warehouse->warehouse_address[i].shelf_life);
        }
        fclose(file);
    }
    else return 1;


    return 0;
}

/**
 * @brief 将仓库中的所有商品数据写入文件（覆盖模式）
 * @details 该函数需要传入数据文件路径和warehouse类型指针，
 *          成功通过覆写方式打开文件后，其会将全部标准数据内容写入到文件中，
 * @param[in] file_name 数据文件路径
 * @param[in] warehouse 指向仓库结构体的指针
 * @retval 0 写入成功
 * @retval 1 文件无法打开导致写入失败
 */
int file_data_write(const char* file_name, const warehouse *warehouse) {
    FILE *file = fopen(file_name, "w");

    if (file != NULL) {
        fprintf(file, "%s\n", "编号,名称,分类,价格,库存数量,生产日期,保质期");
        for (int i = 0; i < warehouse->end_quantity; i++) {
            fprintf(file, "%i,%s,%s,%lf,%d,%d,%d\n",
                warehouse->warehouse_address[i].id,
                warehouse->warehouse_address[i].name,
                warehouse->warehouse_address[i].category,
                warehouse->warehouse_address[i].price,
                warehouse->warehouse_address[i].stock_quantity,
                warehouse->warehouse_address[i].production_date,
                warehouse->warehouse_address[i].shelf_life);
        }
        fclose(file);
        return 0;
    }

    return 1;
}

/**
 * @brief 将字符串转换为整数并存储到目标变量中
 * @details 该函数将从文件中获取的文本转为整形并存储到 target 变量中。
 * @param[in] token 指向字符串的指针，函数将其转换为整数存储到 target 中
 * @param[out] target 指向整数的指针，函数将转换结果存储到该地址中
 * @return 无返回值
 */
void file_get_int(char *token, int *target) {
    char *end_string;

    token[strcspn(token, "\n")] = '\0';
    remove_space(token);
    *target = strtol(token, &end_string, 10);

    if (*end_string != '\0') {
        *target = -1;
    }
}

/**
 * @brief 将字符串转换为双精度浮点数并存储到目标变量中
 * @details 该函数将传入的 token 字符串处理转换为 double 类型后存入 target 中。
 * @param[in] token 指向字符串的指针，函数将其转换为浮点数存储到 target 中
 * @param[out] target 指向双精度浮点数的指针，函数将转换结果存储到该地址中
 * @return 无返回值
 */
void file_get_double(char *token, double *target) {
    char *end_string;

    token[strcspn(token, "\n")] = '\0';
    remove_space(token);
    *target = strtof(token, &end_string);

    if (*end_string != '\0') {
        *target = -1.0;
    }
}


/**
 * @brief 去除指定字符串中的空白字符
 * @details 该函数用于去除指定字符串中的空白。
 * @param[in,out] string 指向需要去除空格的字符串的指针
 * @return 无返回值
 */
void remove_space(char *string) {
    int i = 0, j = 0;

    while (string[i]) {
        if (string[i] != ' ') {
            string[j++] = string[i];
        }
        i++;
    }
    string[j] = '\0';
}

/**
 * @brief 构建程序工作目录下的完整文件路径
 * @details 该函数通过获取程序当前运行位置，将其与 file_name 拼接后返回完整工作路径。
 * @param[in] file_name 指向字符串的指针，函数将其作为文件路径的文件名
 * @return 获取工作目录路径成功时，返回程序工作目录与指定文件名拼接后的完整文件路径，否则返回 NULL
 */
char* get_file_full_path(const char *file_name) {
    char *cwd = getcwd(NULL, 0);
    const size_t total_len = strlen(cwd) + strlen(file_name) + 1;
    char *full_path = realloc(cwd, total_len);
    if (full_path == NULL) {
        free(cwd);
        return NULL;
    }
    strcat(full_path, file_name);
    return full_path;
}