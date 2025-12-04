/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：user_io.c
 * 作者：cx537
 * 创建日期：2025-09-13
 *
 * 描述：
 *    用户输入处理功能实现，提供安全的用户输入获取方法。
 */

#include "user_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_utils.h"

/**
 * @brief 获取用户输入的整数值。
 * @details 该函数通过标准输入向用户获取一个整数值，如果用户输入的不是有效的整数，
 *          函数会重复提示用户重新输入，直到获得有效输入。
 * @param[in] text 指向提示文本的指针，函数将其打印到标准输出作为输入提示。
 * @param[out] target 指向整型变量的指针，函数将获取到的有效整数值存入其中。
 */
void get_int(char* text, int* target) {
    char user_input[MAX_INPUT];
    char *end_string;

    do {
        printf("%s", text);
        get_input(user_input, MAX_INPUT);
        *target = strtol(user_input, &end_string, 10);
    } while (*end_string != '\0' || end_string == user_input);  // 如果 *end_string 不等于 0 说明有非数组字符，如果跟输入相同则说明输入空字符
}

/**
 * @brief 获取用户输入的双精度浮点数。
 * @details 该函数通过标准输入向用户获取一个双精度浮点数，如果用户输入的不是有效的浮点数，
 *          函数会重复提示用户重新输入，直到获得有效输入。
 * @param[in] text 指向提示文本的指针，函数将其打印到标准输出作为输入提示。
 * @param[out] target 指向双精度浮点型变量的指针，函数将获取到的有效浮点数值存入其中。
 */
void get_double(char *text, double *target) {
    char user_input[MAX_INPUT];
    char *end_string;

    do {
        printf("%s", text);
        get_input(user_input, MAX_INPUT);
        *target = strtod(user_input, &end_string);
    } while (*end_string != '\0' || end_string == user_input);
}

/**
 * @brief 从标准输入获取字符串。
 * @details 该函数从标准输入向用户获取字符串，需要注意的是 max_count 一定要是目标数量加上一位终止符，
 *          如果打算获取 13 个字符，那么 max_count 就应该是 14。
 * @param text 指向字符串的指针，函数将其作为提示打印到标准输出。
 * @param target 指向字符串的指针，函数将获取到的字符串存入其中。
 * @param max_count 能写入的最大值，应该是目标数量加一位终止符。
 */
void get_string(char *text, char *target, const int max_count) {
    printf("%s", text);
    get_input(target, max_count);
}

/**
 * @brief 从标准输入流中获取一行用户输入。
 * @details 该函数从标准输入(stdin)中读取一行用户输入，最多读取[max_count]个字符。
 *          如果[max_count]小于或等于0，则使用默认的MAX_INPUT作为限制长度。
 *          当输入获取异常时会重复尝试三次，超过三次则终止程序。
 * @param[out] user_input 指向字符数组的指针，函数将读取到的输入存入其中。
 * @param[in] max_count 指定最大读取字符数，包括终止符。
 * @retval 0 成功获取用户输入。
 * @retval EXIT_FAILURE 输入尝试超过三次仍失败，程序终止。
 */
int get_input(char *user_input, const int max_count) {
    int count = 0;

    while (fgets(user_input, max_count, stdin) == NULL && count < 3) {
        printf("第%d次输入警告：请检查输入内容和输入长度！\n请重新输入：", count);
        count++;
    }

    if (strstr(user_input, "\n") == NULL) {  // 检查 \n 是否被读取，没读取时清空缓冲区
        clear_input_buffer();
    }

    if (count >= 3) {
        printf("异常：输入程序异常，程序已退出！");
        exit(EXIT_FAILURE);
    }

    // 将每行最后的换行符换成 '\0'，方便后续值转换处理。
    user_input[strcspn(user_input, "\n")] = '\0';

    return 0;
}

/**
 * @brief 清空输入缓冲区。
 * @details 该函数不断从输入流中读取字符，直到遇到换行符或文件结束符为止，
 *          用于清空输入缓冲区中残留的数据。
 */
void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
