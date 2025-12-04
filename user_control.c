/*
 * Copyright (c) 2025 cx537
 *
 * 本软件在MIT许可证下发布。有关详细信息，请参阅随附的LICENSE文件。
 * 
 * 文件名：user_control.c
 * 作者：cx537
 * 创建日期：2025-09-29
 *
 * 描述：
 *    用户账户管理和权限控制功能实现，包括用户登录、权限检查、密码修改等操作。
 */

#include "user_control.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "user_io.h"

/**
 * @brief 向用户获取账号密码并验证。
 * @details 该函数通过标准输入向用户获取账号密码并与用户表进行对比，不通过时重复获取。
 * @param account 指向 account_info 结构体的指针，函数将访问其所有成员。
 * @param account_table 指向 account_table 的指针，函数将访问其成员。
 * @return 如果账号验证成功，返回其在用户表中的位置。
 */
int user_login(account_info *account, account_table *account_table) {
    int verification_flag = 0;

    do {
        user_get_account(account);
        verification_flag = user_verify_account(account, account_table);
        switch (verification_flag) {
            case -1: {
                printf("没有对应账号！\n");
                system("pause");
                break;
            }
            case -2: {
                printf("密码错误！\n");
                system("pause");
                break;
            }
            default: break;
        }
    } while (verification_flag < 0);

    return verification_flag;
}

/**
 * @brief 检验指定用户是否有指定权限。
 * @details 该函数通过数组索引的方式找到指定用户的指定位权限，并验证是否有效，有效时返回 1，否则返回 0。
 * @param user_index 用于索引指定用户的整数。
 * @param p_location 用于索引权限位的整数。
 * @param account_table 指向 account_tabel 结构体的指针，函数将访问其成员。
 * @return 拥有指定位权限返回 1，否则返回 0。
 */
int user_privilege_check(const int user_index, const int p_location, const account_table *account_table) {
    if (account_table->account_table[user_index].user_privilege[p_location] == '1') {
        return 1;
    }
    return 0;
}

/**
 * @brief 修改用户密码。
 * @details 该函数通过数组索引的方式验证申请修改密码的用户，
 *          如果是 root 用户则询问其要修改的目标账号，
 *          当目标是其自身时，验证其原账号密码并获取新密码，通过数组索引方式修改其用户表密码，
 *          如果目标是普通用户则不需要原账号密码，函数通过遍历用户表找到指定账号并修改密码，找不到时返回错误值。
 *          如果是普通用户则询问其原账号密码并获取新密码更改。
 *          当用户提供的原账号密码错误时拒绝修改，并返回错误值。
 *          修改成功返回 0。
 * @param user_index 整数值，用于索引申请修改密码的用户。
 * @param account_table 指向 account_table 结构体的指针，函数将修改其成员。
 * @retval 0 修改成功。
 * @retval 1 找不到指定账号。
 * @retval 2 原密码错误。
 */
int user_password_modify(const int user_index, account_table *account_table) {
    char user_name[USER_NAME_LENGTH];
    char user_password[USER_PASSWORD_LENGTH];
    char new_password[USER_PASSWORD_LENGTH];

    system("cls");
    if (strcmp(account_table->account_table[user_index].user_name, "root") == 0) {
        get_string("请输入要修改的用户名：", user_name, USER_NAME_LENGTH);

        if (strcmp(user_name, "root") == 0) {
            get_string("请输入原密码：", user_password, USER_PASSWORD_LENGTH);
            if (strcmp(account_table->account_table[user_index].user_pwd, user_password) == 0) {
                get_string("请输入新密码：", new_password, USER_PASSWORD_LENGTH);
                strcpy(account_table->account_table[user_index].user_pwd, new_password);
                return 0;
            }
            printf("提示：原密码错误！\n");
            system("pause");
            return 2;
        }
        for (int i = 0; i < account_table->user_exist_quantity; i++) {
            if (strcmp(user_name, account_table->account_table[i].user_name) == 0) {
                get_string("请输入新密码：", new_password, USER_PASSWORD_LENGTH);
                strcpy(account_table->account_table[i].user_pwd, new_password);
                return 0;
            }
        }
        printf("提示：找不到对应账号!\n");
        system("pause");
        return 1;
    }

    get_string("请输入原密码：", user_password, USER_PASSWORD_LENGTH);
    if (strcmp(account_table->account_table[user_index].user_pwd, user_password) == 0) {
        get_string("请输入新密码：", new_password, USER_PASSWORD_LENGTH);
        strcpy(account_table->account_table[user_index].user_pwd, new_password);
        return 0;
    }
    printf("提示：原密码错误！\n");
    system("pause");
    return 2;
}

/**
 * @brief 添加新的账户。
 * @details 该函数通过数组索引方式检查功能访问者，如果不是 root 则发出警告并退出，
 *          如果是 root 则向其获取新用户相关信息并写入用户表，
 *          用户名不可为空，不可和用户表已有用户重复，用户密码可为空，
 *          用户权限格式错误或为空时设置为默认权限，
 *          当用户表已满时会发出警告并返回错误码。
 * @param user_index 整数值，用于索引申请添加账户的用户。
 * @param account_table 指向 account_table 结构体的指针，函数将修改其成员。
 * @retval 0 添加成功。
 * @retval 1 非 root 用户申请。
 * @retval 2 用户表已满。
 * @note 将函数中的判断条件取消后普通用户即可访问改方法。
 */
int user_account_add(const int user_index, account_table *account_table) {
    system("cls");
    account_info new_account;

    if (strcmp(account_table->account_table[user_index].user_name, "root") == 0) {
        if (account_table->user_exist_quantity >= account_table->user_max_quantity) {
            printf("警告：用户表已满，请删除无用账户后重试！\n");
            system("pause");
            return 2;
        }
        int check_flag;
        do {
            check_flag = 0;
            get_string("请输入新的用户名：", new_account.user_name, USER_NAME_LENGTH);
            if (strcmp(new_account.user_name, "") == 0) {
                printf("警告：账户名不能为空。\n");
                check_flag = 1;
            }
            if (get_user_index(new_account.user_name, account_table) != -1) {
                printf("警告：该账号已被创建，不得创建重复用户。\n");
                check_flag = 1;
            }
        } while (check_flag);

        get_string("请输入新用户的密码：", new_account.user_pwd, USER_PASSWORD_LENGTH);

        printf("权限位对应功能：退出系统、查看商品、查询商品、录入商品、修改商品、删除商品、排序商品、修改密码、添加用户、删除用户、修改权限、查看用户、退出登录。\n");
        printf("请输入新用户的权限（%d位数字-0、1，从左起为第一个功能，为空或格式错误时设置默认值）：", USER_PRIVILEGE_LENGTH-1);
        get_string("", new_account.user_privilege, USER_PRIVILEGE_LENGTH);
        if (strlen(new_account.user_privilege) != USER_PRIVILEGE_LENGTH-1 || strcmp(new_account.user_privilege, "") == 0) {
            strcpy(new_account.user_privilege, DEFAULT_USER_PRIVILEGE);
        }
        account_table->account_table[account_table->user_exist_quantity] = new_account;
        account_table->user_exist_quantity++;
        printf("提示：%s 账户添加成功。\n", new_account.user_name);
        return 0;
    }

    printf("警告：只有 root 用户能添加用户！\n");
    system("pause");
    return 1;
}

/**
 * @brief 删除指定用户。
 * @details 该函数通过数组索引检查功能访问者，如果不是 root 账号则发起警告并退出，
 *          如果为 root 用户则向其获取待删除用户名，通过遍历用户表的方式找到指定用户位置，
 *          将其后数据往前进行覆盖，最后将用户表用户存在数量标志（user_exist_quantity）减一，
 *          找不到指定用户则不进行任何操作。
 * @param user_index 整数值，用于索引申请删除账号的用户。
 * @param account_table 指向 account_table 的指针，函数将修改其成员。
 * @retval 0 修改成功。
 * @ratval 1 非 root 用户申请。
 * @retval 2 找不到指定用户。
 * @note 将函数中的判断条件取消后普通用户即可访问改方法。
 */
int user_account_delete(const int user_index, account_table *account_table) {
    system("cls");
    char user_name[USER_NAME_LENGTH];

    if (strcmp(account_table->account_table[user_index].user_name, "root") == 0) {
        int start_flag = 0;

        get_string("请输入要删除的用户名：", user_name, USER_NAME_LENGTH);
        for (int i = 0; i < account_table->user_exist_quantity; i++) {
            if (strcmp(user_name, account_table->account_table[i].user_name) == 0) {
                start_flag = 1;
            }
            if (start_flag && i < account_table->user_exist_quantity - 1) {
                account_table->account_table[i] = account_table->account_table[i + 1];
            }
        }
        if (start_flag) {
            account_table->user_exist_quantity--;
            printf("提示：%s 账户已被删除！\n", user_name);
            system("pause");
            return 0;
        }
        printf("提示：没有找到指定用户。\n");
        system("pause");
        return 2;
    }
    printf("警告：只有 root 用户能删除用户！\n");
    system("pause");
    return 1;
}

/**
 * @brief 修改指定用户权限。
 * @details 该函数通过数组索引方式检查功能访问者，如果不是 root 用户则发出警告并退出，
 *          如果是 root 用户则向其获取待修改用户名和新权限，找不到指定用户时给出提示并退出，
 *          如果获取的权限不符合权限格式时则设置为默认值并给出警告。
 * @param user_index 整数值，用于索引申请修改权限的用户。
 * @param account_table 指向 account_table 结构体的指针，函数将修改其成员。
 * @retval 0 修改成功。
 * @retval 1 非 root 用户申请。
 * @retval 2 找不到指定用户。
 * @note 将函数中的判断条件取消后普通用户即可访问改方法。
 */
int user_privilege_modify(const int user_index, account_table *account_table) {
    system("cls");
    if (strcmp(account_table->account_table[user_index].user_name, "root") == 0) {
        char user_name[USER_NAME_LENGTH];
        char new_privilege[USER_PRIVILEGE_LENGTH];
        get_string("请输入待修改权限的用户名：", user_name, USER_NAME_LENGTH+1);
        const int target_index = get_user_index(user_name, account_table);

        if (target_index == -1) {
            printf("提示：没有找到指定用户。\n");
            system("pause");
            return 2;
        }
        printf("权限位对应功能：退出系统、查看商品、查询商品、录入商品、修改商品、删除商品、排序商品、修改密码、添加用户、删除用户、修改权限、查看用户、退出登录。\n");
        printf("请输入新用户的权限（%d位数字-0、1，从左起为第一个功能，为空或格式错误时设置默认值）：", USER_PRIVILEGE_LENGTH-1);
        get_string("", new_privilege, USER_PRIVILEGE_LENGTH);
        if (strlen(new_privilege) != USER_PRIVILEGE_LENGTH-1 || strcmp(new_privilege, "") == 0) {
            strcpy(new_privilege, DEFAULT_USER_PRIVILEGE);
            printf("警告：格式错误，已经该用户权限设置为默认值。\n");
            system("pause");
            return 0;
        }
        strcpy(account_table->account_table[target_index].user_privilege, new_privilege);
        printf("提示：%s 用户权限已被设置为 %s。\n", user_name, new_privilege);
        system("pause");
        return 0;
    }
    printf("警告：只有 root 用户能删除用户！\n");
    system("pause");
    return 1;
}

/**
 * @brief 打印用户表。
 * @details 该函数遍历用户表并把所有用户数据按指定格式打印，
 *          由于密码为敏感数据，该函数并不打印密码。
 * @param account_table 指向 account_table 结构体的指针，函数将访问其所有成员。
 */
void user_show_all(const account_table *account_table) {
    system("cls");
    for (int i = 0; i < account_table->user_exist_quantity; i++) {
        printf("%d.账号：%s，权限：%s\n",
            i+1,
            account_table->account_table[i].user_name,
            account_table->account_table[i].user_privilege
            );
    }
    system("pause");
}

/**
 * @brief 查找用户索引值。
 * @details 该函数通过遍历用户表，根据用户名查找指定用户的索引，找到时返回索引号，找不到返回 -1。
 * @param user_name 指向用户名字符串的指针，函数将其与用户表对比。
 * @param account_table 指向 account_table 结构体的指针，函数将访问其所有成员。
 * @return 用户存在返回其索引值，否则返回 -1。
 */
static int get_user_index(const char *user_name, const account_table *account_table) {
    for (int i = 0; i < account_table->user_exist_quantity; i++) {
        if (strcmp(user_name, account_table->account_table[i].user_name) == 0) {
            return i;
        }
    }
    return -1;
}

/**
 * @brief 检查是否存在 root 用户，没有的话将补充密码为空的 root 用户。
 * @details 该函数通过数组遍历方式检查用户表中是否存在 root 用户，如果不存在且
 *          - 用户表已满，则将最后一个用户替换为空密码的 root 用户。
 *          - 用户表未满，则在用户表最后一位插入 root 用户。
 *          如果存在 root 则不进行任何操作。
 * @param account_table 指向 account_table 的指针，函数将操作其成员。
 */
void user_root_protect(account_table *account_table) {
    int exist_flag = 1;  /*< 存在标志，0 为存在，1 为不存在。 */

    for (int i = 0; i < account_table->user_exist_quantity; i++) {
        if (strcmp(account_table->account_table[i].user_name, "root") == 0) {
            exist_flag = 0;
        }
    }

    if (exist_flag) {
        if (account_table->user_exist_quantity >= account_table->user_max_quantity) {
            strcpy(account_table->account_table[account_table->user_max_quantity].user_name, "root");
            strcpy(account_table->account_table[account_table->user_max_quantity].user_pwd, "");
            strcpy(account_table->account_table[account_table->user_max_quantity].user_privilege, DEFAULT_ROOT_PRIVILEGE);
        }
        else {
            strcpy(account_table->account_table[account_table->user_exist_quantity].user_name, "root");
            strcpy(account_table->account_table[account_table->user_exist_quantity].user_pwd, "");
            strcpy(account_table->account_table[account_table->user_exist_quantity].user_privilege, DEFAULT_USER_PRIVILEGE);
            account_table->user_exist_quantity++;
        }
    }
}

/**
 * @brief 获取用户的账号密码。
 * @details 该函数通过标准输入获取用户的用户密码并存储，用于与用户表做对比，
 *          用户账号和密码分别不能高于 USER_NAME_LENGTH 和 USER_PASSWORD_LENGTH 字符。
 * @param account 指向 account_info 结构体的指针，函数将修改其成员。
 */
static void user_get_account(account_info *account) {
    system("cls");
    printf("欢迎来到商品信息管理后台！\n");
    printf("请输入账号（最多支持%d个字符）：", USER_NAME_LENGTH-1);
    get_input(account->user_name, USER_NAME_LENGTH);
    printf("请输入密码（最多支持%d个字符）：", USER_PASSWORD_LENGTH-1);
    get_input(account->user_pwd, USER_PASSWORD_LENGTH);
}

/**
 * @brief 验证用户的账号密码。
 * @details 该函数通过遍历用户表，将用户给予的账号密码与用户表进行对比并返回对应状态值。
 * @param account 指向 account_info 结构体的指针，函数将访问其所有成员。
 * @param account_table 指向 account_table 的指针，函数将访问其成员。
 * @retval i 验证通过，用户所处用户表位置。
 * @retval -1 找不到指定账号。
 * @retval -2 密码错误。
 */
static int user_verify_account(const account_info *account, const account_table *account_table) {
    const int target_index = get_user_index(account->user_name, account_table);

    if (target_index != -1) {
        if (strcmp(account_table->account_table[target_index].user_name, account->user_name) == 0) {
            if (strcmp(account_table->account_table[target_index].user_pwd, account->user_pwd) == 0) {
                return target_index;
            }
            return -2;
        }
    }
    return -1;
}
