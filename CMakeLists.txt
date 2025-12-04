cmake_minimum_required(VERSION 4.0)
project(MerchandiseManagementSystem C)

set(CMAKE_C_STANDARD 99)

add_executable(MMS main.c
        menu.h
        menu.c
        data_utils.h
        file_merchandise_io.c
        file_merchandise_io.h
        basic_manager_system.c
        basic_manager_system.h
        user_io.c
        user_io.h
        manager_system.c
        manager_system.h
        sort_algorithm.c
        sort_algorithm.h
        user_control.c
        user_control.h
        file_account_io.c
        file_account_io.h
        file_account_io.c
        log_fun.c
        log_fun.h
)
