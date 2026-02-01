                .syntax unified
                .cpu cortex-m3
                .fpu fpv4-sp-d16
                .thumb
                .text
                .align 2
                .thumb_func
                .global Reset_Handler
Reset_Handler:
                cpsid i
                ldr r0, =__process_stack_end__
                msr PSP, r0
                movw r0, #0 & 0xFFFF
                movt r0, #0 >> 16
                movw r1, #0xE000EF34 & 0xFFFF
                movt r1, #0xE000EF34 >> 16
                str r0, [r1]
                dsb
                isb
                movw r0, #0x00F00000 & 0xFFFF
                movt r0, #0x00F00000 >> 16
                movw r1, #0xE000ED88 & 0xFFFF
                movt r1, #0xE000ED88 >> 16
                str r0, [r1]
                dsb
                isb
                mov r0, #0
                vmsr FPSCR, r0
                movw r1, #0xE000EF3C & 0xFFFF
                movt r1, #0xE000EF3C >> 16
                str r0, [r1]
                movs r0, #2 | 4
                msr CONTROL, r0
                isb
                bl __core_init
                bl __early_init
                ldr r0, =0x55555555
                ldr r1, =__main_stack_base__
                ldr r2, =__main_stack_end__
msloop:
                cmp r1, r2
                itt lo
                strlo r0, [r1], #4
                blo msloop
                ldr r1, =__process_stack_base__
                ldr r2, =__process_stack_end__
psloop:
                cmp r1, r2
                itt lo
                strlo r0, [r1], #4
                blo psloop
                ldr r1, =_textdata_start
                ldr r2, =_data_start
                ldr r3, =_data_end
dloop:
                cmp r2, r3
                ittt lo
                ldrlo r0, [r1], #4
                strlo r0, [r2], #4
                blo dloop
                movs r0, #0
                ldr r1, =_bss_start
                ldr r2, =_bss_end
bloop:
                cmp r1, r2
                itt lo
                strlo r0, [r1], #4
                blo bloop
                bl __init_ram_areas
                bl __late_init
                ldr r4, =__init_array_start
                ldr r5, =__init_array_end
initloop:
                cmp r4, r5
                bge endinitloop
                ldr r1, [r4], #4
                blx r1
                b initloop
endinitloop:
                bl main
                ldr r4, =__fini_array_start
                ldr r5, =__fini_array_end
finiloop:
                cmp r4, r5
                bge endfiniloop
                ldr r1, [r4], #4
                blx r1
                b finiloop
endfiniloop:
                b __default_exit
