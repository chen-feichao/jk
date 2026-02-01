cmake_minimum_required(VERSION 3.16)

# 启用编译数据库生成
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 如果是作为子项目构建，不需要重新设置工具链
if(NOT CMAKE_TOOLCHAIN_FILE AND CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    # 仅在独立构建时设置工具链
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_SOURCE_DIR}/cmake/arm-none-eabi-toolchain.cmake" CACHE FILEPATH "交叉编译工具链" FORCE)
    message(STATUS "使用的CMAKE_TOOLCHAIN_FILE: ${CMAKE_TOOLCHAIN_FILE}")
endif()

project(UAT.ExpressCabinet VERSION 2.4.1 LANGUAGES C CXX ASM)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置C标准
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 项目版本信息
set(HW_VERSION_MAJOR 5)
set(FW_VERSION_MAJOR 9)
set(FW_VERSION_MINOR 1)

# 获取Git提交哈希
execute_process(
    COMMAND git rev-parse --short=8 HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
)

# 如果Git哈希获取失败，使用默认值
if(NOT GIT_HASH)
    set(GIT_HASH "00000000")
endif()

# 设置构建类型
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# 包含cmake模块目录
list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)



# 包含cmake模块
include(${CMAKE_SOURCE_DIR}/cmake/chibios.cmake)

# 项目设置
set(PROJECT_NAME UAT.ExpressCabinet)
set(BOOTLOADER_SIZE 32768)

# 设置ChibiOS目录
set(ZUBAX_CHIBIOS_DIR ${CMAKE_SOURCE_DIR}/zubax_chibios)
set(CHIBIOS_DIR ${ZUBAX_CHIBIOS_DIR}/chibios)

# 设置libuavcan目录
set(LIBUAVCAN_DIR ${CMAKE_SOURCE_DIR}/UA_UAVCAN/libuavcan/libuavcan)
set(LIBUAVCAN_STM32_DIR ${CMAKE_SOURCE_DIR}/UA_UAVCAN/libuavcan/libuavcan_drivers/stm32/driver)
set(UAVCAN_DIR ${CMAKE_SOURCE_DIR}/UA_UAVCAN)

# 设置DSDL编译器 - 参考libuavcan/include.mk
set(LIBUAVCAN_DSDLC ${LIBUAVCAN_DIR}/dsdl_compiler/libuavcan_dsdlc)
set(UAVCAN_DSDL_DIR ${CMAKE_SOURCE_DIR}/UA_UAVCAN/libuavcan/dsdl/uavcan)

# 查找源文件
file(GLOB_RECURSE CSRC "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
file(GLOB_RECURSE CPPSRC "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# 添加zubax_chibios源文件 - 参考rules_stm32f105_107.mk和_rules_armcm.mk
list(APPEND CPPSRC 
    ${ZUBAX_CHIBIOS_DIR}/zubax_chibios/platform/stm32/sys_stm32.cpp
    ${ZUBAX_CHIBIOS_DIR}/zubax_chibios/platform/stm32/watchdog_stm32.cpp
    ${ZUBAX_CHIBIOS_DIR}/zubax_chibios/sys/libstdcpp.cpp
    ${ZUBAX_CHIBIOS_DIR}/zubax_chibios/sys/sys_console.cpp
    ${ZUBAX_CHIBIOS_DIR}/zubax_chibios/sys/sys.cpp
    ${ZUBAX_CHIBIOS_DIR}/zubax_chibios/config/config.cpp
    ${ZUBAX_CHIBIOS_DIR}/zubax_chibios/config/config_cli.cpp
)

# 添加ChibiOS启动文件 - 参考startup_stm32f4xx.mk
list(APPEND CSRC
    ${CHIBIOS_DIR}/os/common/ports/ARMCMx/compilers/GCC/crt1.c
    ${CHIBIOS_DIR}/os/common/ports/ARMCMx/compilers/GCC/vectors.c
)

# 预处理 crt0_v7m.s 文件
set(CRT0_SOURCE "${CHIBIOS_DIR}/os/common/ports/ARMCMx/compilers/GCC/crt0_v7m.s")
set(CRT0_PREPROCESSED "${CMAKE_CURRENT_BINARY_DIR}/crt0_v7m_processed.s")

# 添加自定义命令来预处理 crt0_v7m.s
add_custom_command(
    OUTPUT ${CRT0_PREPROCESSED}
    COMMAND ${CMAKE_C_COMPILER}
        -E -P -xc -D__ASSEMBLY__ 
        -DCRT0_FPCCR_INIT=0
        -DCRT0_CPACR_INIT=0x00F00000
        -DCRT0_CONTROL_INIT=2
        -DSCB_FPCCR=0xE000EF34
        -DSCB_CPACR=0xE000ED88
        -DSCB_FPDSCR=0xE000EF3C
        -DCONTROL_MODE_PRIVILEGED=0
        -DCONTROL_MODE_UNPRIVILEGED=1
        -DCONTROL_USE_MSP=0
        -DCONTROL_USE_PSP=2
        -DCONTROL_FPCA=4
        # -DFPCCR_ASPEN=0x80000000
        # -DFPCCR_LSPEN=0x40000000
        -DTRUE=1
        -DFALSE=0
        -DCRT0_INIT_FPU=TRUE
        -DCORTEX_USE_FPU=TRUE
        # 添加关键包含路径
        -I${CHIBIOS_DIR}/os/common/ports/ARMCMx/devices/STM32F4xx
        -I${CHIBIOS_DIR}/os/rt/include
        ${CRT0_SOURCE} -o ${CRT0_PREPROCESSED}
    DEPENDS ${CRT0_SOURCE}
)

# 添加ChibiOS汇编文件
list(APPEND ASMSRC
    ${CRT0_PREPROCESSED}
)

# 添加ChibiOS RTOS文件 - 参考port_v7m.mk
list(APPEND CSRC
    ${CHIBIOS_DIR}/os/rt/ports/ARMCMx/chcore.c
    ${CHIBIOS_DIR}/os/rt/ports/ARMCMx/chcore_v7m.c
)

# 预处理 chcoreasm_v7m.s 文件
set(CHCOREASM_SOURCE "${CHIBIOS_DIR}/os/rt/ports/ARMCMx/compilers/GCC/chcoreasm_v7m.s")
set(CHCOREASM_PREPROCESSED "${CMAKE_CURRENT_BINARY_DIR}/chcoreasm_v7m_processed.s")

# 修复chcoreasm_v7m.s预处理
add_custom_command(
    OUTPUT ${CHCOREASM_PREPROCESSED}
    COMMAND ${CMAKE_C_COMPILER}
        -E -P -xc -D__ASSEMBLER__
        -DCORTEX_USE_FPU=TRUE
        -DCORTEX_SIMPLIFIED_PRIORITY=FALSE
        -DCORTEX_MODEL=4  # 添加缺失的宏定义
        -DCH_DBG_SYSTEM_STATE_CHECK=FALSE
        -DCH_DBG_STATISTICS=FALSE
        -DTRUE=1
        -DFALSE=0
        -I${CHIBIOS_DIR}/os/rt/include
        -I${CHIBIOS_DIR}/os/hal/include
        -I${CHIBIOS_DIR}/os/hal/ports/common/ARMCMx
        -I${CHIBIOS_DIR}/os/rt/ports/ARMCMx
        -I${CHIBIOS_DIR}/os/rt/ports/ARMCMx/compilers/GCC
        -I${CMAKE_SOURCE_DIR}/firmware/src/sys
        -I${ZUBAX_CHIBIOS_DIR}
        -I${CHIBIOS_DIR}/os/common/ports/ARMCMx/devices/STM32F4xx
        # 添加更多必要的包含路径
        -I${CHIBIOS_DIR}/os/common/startup/ARMCMx/compilers/GCC
        -I${CHIBIOS_DIR}/os/common/oslib/include
        ${CHCOREASM_SOURCE} -o ${CHCOREASM_PREPROCESSED}
    DEPENDS ${CHCOREASM_SOURCE}
)

list(APPEND ASMSRC
    ${CHCOREASM_PREPROCESSED}
)

# 添加ChibiOS平台文件 - 参考platform_f407.mk
# 注意：这些文件会通过ChibiOS的构建系统自动包含
# 我们只需要添加平台特定的文件

# 添加基础平台文件
list(APPEND CSRC
    ${CHIBIOS_DIR}/os/hal/ports/common/ARMCMx/nvic.c
    ${CHIBIOS_DIR}/os/hal/ports/STM32/STM32F4xx/hal_lld.c
    ${CHIBIOS_DIR}/os/hal/ports/STM32/STM32F4xx/ext_lld_isr.c
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/DMAv2/stm32_dma.c
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/TIMv1/st_lld.c
)


# 添加ChibiOS HAL源文件 - 参考hal.mk
list(APPEND CSRC
    ${CHIBIOS_DIR}/os/hal/src/hal.c
    ${CHIBIOS_DIR}/os/hal/src/hal_buffers.c
    ${CHIBIOS_DIR}/os/hal/src/hal_queues.c
    ${CHIBIOS_DIR}/os/hal/src/hal_mmcsd.c
    ${CHIBIOS_DIR}/os/hal/src/adc.c
    ${CHIBIOS_DIR}/os/hal/src/can.c
    ${CHIBIOS_DIR}/os/hal/src/dac.c
    ${CHIBIOS_DIR}/os/hal/src/ext.c
    ${CHIBIOS_DIR}/os/hal/src/gpt.c
    ${CHIBIOS_DIR}/os/hal/src/i2c.c
    ${CHIBIOS_DIR}/os/hal/src/i2s.c
    ${CHIBIOS_DIR}/os/hal/src/icu.c
    ${CHIBIOS_DIR}/os/hal/src/mac.c
    ${CHIBIOS_DIR}/os/hal/src/mmc_spi.c
    ${CHIBIOS_DIR}/os/hal/src/pal.c
    ${CHIBIOS_DIR}/os/hal/src/pwm.c
    ${CHIBIOS_DIR}/os/hal/src/rtc.c
    ${CHIBIOS_DIR}/os/hal/src/sdc.c
    ${CHIBIOS_DIR}/os/hal/src/serial.c
    ${CHIBIOS_DIR}/os/hal/src/serial_usb.c
    ${CHIBIOS_DIR}/os/hal/src/spi.c
    ${CHIBIOS_DIR}/os/hal/src/st.c
    ${CHIBIOS_DIR}/os/hal/src/uart.c
    ${CHIBIOS_DIR}/os/hal/src/usb.c
    ${CHIBIOS_DIR}/os/hal/src/wdg.c
)

# 添加ChibiOS various源文件 - 参考_rules_armcm.mk
list(APPEND CSRC
    ${CHIBIOS_DIR}/os/various/syscalls.c
    ${CHIBIOS_DIR}/os/hal/lib/streams/chprintf.c
    ${CHIBIOS_DIR}/os/hal/lib/streams/memstreams.c
    ${CHIBIOS_DIR}/os/various/shell.c
)

# 添加ChibiOS RTOS源文件 - 参考rt.mk
list(APPEND CSRC
    ${CHIBIOS_DIR}/os/rt/src/chsys.c
    ${CHIBIOS_DIR}/os/rt/src/chdebug.c
    ${CHIBIOS_DIR}/os/rt/src/chvt.c
    ${CHIBIOS_DIR}/os/rt/src/chschd.c
    ${CHIBIOS_DIR}/os/rt/src/chthreads.c
    ${CHIBIOS_DIR}/os/rt/src/chtm.c
    ${CHIBIOS_DIR}/os/rt/src/chstats.c
    ${CHIBIOS_DIR}/os/rt/src/chdynamic.c
    ${CHIBIOS_DIR}/os/rt/src/chregistry.c
    ${CHIBIOS_DIR}/os/rt/src/chsem.c
    ${CHIBIOS_DIR}/os/rt/src/chmtx.c
    ${CHIBIOS_DIR}/os/rt/src/chcond.c
    ${CHIBIOS_DIR}/os/rt/src/chevents.c
    ${CHIBIOS_DIR}/os/rt/src/chmsg.c
    ${CHIBIOS_DIR}/os/rt/src/chmboxes.c
    ${CHIBIOS_DIR}/os/rt/src/chqueues.c
    ${CHIBIOS_DIR}/os/rt/src/chmemcore.c
    ${CHIBIOS_DIR}/os/rt/src/chheap.c
    ${CHIBIOS_DIR}/os/rt/src/chmempools.c
)

# 添加ChibiOS OSAL源文件 - 参考osal.mk
list(APPEND CSRC
    ${CHIBIOS_DIR}/os/hal/osal/rt/osal.c
)

# 添加ChibiOS C++包装器源文件 - 参考chcpp.mk
list(APPEND CPPSRC
    ${CHIBIOS_DIR}/os/various/cpp_wrappers/ch.cpp
    ${CHIBIOS_DIR}/os/various/cpp_wrappers/syscalls_cpp.cpp
)

# 添加libuavcan源文件 - 参考libuavcan/include.mk
file(GLOB_RECURSE LIBUAVCAN_SRC "${LIBUAVCAN_DIR}/src/*.cpp")
list(APPEND CPPSRC ${LIBUAVCAN_SRC})

# 添加libuavcan STM32驱动源文件 - 参考libuavcan_drivers/stm32/driver/include.mk
file(GLOB_RECURSE LIBUAVCAN_STM32_SRC "${LIBUAVCAN_STM32_DIR}/src/*.cpp")
list(APPEND CPPSRC ${LIBUAVCAN_STM32_SRC})

# 创建可执行文件
add_executable(${PROJECT_NAME} 
    ${CSRC} 
    ${CPPSRC} 
    ${ASMSRC}
)

# 如果存在 bootloader_binary 目标，添加依赖（由顶层 CMakeLists.txt 定义）
if(TARGET bootloader_binary)
    add_dependencies(${PROJECT_NAME} bootloader_binary)
    message(STATUS "[firmware] 已添加对 bootloader_binary 的依赖")
endif()


option(USE_SMART_BUILD "根据halconf.h自动包含驱动模块" ON)
if(USE_SMART_BUILD)
    # 清理旧缓存变量
    get_cmake_property(cache_vars CACHE_VARIABLES)
    foreach(var ${cache_vars})
        if(var MATCHES "^HAL_USE_")
            unset(${var} CACHE)
        endif()
    endforeach()

    # 解析 halconf.h
    file(STRINGS ${CMAKE_SOURCE_DIR}/firmware/src/sys/halconf.h HALCONF_CONTENT)

    # message(STATUS "HALCONF_CONTENT = ${HALCONF_CONTENT}")
    foreach(line ${HALCONF_CONTENT})
        # message(STATUS "line = ${line}")
        # 改进正则表达式：允许值前后有空格
        # if(line MATCHES "^[ \t]*#define[ \t]+(HAL_USE_[A-Z_]+)[ \t]+([^ \t/]+)")
        if(line MATCHES "^[ \t]*#define[ \t]+(HAL_USE_[A-Z_]+)[ \t]+([A-Z0-9_]+)")
        # if(line MATCHES "^[ \t]*#define[ \t]+(HAL_USE_[A-Z_]+)[ \t]+([^ \t/]+)")
            set(var_name ${CMAKE_MATCH_1})
            set(var_value ${CMAKE_MATCH_2})
            
            # 处理布尔值
            if(var_value STREQUAL "TRUE" OR var_value STREQUAL "true" OR var_value STREQUAL "1")
                set(${var_name} TRUE CACHE INTERNAL "HAL configuration")
            elseif(var_value STREQUAL "FALSE" OR var_value STREQUAL "false" OR var_value STREQUAL "0")
                set(${var_name} FALSE CACHE INTERNAL "HAL configuration")
            else()
                set(${var_name} ${var_value} CACHE INTERNAL "HAL configuration")
            endif()
            
            # message(STATUS "HAL config: ${var_name} = ${${var_name}}")
        # 特殊处理带空格的宏定义
        elseif(line MATCHES "^[ \t]*#define[ \t]+(HAL_USE_[A-Z_]+)[ \t]+([A-Z0-9_]+)[ \t]*$")
            set(var_name ${CMAKE_MATCH_1})
            set(var_value ${CMAKE_MATCH_2})
            
            if(var_value STREQUAL "TRUE")
                set(${var_name} TRUE CACHE INTERNAL "HAL configuration")
                # message(STATUS "HAL config (spaces): ${var_name} = TRUE")
            endif()
        # 特殊处理 I2C
        elseif(line MATCHES "HAL_USE_I2C")
            if(line MATCHES "TRUE")
                set(HAL_USE_I2C TRUE CACHE INTERNAL "HAL configuration")
                # message(STATUS "Special handling: HAL_USE_I2C = TRUE")
            endif()
        endif()
    endforeach()
    
    # message(STATUS "HAL_USE_I2C = ${HAL_USE_I2C}")

    # 动态添加驱动源文件
    if($CACHE{HAL_USE_ADC})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/ADCv2/adc_lld.c
        )
        # message(STATUS "[HAL] ADC driver enabled")
    endif()
    if($CACHE{HAL_USE_CAN})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/CANv1/can_lld.c
        )
        # message(STATUS "[HAL] CAN driver enabled")
    endif()
    if($CACHE{HAL_USE_DAC})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/DACv1/dac_lld.c
        )
        # message(STATUS "[HAL] DAC driver enabled")
    endif()
    if($CACHE{HAL_USE_EXT})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/EXTIv1/ext_lld.c
            ${CHIBIOS_DIR}/os/hal/ports/STM32/STM32F4xx/ext_lld_isr.c
        )
        # message(STATUS "[HAL] EXT driver enabled")
    endif()
    if($CACHE{HAL_USE_PAL})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/GPIOv2/pal_lld.c
        )
        # message(STATUS "[HAL] PAL driver enabled")
    endif()

    # I2C 驱动
    if($CACHE{HAL_USE_I2C})
        # message(STATUS "[HAL] I2C driver enabled")
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/I2Cv1/i2c_lld.c
        )
        target_include_directories(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/I2Cv1
        )
        # target_compile_definitions(${PROJECT_NAME} PRIVATE
        #     # 使用数值代替函数样式宏
        #     STM32_I2C_USE_I2C1=1
        #     STM32_I2C_I2C1_RX_DMA_STREAM=0x00000010  # STM32_DMA_STREAM_ID(1, 0)
        #     STM32_I2C_I2C1_TX_DMA_STREAM=0x00000070  # STM32_DMA_STREAM_ID(1, 6)
        #     STM32_I2C_I2C1_IRQ_PRIORITY=10
        # )
    endif()

    if($CACHE{HAL_USE_GPT})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/TIMv1/gpt_lld.c
        )
        # message(STATUS "[HAL] GPT driver enabled")
    endif()
    if($CACHE{HAL_USE_ICU})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/TIMv1/icu_lld.c
        )
        # message(STATUS "[HAL] ICU driver enabled")
    endif()
    if($CACHE{HAL_USE_PWM})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/TIMv1/pwm_lld.c
        )
        # message(STATUS "[HAL] PWM driver enabled")
    endif()
    if($CACHE{HAL_USE_SERIAL})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/USARTv1/serial_lld.c
        )
        # message(STATUS "[HAL] SERIAL driver enabled")
    endif()
    # 添加其他必要的驱动（如SPI, USB, RTC等）...
    if($CACHE{HAL_USE_SPI})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/SPIv1/spi_lld.c
        )
        # message(STATUS "[HAL] SPI driver enabled")
    endif()
    if($CACHE{HAL_USE_UART})
        target_sources(${PROJECT_NAME} PRIVATE
            ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/USARTv1/uart_lld.c
        )
        # message(STATUS "[HAL] UART driver enabled")
    endif()
    # 注意：在ChibiOS中，SERIAL和UART是分开的，但通常我们使用SERIAL。
    # 根据错误，我们还需要WDG（看门狗）等，但错误中没有出现，暂时不添加。
else()
    # 非智能构建时包含所有驱动
    list(APPEND CSRC
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/ADCv2/adc_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/CANv1/can_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/DACv1/dac_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/EXTIv1/ext_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/GPIOv2/pal_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/I2Cv1/i2c_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/MACv1/mac_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/OTGv1/usb_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/RTCv2/rtc_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/SDIOv1/sdc_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/SPIv1/spi_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/TIMv1/gpt_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/TIMv1/icu_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/TIMv1/pwm_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/USARTv1/serial_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/USARTv1/uart_lld.c
        ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/xWDGv1/wdg_lld.c
    )
endif()

# UAVCAN DSDL
set(DSDLC_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(DSDLC_INPUTS
    "${CMAKE_SOURCE_DIR}/UA_UAVCAN/dsdl/src/ua"  # UA自定义消息
    "${UAVCAN_DSDL_DIR}"                         # 标准UAVCAN消息
)
set(DSDLC_OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/include/dsdlc_generated")

# 收集所有输入文件（支持增量编译）
set(DSDLC_INPUT_FILES)
foreach(DSDLC_INPUT ${DSDLC_INPUTS})
    file(GLOB_RECURSE DSDLC_NEW_INPUT_FILES "${DSDLC_INPUT}/*.uavcan")
    list(APPEND DSDLC_INPUT_FILES ${DSDLC_NEW_INPUT_FILES})
endforeach(DSDLC_INPUT)

# 完全按照PX4的DSDL生成方式
add_custom_command(OUTPUT ua_dsdlc_run.stamp
    COMMAND ${CMAKE_COMMAND} -E make_directory ${DSDLC_OUTPUT}
    COMMAND ${LIBUAVCAN_DSDLC} ${DSDLC_INPUTS} -O${DSDLC_OUTPUT}
    COMMAND ${CMAKE_COMMAND} -E touch ua_dsdlc_run.stamp
    DEPENDS ${DSDLC_INPUT_FILES}
    COMMENT "UA UAVCAN dsdl compiler"
    VERBATIM
)
add_custom_target(generate_dsdl DEPENDS ua_dsdlc_run.stamp)
add_dependencies(${PROJECT_NAME} generate_dsdl) 

message(STATUS "------------>DSDLC_OUTPUT: ${DSDLC_OUTPUT}")

# 包含目录 - 修复DSDL路径配置
target_include_directories(${PROJECT_NAME} PRIVATE
    # 应用源文件目录
    src
    src/sys
    
    # UAVCAN库
    ${LIBUAVCAN_DIR}/include
    ${LIBUAVCAN_STM32_DIR}/include
    ${DSDLC_OUTPUT}                    # 统一的DSDL生成目录（移除其他DSDL路径）
    
    # Zubax ChibiOS
    ${ZUBAX_CHIBIOS_DIR}
    
    # ChibiOS核心包含目录 - 其他路径保持不变
    ${CHIBIOS_DIR}/os/rt/ports/ARMCMx
    ${CHIBIOS_DIR}/os/rt/ports/ARMCMx/compilers/GCC
    ${CHIBIOS_DIR}/os/rt/include
    ${CHIBIOS_DIR}/os/hal/include
    ${CHIBIOS_DIR}/os/hal/ports/common/ARMCMx
    ${CHIBIOS_DIR}/os/hal/ports/STM32/STM32F4xx
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/CANv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/DACv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/DMAv2
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/EXTIv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/GPIOv2
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/I2Cv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/MACv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/OTGv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/RTCv2
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/SDIOv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/SPIv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/TIMv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/USARTv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/xWDGv1
    ${CHIBIOS_DIR}/os/hal/ports/STM32/LLD/ADCv2
    ${CHIBIOS_DIR}/os/various/cpp_wrappers
    ${CHIBIOS_DIR}/os/common/ports/ARMCMx/compilers/GCC
    ${CHIBIOS_DIR}/os/common/ports/ARMCMx/devices/STM32F4xx
    ${CHIBIOS_DIR}/os/ext/CMSIS/include
    ${CHIBIOS_DIR}/os/ext/CMSIS/ST/STM32F4xx
    ${CHIBIOS_DIR}/os/hal/osal/rt
    ${CHIBIOS_DIR}/os/various
    ${CHIBIOS_DIR}/os/hal/lib/streams
)

# 编译定义 - 参考原始Makefile的UDEFS
target_compile_definitions(${PROJECT_NAME} PRIVATE
    __TARGET_FPU_VFP=1  # STM32F407支持FPU
    __FPU_PRESENT=1
    __FPU_USED=1
    FW_VERSION_MAJOR=${FW_VERSION_MAJOR}
    FW_VERSION_MINOR=${FW_VERSION_MINOR}
    HW_VERSION_MAJOR=${HW_VERSION_MAJOR}
    PRODUCT_ID_STRING="${PROJECT_NAME}"
    PRODUCT_NAME_STRING="${PROJECT_NAME}"
    GIT_HASH=0x${GIT_HASH}
    UAVCAN_STM32_TIMER_NUMBER=7
    UAVCAN_STM32_NUM_IFACES=2
    UAVCAN_STM32_CHIBIOS=1
    UAVCAN_CPP_VERSION=UAVCAN_CPP11
    UAVCAN_STM32_IRQ_PRIORITY_MASK=4
    CORTEX_VTOR_INIT=${BOOTLOADER_SIZE}
    CRT1_AREAS_NUMBER=0
    SERIAL_CLI_PORT_NUMBER=1
    BUILD_CONFIG=1
    BUILD_CHIBIOS_SHELL=1
    STDOUT_SD=SD1
    STDIN_SD=STDOUT_SD
    # UAVCAN配置
    UAVCAN_EXCEPTIONS=0
    UAVCAN_GENERAL_PURPOSE_PLATFORM=0
    $<$<CONFIG:Release>:RELEASE_BUILD=1>
    $<$<CONFIG:Debug>:DEBUG_BUILD=1>

    CORTEX_ENABLE_WFI_IDLE=1
    asm=__asm
    # 添加调试日志选项
    # ENABLE_DEBUG_LOG=1
    # 快递柜配置
    TEST_MODE=0
    CH_TIME_SCALE_FACTOR=0.21980
    CH_TIME_SCALE=4.555
)

# 为汇编文件单独设置定义
target_compile_definitions(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:ASM>:CRT0_CONTROL_INIT=2>
    $<$<COMPILE_LANGUAGE:ASM>:CRT0_INIT_FPU=TRUE>
    $<$<COMPILE_LANGUAGE:ASM>:CORTEX_USE_FPU=TRUE>
    $<$<COMPILE_LANGUAGE:ASM>:TRUE=1>
    $<$<COMPILE_LANGUAGE:ASM>:FALSE=0>
)

# 为汇编文件单独设置编译选项
target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:ASM>:
        -mcpu=cortex-m4
        -mthumb
        -mfpu=fpv4-sp-d16
        -mfloat-abi=hard
        -DTHUMB_PRESENT
        -DTHUMB_NO_INTERWORKING
        -mno-thumb-interwork
    >
)

# 设置ChibiOS编译选项
setup_chibios_compiler_options(${PROJECT_NAME})

# 修正链接器脚本设置
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/firmware/ld.ld)
if(NOT EXISTS ${LINKER_SCRIPT})
    message(FATAL_ERROR "链接器脚本未找到: ${LINKER_SCRIPT}")
endif()


# 设置ChibiOS链接选项
setup_chibios_linker_options(${PROJECT_NAME})

# 添加更多链接选项 - 参考rules.mk
# 获取链接器脚本的绝对路径
get_filename_component(ABS_LINKER_SCRIPT "${LINKER_SCRIPT}" ABSOLUTE)

# 使用 target_link_options 代替 LINK_FLAGS
target_link_options(${PROJECT_NAME} PRIVATE
    # 链接器脚本
    "-T${ABS_LINKER_SCRIPT}"
    
    # 符号定义（每个选项单独一行）
    "-Wl,--defsym=__bootloader_size__=${BOOTLOADER_SIZE}"
    "-Wl,--defsym=__process_stack_size__=0x0800"
    "-Wl,--defsym=__main_stack_size__=0x0800"
    
    # 其他必要的链接选项
    "-Wl,--gc-sections"
    "-Wl,--as-needed"
    # 注释掉 strip 选项以保留调试信息用于调试
    # $<$<CONFIG:Release>:-Wl,--strip-all>  # 只在 Release 模式下 strip
    "-Wl,--allow-multiple-definition"
    
    # 未解决符号引用
    "-Wl,-u_port_lock"
    "-Wl,-u_port_unlock"
    "-Wl,-u_exit"
    "-Wl,-u_kill"
    "-Wl,-u_getpid"
    "-Wl,-uchThdExit"
    "-Wl,-u__errno"
    
    "-Wl,--gc-sections"

    # 标准库规范
    # "--specs=nano.specs"
    "--specs=nosys.specs"

    "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map"

    # "-Wl,--print-memory-usage"
)

# 添加必要的链接库
target_link_libraries(${PROJECT_NAME} PRIVATE
    c
    nosys
    gcc
    m
)

# 设置目标属性
set_target_properties(${PROJECT_NAME} PROPERTIES
    SUFFIX ".elf"
    OUTPUT_NAME "${PROJECT_NAME}"
)

# 编译选项 - 完整的ARM Cortex-M4配置
target_compile_options(${PROJECT_NAME} PRIVATE
    # 构建类型相关选项
    $<$<CONFIG:Release>:-O2 -fomit-frame-pointer>
    $<$<CONFIG:Debug>:-O1 -g3>
    
    # ARM Cortex-M4架构选项
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    
    # 垃圾回收选项（关键！）
    -ffunction-sections
    -fdata-sections
    -fno-common
    
    # 警告和错误处理
    -Wundef
    -Wno-error=undef
    -Wno-error=implicit-fallthrough
    -Wno-error=bool-operation
    -Wno-unused-variable  
    -Wno-implicit-fallthrough  # 屏蔽 fallthrough 警告
    -Wno-bool-operation        # 屏蔽布尔运算警告

    # C 语言警告选项
    $<$<COMPILE_LANGUAGE:C>:-Wall -Wextra -Wstrict-prototypes>
    
    # C++ 语言警告选项
    $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Werror>
    
    # 代码优化和对齐
    -falign-functions=16
    -U__STRICT_ANSI__
    
    # C++特性禁用（嵌入式系统）
    -fno-exceptions
    -fno-unwind-tables
    -fno-stack-protector
    -fno-builtin-printf
    -fno-builtin-fprintf
    -fno-builtin-vprintf
    -fno-builtin-vfprintf
    -fno-builtin-puts
    -fno-single-precision-constant
    
    # 链接相关
    -nodefaultlibs
    -lc
    -lgcc
    -lm
    -u_port_lock
    -u_port_unlock
    -u_exit
    -u_kill
    -u_getpid
    -uchThdExit
    -u__errno
)

# 语言特定的编译选项 - 恢复这部分
target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-std=c99>
    $<$<COMPILE_LANGUAGE:CXX>:-std=c++14 -fno-rtti -fno-exceptions -fno-threadsafe-statics>
)

# ARM和Thumb相关的编译定义
target_compile_definitions(${PROJECT_NAME} PRIVATE
    # 已有的定义...（保持不变）
    
    # 添加ARM和FPU相关定义
    CORTEX_USE_FPU=TRUE
    THUMB=1
    THUMB_PRESENT=1
    THUMB_NO_INTERWORKING=1
    __TARGET_ARCH_THUMB=4
    __ASSEMBLY__=1
    
    # FPU相关定义
    __TARGET_FPU_VFP=1
    __FPU_PRESENT=1
    __FPU_USED=1
)

# 创建二进制文件目标
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    COMMENT "生成二进制文件和显示大小信息"
)

# 创建复合镜像文件 - 参考原始Makefile的binaries目标
set(HW_VERSION_MAJOR_MINOR "v${HW_VERSION_MAJOR}")
set(FW_VERSION_MAJOR_MINOR_VCS_HASH "${FW_VERSION_MAJOR}.${FW_VERSION_MINOR}-${GIT_HASH}")
set(COMPOUND_IMAGE_FILE "${PROJECT_NAME}-${HW_VERSION_MAJOR_MINOR}.${FW_VERSION_MAJOR_MINOR_VCS_HASH}.compound.bin")

# bootloader 路径设置 - 使用顶层 CMakeLists.txt 中定义的路径
set(BOOTLOADER_DIR ${CMAKE_SOURCE_DIR}/bootloader)
set(BOOTLOADER_BIN_FILE ${BOOTLOADER_DIR}/build/UAT.ExpressCabinet.bin)

# 创建binaries目标 - 参考Makefile的binaries目标
# 注意：bootloader 的构建现在由顶层 CMakeLists.txt 负责
add_custom_target(binaries ALL
    DEPENDS ${PROJECT_NAME}
    # 清理旧文件（直接在当前目录，避免重复的子目录）
    COMMAND ${CMAKE_COMMAND} -E remove -f ${CMAKE_CURRENT_BINARY_DIR}/*.application.bin
    COMMAND ${CMAKE_COMMAND} -E remove -f ${CMAKE_CURRENT_BINARY_DIR}/*.compound.bin
    # 生成带填充的bootloader镜像
    COMMAND dd if=/dev/zero bs=${BOOTLOADER_SIZE} count=1 2>/dev/null | tr "\\000" "\\377" > ${CMAKE_CURRENT_BINARY_DIR}/padded_bootloader.tmp.bin
    COMMAND dd if=${BOOTLOADER_BIN_FILE} of=${CMAKE_CURRENT_BINARY_DIR}/padded_bootloader.tmp.bin conv=notrunc 2>/dev/null
    # 合并bootloader和firmware
    COMMAND cat ${CMAKE_CURRENT_BINARY_DIR}/padded_bootloader.tmp.bin ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.bin > ${CMAKE_CURRENT_BINARY_DIR}/${COMPOUND_IMAGE_FILE}
    # 生成bootloader描述符 - 使用make_boot_descriptor.py工具
    COMMAND ${CMAKE_SOURCE_DIR}/zubax_chibios/tools/make_boot_descriptor.py ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.bin ${PROJECT_NAME} ${HW_VERSION_MAJOR_MINOR} --also-patch-descriptor-in=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf --also-patch-descriptor-in=${CMAKE_CURRENT_BINARY_DIR}/${COMPOUND_IMAGE_FILE}
    # 注入bootloader到ELF文件 (保留调试符号)
    COMMAND ${CMAKE_OBJCOPY} --add-section bootloader=${BOOTLOADER_BIN_FILE} --set-section-flags bootloader=load,alloc --change-section-address bootloader=0x08000000 ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf ${CMAKE_CURRENT_BINARY_DIR}/compound.elf 2>/dev/null
    # 复制最终文件
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/${COMPOUND_IMAGE_FILE} ${CMAKE_CURRENT_BINARY_DIR}/compound.bin
    # 清理临时文件
    COMMAND ${CMAKE_COMMAND} -E remove -f ${CMAKE_CURRENT_BINARY_DIR}/*.hex
    COMMAND ${CMAKE_COMMAND} -E remove -f ${CMAKE_CURRENT_BINARY_DIR}/*.tmp.bin
    COMMAND ${CMAKE_SOURCE_DIR}/elf_show.sh ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf
    COMMENT "生成复合镜像文件"
)

# 如果存在 bootloader_binary 目标，让 binaries 依赖于它
if(TARGET bootloader_binary)
    add_dependencies(binaries bootloader_binary)
    message(STATUS "[firmware] binaries 目标已添加对 bootloader_binary 的依赖")
endif()

# 将 binaries 目标设置为 ALL，这样它会被包含在默认构建中
