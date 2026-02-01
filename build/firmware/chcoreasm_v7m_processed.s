                .set CONTEXT_OFFSET, 12
                .set SCB_ICSR, 0xE000ED04
                .set ICSR_PENDSVSET, 0x10000000
                .syntax unified
                .cpu cortex-m4
                .fpu fpv4-sp-d16
                .thumb
                .text
                .thumb_func
                .globl _port_switch
_port_switch:
                push {r4, r5, r6, r7, r8, r9, r10, r11, lr}
                vpush {s16-s31}
                str sp, [r1, #CONTEXT_OFFSET]
                ldr r3, [r0, #CONTEXT_OFFSET]
                mov sp, r3
                vpop {s16-s31}
                pop {r4, r5, r6, r7, r8, r9, r10, r11, pc}
                .thumb_func
                .globl _port_thread_start
_port_thread_start:
                movs r3, #0
                msr BASEPRI, r3
                mov r0, r5
                blx r4
                movs r0, #0
                bl chThdExit
                .thumb_func
                .globl _port_switch_from_isr
_port_switch_from_isr:
                bl chSchDoReschedule
                .globl _port_exit_from_isr
_port_exit_from_isr:
                svc #0
.L1: b .L1
