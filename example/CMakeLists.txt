#include <zubax_chibios/os.hpp>
cmake_minimum_required(VERSION 3.12)
project(ua_pci LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_COMPILE_EXPORT_COMPILE_COMMANDS ON)

# 包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/../firmware/src
    ${CMAKE_CURRENT_SOURCE_DIR}/../zubax_chibios
)

# 添加可执行文件
add_executable(modbus_test
    modbus_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../firmware/src/modbus.cpp
)

# 本地编译配置
target_compile_options(modbus_test PRIVATE
    -Wall
    -Wextra
    -Werror
    -g
    -O0
)

# 链接数学库（如果使用数学函数）
target_link_libraries(modbus_test m)