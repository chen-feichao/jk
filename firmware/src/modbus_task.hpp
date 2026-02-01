// Copyright 2025
//
// Description: ModbusTask provides a per-instance worker thread bound to a
// single UART port. It offers write-priority scheduling with separate write
// and read queues and reuses modbus_motor APIs for frame build/IO.

#pragma once

#include "drv_hrt.hpp"
#include <cstdint>
#include <cstddef>

#include <ch.hpp>
#include <hal.h>
#include <zubax_chibios/os.hpp>

namespace modbus_task {

// 写命令
struct WriteCmd {
    uint8_t device_id;
    uint16_t reg;
    uint16_t reg_num;      // 寄存器数量
    uint8_t data_length;   // 字节数 = 寄存器数量 * 2
    uint16_t data[8];      // 直接存储数据，支持最多8个寄存器
};

class ModbusTask : public chibios_rt::BaseStaticThread<2048> {
public:
    // 显式构造：一个实例绑定一个串口（1..6）并设置波特率，构造内即完成串口初始化
    ModbusTask(uint8_t uart_port, uint32_t baudrate, uint16_t frq, systime_t read_timeout_ms = 50);

    // 启动一次
    void startOnce(tprio_t prio = NORMALPRIO - 1);

    // 串口操作（成员版）
    void initSerialPort(uint32_t baudrate = 115200);
    size_t serialWrite(const uint8_t* data, size_t len);
    size_t serialRead(uint8_t* buffer, size_t maxlen);

    // 入队（非阻塞；满则返回 false）
    bool enqueueWrite(const WriteCmd& cmd);

    // 同步读取接口（阻塞直到完成，带互斥锁保护）
    const uint8_t* syncRead(uint8_t device_id, uint16_t reg, uint16_t num);

    // 线程入口
    void main() override;

private:
    static constexpr size_t WRITE_Q_CAP = 16;

    // 协议常量（与 modbus_motor 保持一致） - 避免与宏冲突，使用不同名称
    static constexpr uint8_t CMD_WRITE = 0x10;
    static constexpr uint8_t CMD_READ  = 0x03;
    static constexpr uint16_t MBD_CMD_WRITE_SIZE = 9;
    static constexpr uint16_t MBD_CMD_READ_SIZE  = 6;
    static constexpr uint16_t MBD_ACK_WRITE_FRAME_SIZE = 8;
    static constexpr uint16_t MBD_ACK_READ_FRAME_SIZE  = 7;
    static constexpr uint16_t MBD_ACK_WRITE_BUFFER_SIZE = 32;
    static constexpr uint16_t MBD_ACK_READ_BUFFER_SIZE  = 127;
    static constexpr int MBD_TIME_OUT_COUNT = 3;

    static constexpr systime_t READ_TIMEOUT_MS = 50;  // 20ms

    // 简易环形队列帮助函数
    bool pushWrite(const WriteCmd& cmd);
    bool popWrite(WriteCmd& out);

    // 实例绑定的串口号（1..6）与驱动索引（0..5）和当前波特率
    uint8_t _uart_port = 1;
    uint8_t _port_index = 0;
    uint32_t _baudrate = 115200;
    uint16_t _frq = 100;
    systime_t _period_ms = 10;
    systime_t _read_timeout_ms = 50;

    // 队列
    WriteCmd write_q_[WRITE_Q_CAP];
    size_t w_head_ = 0;
    size_t w_tail_ = 0;
    volatile size_t w_size_ = 0;
    hrt_abstime w_last_time_ = 0;
    hrt_abstime r_last_time_ = 0;

    chibios_rt::Mutex q_mtx_;
    chibios_rt::CondVar q_cv_;

    volatile bool running_ = false;
    bool started_ = false;

    // IO 缓冲
    uint8_t write_buffer_[32];
    uint8_t read_buffer_[64];
    uint8_t ack_write_buffer_[MBD_ACK_WRITE_BUFFER_SIZE];
    uint8_t ack_read_buffer_[MBD_ACK_READ_BUFFER_SIZE];

    // 构帧+收发（成员版）
    const uint8_t* buildWLongCmd(uint8_t device_id, uint16_t reg, uint16_t reg_num,
                                 uint8_t data_length, uint16_t* data);
    const uint8_t* buildRLongCmd(uint8_t device_id, uint16_t reg, uint16_t num);

    // CRC/应答校验（成员版）
    uint16_t lookupTableCRC(const uint8_t* data, uint16_t length);
    uint8_t checkWriteResponse(uint8_t* buffer, uint16_t length, uint8_t device_id, uint16_t crc_of_right);
    uint8_t checkReadResponse(uint8_t* buffer, uint16_t length, uint8_t device_id);
};

} // namespace modbus_task