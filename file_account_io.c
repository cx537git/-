/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：file_account_io.c
 * 作者：cx537
 * 创建日期：2025-10-17
 *
 * 描述：
 *    账户信息的文件读写操作实现，包括从文件加载账户数据和将账户数据保存到文件。
 */

#include "file_account_io.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief 从用户账号文件中读取所有用户账号信息。
 * @details 该函数从文件中读取用户账号信息，其使用状态机机制保证每个账户一定会有密码和权限值，
 *          如果检测到账号无密码会将其密码设置为空值，
 *          如果检测到账号无权限值或者权限值出错则会将用户设置为默认权限，
 *          当读取数量超出限制时或文件无法打开时会返回状态码。
 * @param[in] file_name 指向用户账号文件地址的指针，函数将会访问该文件内容。
 * @param[in, out] target_account_table 指向 account_table 结构体的指针，函数将会修改其成员。
 * @retval 0 成功读取所有用户信息，无异常。
 * @retval 1 用户数量超过限定值，其后账户读取失败。
 * @retval 2 文件打开失败。
 */
int file_account_get(const char* file_name, account_table* target_account_table) {
    FILE *file = fopen(file_name, "r");

    if (file != NULL) {
        char temp_value[USER_MAX_LENGTH];
        int exception_pwd = 0;  /*< 状态值，0 为期盼用户名，1 为期盼密码值。 */
        int exception_privilege = 0;  /*< 状态值，0 为不期盼权限值，1 为期盼权限值。 */

        while (fgets(temp_value, USER_MAX_LENGTH, file) != NULL) {
            const size_t len = strlen(temp_value);
            if (len > 0 && temp_value[len - 1] == '\n') {
                temp_value[len - 1] = '\0';
            }

            if (strncmp(temp_value, "uz:", 3) == 0) {
                if (exception_pwd || exception_privilege) {
                    complete_user_field(target_account_table->account_table, target_account_table->user_exist_quantity, exception_pwd, exception_privilege);
                    if (++target_account_table->user_exist_quantity >= target_account_table->user_max_quantity) {
                        fclose(file);
                        return 1;
                    }
                }

                printf("DEBUG: Before storing username, index=%d, username='%s'\n", target_account_table->user_exist_quantity, temp_value+3);
                strcpy(target_account_table->account_table[target_account_table->user_exist_quantity].user_name, temp_value+3);
                strcpy(target_account_table->account_table[target_account_table->user_exist_quantity].user_pwd, "");
                exception_pwd = 1;
                exception_privilege = 1;
            }
            else if (strncmp(temp_value, "um:", 3) == 0) {
                if (exception_pwd) {
                    strcpy(target_account_table->account_table[target_account_table->user_exist_quantity].user_pwd, temp_value+3);
                    exception_pwd = 0;
                }
            }
            else if (strncmp(temp_value, "uq:", 3) == 0) {
                if (exception_privilege) {
                    if (strcmp(target_account_table->account_table[target_account_table->user_exist_quantity].user_name, "root") == 0) {
                        strcpy(target_account_table->account_table[target_account_table->user_exist_quantity].user_privilege, DEFAULT_ROOT_PRIVILEGE);
                    }
                    else {
                        if (strlen(temp_value) == 3+USER_PRIVILEGE_LENGTH-1) {
                            strcpy(target_account_table->account_table[target_account_table->user_exist_quantity].user_privilege, temp_value+3);
                        }
                        else {
                            strcpy(target_account_table->account_table[target_account_table->user_exist_quantity].user_privilege, DEFAULT_USER_PRIVILEGE);
                        }
                    }
                    exception_privilege = 0;
                }
            }

            if (exception_pwd == 0 && exception_privilege == 0) {
                if (++target_account_table->user_exist_quantity >= target_account_table->user_max_quantity) {
                    fclose(file);
                    return 1;
                }
            }
        }

        if (exception_pwd || exception_privilege) {
            complete_user_field(target_account_table->account_table, target_account_table->user_exist_quantity, exception_pwd, exception_privilege);

            if (++target_account_table->user_exist_quantity >= target_account_table->user_max_quantity) {
                fclose(file);
                return 1;
            }
        }

        fclose(file);
        return 0;
    }
    return 2;
}

/**
 * @brief 协助补充用户的密码和权限值。
 * @details 该函数通过数组索引的方式，根据指定的缺失值对用户账号相应的字段进行补充。
 * @param[out] target_account_info 指向 account_info 的指针，函数将修改其成员。
 * @param[in] index 用于指定目标用户的整数索引。
 * @param[in] missing_pwd 整数状态值，用于确认是否缺少密码，为 1 时缺失，为 0 时不缺失。
 * @param[in] missing_privilege 整数状态值，用于确认是否缺少权限值，为 1 时缺失，为 0 时不缺失。
 */
static void complete_user_field(account_info* target_account_info, const int index, const int missing_pwd, const int missing_privilege) {
    if (missing_pwd) {
        strcpy(target_account_info[index].user_pwd, "");
    }
    if (missing_privilege) {
        if (strcmp(target_account_info[index].user_name, "root") == 0) {
            strcpy(target_account_info[index].user_privilege, DEFAULT_ROOT_PRIVILEGE);
        }
        else {
            strcpy(target_account_info[index].user_privilege, DEFAULT_USER_PRIVILEGE);
        }
    }
}

/**
 * @brief 将所有用户账号信息写入文件中。
 * @details 该函数通过数组遍历将 account_info 数组，将所有用户账号信息以指定格式写入到目标文件中，当文件打开失败返回 0。
 * @param[in] file_name 指向用户账号文件地址的指针，函数将会修改该文件内容。
 * @param[in] target_account_table target_account_table 指向 account_table 结构体的指针，函数将会读取其所有 account_info 成员。
 * @retval 0 写入成功。
 * @retval 1 文件打开失败。
 * @retval 2 文件写入失败。
 */
int file_account_write(const char* file_name, const account_table* target_account_table) {
    FILE *file = fopen(file_name, "w");

    if (file != NULL) {
        for (int i = 0; i < target_account_table->user_exist_quantity; i++) {
            if (fprintf(file, "uz:%s\num:%s\nuq:%s\n", target_account_table->account_table[i].user_name, target_account_table->account_table[i].user_pwd, target_account_table->account_table[i].user_privilege) < 0) return 2;
        }
        fclose(file);
        return 0;
    }

    return 1;
}
