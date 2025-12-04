# 商品管理系统 (Merchandise Management System)

一个基于C语言开发的命令行商品管理系统，具有商品信息管理、用户权限控制和数据持久化功能。

## 功能特性

### 商品管理
- 查看所有商品信息
- 查询指定商品
- 录入新增商品
- 修改商品信息
- 删除已有商品
- 排序已有商品

### 用户管理
- 用户登录验证
- 修改账号密码
- 添加新用户
- 删除指定用户
- 修改用户权限
- 查看所有用户

## 系统要求

- C编译器 (支持C99标准)
- CMake 3.10 或更高版本
- Windows操作系统 (当前版本针对Windows进行了特定优化)

## 编译和运行

### 使用CMake构建

```bash
# 克隆或下载项目后进入项目目录
cd MerchandiseManagementSystem

# 创建构建目录
mkdir build
cd build

# 生成构建文件
cmake ..

# 编译项目
make

# 运行程序
./MMS
```

### 在CLion中运行

1. 打开CLion IDE
2. 选择"Open"并导航到项目目录
3. CLion会自动检测CMakeLists.txt并配置项目
4. 点击"Run"按钮或按Shift+F10编译并运行程序

## 使用说明

1. 程序启动后会要求输入用户名和密码
2. 默认管理员账户:
   - 用户名: root
   - 密码: root
3. 登录后可根据菜单提示进行相应操作
4. 所有操作都会记录在日志文件中

## 文件结构

```
MerchandiseManagementSystem/
├── CMakeLists.txt                  # CMake构建配置文件
├── main.c                          # 程序入口点
├── data_utils.h                    # 核心数据结构定义
├── basic_manager_system.c/.h       # 基础商品管理功能
├── manager_system.c/.h             # 商品管理功能接口
├── user_control.c/.h               # 用户控制功能
├── user_io.c/.h                    # 用户输入输出处理
├── file_merchandise_io.c/.h        # 商品数据文件读写
├── file_account_io.c/.h            # 账户数据文件读写
├── menu.c/.h                       # 菜单显示功能
├── sort_algorithm.c/.h             # 排序算法实现
├── log_fun.c/.h                    # 日志功能实现
├── merchandise_data.csv            # 商品数据文件(运行时生成)
├── accounts.txt                    # 用户账户文件(运行时生成)
└── mms_log.txt                     # 系统日志文件(运行时生成)
```

## 许可证

本项目采用MIT许可证，详情请参阅[LICENSE](LICENSE)文件。