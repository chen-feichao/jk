# ChibiOS CMake支持函数

# 设置ChibiOS编译选项 - 参考原始Makefile的编译选项
function(setup_chibios_compiler_options TARGET)
    target_compile_options(${TARGET} PRIVATE
        -falign-functions=16
        -U__STRICT_ANSI__
        -fno-exceptions
        -fno-unwind-tables
        -fno-stack-protector
        -fno-builtin-printf
        -fno-builtin-fprintf
        -fno-builtin-vprintf
        -fno-builtin-vfprintf
        -fno-builtin-puts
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
    
    target_compile_options(${TARGET} PRIVATE
        $<$<COMPILE_LANGUAGE:C>:-std=c99>
        $<$<COMPILE_LANGUAGE:CXX>:-std=c++14 -fno-rtti -fno-exceptions -fno-threadsafe-statics>
    )
    
    target_compile_definitions(${TARGET} PRIVATE
        asm=__asm
        CORTEX_ENABLE_WFI_IDLE=1
    )
endfunction()

# 设置ChibiOS链接选项
function(setup_chibios_linker_options TARGET)
    target_link_options(${TARGET} PRIVATE
        -Wl,--gc-sections
        -Wl,--as-needed
        # 只在 Release 模式下 strip，Debug 模式保留调试信息
        $<$<CONFIG:Release>:-Wl,--strip-all>
    )
endfunction()

# 添加ChibiOS源文件 - 这里可以根据需要添加更多ChibiOS源文件
function(add_chibios_sources TARGET CHIBIOS_DIR)
    # 基本源文件已经在CMakeLists.txt中添加
    # 这里可以添加更多ChibiOS相关的源文件
endfunction() 