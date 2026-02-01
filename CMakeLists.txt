cmake_minimum_required(VERSION 3.16)

# 设置工具链 - 必须在project()之前设置
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_SOURCE_DIR}/cmake/arm-none-eabi-toolchain.cmake" CACHE FILEPATH "交叉编译工具链" FORCE)
# 设置Ninja为默认生成器（如果可用）

set(CMAKE_GENERATOR "Ninja" CACHE INTERNAL "Use Ninja generator by default")
message(STATUS "-------> Ninja build system detected, using Ninja as generator.")


# 主项目
project(ua_pci VERSION 1.0.0 LANGUAGES C CXX ASM)

# 启用编译数据库生成
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 设置构建类型
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 包含cmake模块目录
list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)

# 添加子项目
option(BUILD_FIRMWARE "构建firmware项目" ON)
option(BUILD_BOOTLOADER "构建bootloader项目" OFF)
option(BUILD_EXAMPLE "构建example项目" OFF)
option(DISABLE_WATCHDOG_DEBUG "在Debug模式下禁用看门狗（便于长时间调试）" OFF)

# ====================================================================
# Bootloader 构建集成 (支持增量编译)
# ====================================================================

# 设置 bootloader 相关路径
set(BOOTLOADER_DIR "${CMAKE_SOURCE_DIR}/bootloader")
set(BOOTLOADER_BUILD_DIR "${BOOTLOADER_DIR}/build")
set(BOOTLOADER_BIN_FILE "${BOOTLOADER_BUILD_DIR}/UAT.ExpressCabinet.bin")

# 检查 bootloader/Makefile 是否存在
if(NOT EXISTS "${BOOTLOADER_DIR}/Makefile")
    message(WARNING "Bootloader Makefile 不存在: ${BOOTLOADER_DIR}/Makefile")
endif()

# 收集 bootloader 源文件用于依赖检查
file(GLOB_RECURSE BOOTLOADER_SOURCES 
    "${BOOTLOADER_DIR}/src/*.c" 
    "${BOOTLOADER_DIR}/src/*.cpp" 
    "${BOOTLOADER_DIR}/src/*.h"
    "${BOOTLOADER_DIR}/Makefile"
    "${BOOTLOADER_DIR}/*.ld"
)

# 创建基于文件依赖的自定义命令来构建 bootloader
add_custom_command(
    OUTPUT "${BOOTLOADER_BIN_FILE}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${BOOTLOADER_BUILD_DIR}"
    COMMAND make -C "${BOOTLOADER_DIR}" binaries=1
    DEPENDS ${BOOTLOADER_SOURCES}
    WORKING_DIRECTORY "${BOOTLOADER_DIR}"
    COMMENT "构建 bootloader (binaries=1) - 支持增量编译"
    USES_TERMINAL
    VERBATIM
)

# 创建一个目标来依赖输出文件
add_custom_target(bootloader_binary DEPENDS "${BOOTLOADER_BIN_FILE}")

# ====================================================================

if(BUILD_FIRMWARE)
    add_subdirectory(firmware)
    
    # 在子目录添加完成后，确保目标之间的依赖关系
    if(TARGET firmware)
        add_dependencies(firmware bootloader_binary)
        message(STATUS "已设置 firmware 依赖于 bootloader_binary")
    endif()
    
    if(TARGET binaries)
        add_dependencies(binaries bootloader_binary)
        message(STATUS "已设置 binaries 依赖于 bootloader_binary")
    endif()
endif()

if(BUILD_BOOTLOADER)
    add_subdirectory(bootloader)
endif()

if(BUILD_EXAMPLE)
    add_subdirectory(example)
endif()



