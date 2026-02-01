// Copyright 2025
//
// Description: Implementation of ModbusTask worker and queues (per-instance, per-UART).

#include "modbus_task.hpp"
#include "drv_hrt.hpp"
#include "zubax_chibios/sys/sys.hpp"
#include <cstddef>

using namespace time_literals;

namespace modbus_task {

// 可用串口数组（由 ChibiOS 提供的全局 SerialDriver 实例）
// extern SerialDriver SD1, SD2, SD3, SD4, SD5, SD6;
static SerialDriver* serial_ports[] = { &SD1, &SD2, &SD3, &SD4, &SD5, &SD6 };

ModbusTask::ModbusTask(uint8_t uart_port, uint32_t baudrate, uint16_t frq, systime_t read_timeout_ms)
    : _uart_port(uart_port)
    , _baudrate(baudrate)
    , _frq(frq)
    , _read_timeout_ms(read_timeout_ms)
{ }

void ModbusTask::startOnce(tprio_t prio) {
    if (started_) return;
    initSerialPort(_baudrate);
    started_ = true;
    running_ = true;

    #ifdef CH_TIME_SCALE
    _read_timeout_ms = _read_timeout_ms * CH_TIME_SCALE;
    #endif

    _period_ms = 1_s / _frq;

    os::lowsyslog("[modbus_task] startOnce success, uart_port: %d, baudrate: %ld, period_ms: %ld, time_out_ms: %lu\n", _uart_port, _baudrate, _period_ms, (systime_t)(_read_timeout_ms/CH_TIME_SCALE));

    (void)this->start(prio);
}

bool ModbusTask::pushWrite(const WriteCmd& cmd) {
    if (w_size_ >= WRITE_Q_CAP) return false;
    write_q_[w_tail_] = cmd;
    w_tail_ = (w_tail_ + 1) % WRITE_Q_CAP;
    ++w_size_;
    return true;
}

bool ModbusTask::popWrite(WriteCmd& out) {
    if (w_size_ == 0) return false;
    out = write_q_[w_head_];
    w_head_ = (w_head_ + 1) % WRITE_Q_CAP;
    --w_size_;
    return true;
}

bool ModbusTask::enqueueWrite(const WriteCmd& cmd) {
    q_mtx_.lock();
    bool ok = pushWrite(cmd);
    if (ok) q_cv_.signal();
    q_mtx_.unlock();
    return ok;
}

// 同步读取接口 - 带互斥锁保护并检查写队列状态
const uint8_t* ModbusTask::syncRead(uint8_t device_id, uint16_t reg, uint16_t num) {
    q_mtx_.lock();
    
    // 检查是否有写操作正在队列中等待
    if (w_size_ > 0) {
        q_mtx_.unlock();
        // 返回错误标志：ack_read_buffer_[0] = 0 表示读取失败
        ack_read_buffer_[0] = 0x00;
        return ack_read_buffer_;
    }
    else if(hrt_elapsed_time(w_last_time_) < 200_ms)
    {
        q_mtx_.unlock();
        // 返回错误标志：ack_read_buffer_[0] = 0 表示读取失败
        ack_read_buffer_[0] = 0x00;
        // os::lowsyslog("[w_last_time_ :%llu], [_period_ms: %lu]\n", w_last_time_, _period_ms);
        return ack_read_buffer_;
    }
    q_mtx_.unlock();
    
    // 执行同步读取
    r_last_time_ = hrt_absolute_time();
    return buildRLongCmd(device_id, reg, num);
}

void ModbusTask::main() {
    char name[32];
    snprintf(name, sizeof(name), "modbus_task-%u", _uart_port);
    setName(name);

    w_last_time_ = hrt_absolute_time();

    while (running_) {
        q_mtx_.lock();

        WriteCmd wcmd{};
        bool has_work = false;

        // 等待队列中有任务，或定期唤醒检查状态
        while (w_size_ == 0 && running_) {
            q_cv_.wait();  // 自动释放 q_mtx_，等待信号，然后重新获取 q_mtx_
        }
        
        if (w_size_ > 0 
            && hrt_elapsed_time(w_last_time_) > _period_ms 
            && hrt_elapsed_time(r_last_time_) > 500_ms) 
        {
            (void)popWrite(wcmd);
            has_work = true;
            w_last_time_ = hrt_absolute_time();
        }
        q_mtx_.unlock();

        if (!has_work) {
            continue;  // 如果被其他原因唤醒但没有任务，继续等待
        }

        // os::lowsyslog("[modbus task]: write cmd, device_id: %d, reg: %d, reg_num: %d, data_length: %d\n", wcmd.device_id, wcmd.reg, wcmd.reg_num, wcmd.data_length);
        if (wcmd.data_length > 0) {
            (void)buildWLongCmd(
                wcmd.device_id, 
                wcmd.reg, 
                wcmd.reg_num, 
                wcmd.data_length, 
                wcmd.data);
        }

        // 让出CPU时间，允许其他任务运行（包括看门狗重置）
        // chThdSleepMilliseconds(50);
    }
}
/*
Tx：05 10 03 05 00 01 02 00 00 A7 C5 //写入H03_05参数值0
Rx：05 10 03 05 00 01 10 08 //

Tx：05 10 03 07 00 01 02 00 01 67 E7 //写入H03_07参数值1
Rx：05 10 03 07 00 01 B1 C8 //

Tx：05 10 03 09 00 01 02 00 00 A7 09 //写入H03_09参数值0
Rx：05 10 03 09 00 01 D0 0B //

Tx：05 10 03 05 00 01 02 00 01 66 05 //写入H03_05参数值1
Rx：05 10 03 05 00 01 10 08 //
*/
// 成员版：写长帧（构帧+发送+读ACK+校验）
const uint8_t* ModbusTask::buildWLongCmd(uint8_t device_id, uint16_t reg, uint16_t reg_num,
    uint8_t data_length, uint16_t* data) {
    write_buffer_[0] = device_id;
    write_buffer_[1] = CMD_WRITE;
    write_buffer_[2] = static_cast<uint8_t>(reg >> 8);
    write_buffer_[3] = static_cast<uint8_t>(reg & 0xFF);
    write_buffer_[4] = static_cast<uint8_t>(reg_num >> 8);
    write_buffer_[5] = static_cast<uint8_t>(reg_num & 0xFF);
    write_buffer_[6] = data_length;
    uint8_t* data_ptr = write_buffer_ + 7;
    const uint8_t data_num = data_length / 2;
    for (uint8_t i = 0; i < data_num; i++) {
        *data_ptr++ = static_cast<uint8_t>(data[i] >> 8);
        *data_ptr++ = static_cast<uint8_t>(data[i] & 0xFF);
    }

    uint16_t crc = lookupTableCRC(write_buffer_, 7 + data_length);
    write_buffer_[7 + data_length] = static_cast<uint8_t>(crc >> 8);
    write_buffer_[8 + data_length] = static_cast<uint8_t>(crc & 0xFF);

    os::lowsyslog("write cmd: ");
    for(int i = 0; i < MBD_CMD_WRITE_SIZE + data_length; i++) {
        os::lowsyslog(" %02x", write_buffer_[i]);
    }
    os::lowsyslog("\n");

    serialWrite(write_buffer_, MBD_CMD_WRITE_SIZE + data_length);
    w_last_time_ = hrt_absolute_time();

    int count = 0;
    while (count < MBD_TIME_OUT_COUNT) {
        size_t ack_len = serialRead(ack_write_buffer_, MBD_ACK_WRITE_BUFFER_SIZE);
        if (ack_len > MBD_ACK_WRITE_FRAME_SIZE - 1) {
            uint16_t crc_of_right = lookupTableCRC(write_buffer_, 6);
            uint8_t ack_type = checkWriteResponse(ack_write_buffer_, MBD_ACK_WRITE_BUFFER_SIZE, device_id, crc_of_right);
            if (ack_type == 0x00) {
                // os::lowsyslog("write ack ok\n");
                os::lowsyslog("write ack: ");
                for(size_t i = 0; i < ack_len; i++) {
                    os::lowsyslog(" %02x", ack_write_buffer_[i]);
                }
                os::lowsyslog("\n");
                return write_buffer_;
            }
        }
        ++count;
        os::lowsyslog("write %04x count: %d, ack_len: %d\n", reg, count, ack_len);
        for(size_t i = 0; i < ack_len; i++) {
            os::lowsyslog(" %02x", ack_write_buffer_[i]);
        }
        os::lowsyslog("\n");
        serialWrite(write_buffer_, MBD_CMD_WRITE_SIZE + data_length);
        w_last_time_ = hrt_absolute_time();
    }
    os::lowsyslog("write ack failed\n");
    return write_buffer_;
}

// 成员版：读长帧（构帧+发送+读ACK+校验）
const uint8_t* ModbusTask::buildRLongCmd(uint8_t device_id, uint16_t reg, uint16_t num) {
    read_buffer_[0] = device_id;
    read_buffer_[1] = CMD_READ;
    read_buffer_[2] = static_cast<uint8_t>(reg >> 8);
    read_buffer_[3] = static_cast<uint8_t>(reg & 0xFF);
    read_buffer_[4] = static_cast<uint8_t>(num >> 8);
    read_buffer_[5] = static_cast<uint8_t>(num & 0xFF);

    uint16_t crc = lookupTableCRC(read_buffer_, MBD_CMD_READ_SIZE);
    read_buffer_[6] = static_cast<uint8_t>(crc >> 8);
    read_buffer_[7] = static_cast<uint8_t>(crc & 0xFF);

    serialWrite(read_buffer_, MBD_CMD_READ_SIZE + 2);
    // int count = 0;
    // while (count < MBD_TIME_OUT_COUNT) {
    size_t ack_len = serialRead(ack_read_buffer_, MBD_ACK_READ_BUFFER_SIZE);
    if (ack_len > MBD_ACK_READ_FRAME_SIZE - 1) {
        uint8_t ack_type = checkReadResponse(ack_read_buffer_, MBD_ACK_READ_BUFFER_SIZE, device_id);
        if (ack_type == 0x00) {
            return ack_read_buffer_;
        }
    }
    // os::lowsyslog("read %04x ack_len: %d\n", reg, ack_len);
    for(size_t i = 0; i < ack_len; i++) {
        os::lowsyslog(" %02x", ack_read_buffer_[i]);
    }
    // os::lowsyslog("\n");
        // ++count;
        // serialWrite(read_buffer_, MBD_CMD_READ_SIZE + 2);
    // }
    ack_read_buffer_[0] = 0;
    return ack_read_buffer_;
}

// CRC 查表法
uint16_t ModbusTask::lookupTableCRC(const uint8_t* data, uint16_t length) {
    static const uint16_t crc_table[] = {
        0x0000,0xC0C1,0xC181,0x0140,0xC301,0x03C0,0x0280,0xC241,
        0xC601,0x06C0,0x0780,0xC741,0x0500,0xC5C1,0xC481,0x0440,
        0xCC01,0x0CC0,0x0D80,0xCD41,0x0F00,0xCFC1,0xCE81,0x0E40,
        0x0A00,0xCAC1,0xCB81,0x0B40,0xC901,0x09C0,0x0880,0xC841,
        0xD801,0x18C0,0x1980,0xD941,0x1B00,0xDBC1,0xDA81,0x1A40,
        0x1E00,0xDEC1,0xDF81,0x1F40,0xDD01,0x1DC0,0x1C80,0xDC41,
        0x1400,0xD4C1,0xD581,0x1540,0xD701,0x17C0,0x1680,0xD641,
        0xD201,0x12C0,0x1380,0xD341,0x1100,0xD1C1,0xD081,0x1040,
        0xF001,0x30C0,0x3180,0xF141,0x3300,0xF3C1,0xF281,0x3240,
        0x3600,0xF6C1,0xF781,0x3740,0xF501,0x35C0,0x3480,0xF441,
        0x3C00,0xFCC1,0xFD81,0x3D40,0xFF01,0x3FC0,0x3E80,0xFE41,
        0xFA01,0x3AC0,0x3B80,0xFB41,0x3900,0xF9C1,0xF881,0x3840,
        0x2800,0xE8C1,0xE981,0x2940,0xEB01,0x2BC0,0x2A80,0xEA41,
        0xEE01,0x2EC0,0x2F80,0xEF41,0x2D00,0xEDC1,0xEC81,0x2C40,
        0xE401,0x24C0,0x2580,0xE541,0x2700,0xE7C1,0xE681,0x2640,
        0x2200,0xE2C1,0xE381,0x2340,0xE101,0x21C0,0x2080,0xE041,
        0xA001,0x60C0,0x6180,0xA141,0x6300,0xA3C1,0xA281,0x6240,
        0x6600,0xA6C1,0xA781,0x6740,0xA501,0x65C0,0x6480,0xA441,
        0x6C00,0xACC1,0xAD81,0x6D40,0xAF01,0x6FC0,0x6E80,0xAE41,
        0xAA01,0x6AC0,0x6B80,0xAB41,0x6900,0xA9C1,0xA881,0x6840,
        0x7800,0xB8C1,0xB981,0x7940,0xBB01,0x7BC0,0x7A80,0xBA41,
        0xBE01,0x7EC0,0x7F80,0xBF41,0x7D00,0xBDC1,0xBC81,0x7C40,
        0xB401,0x74C0,0x7580,0xB541,0x7700,0xB7C1,0xB681,0x7640,
        0x7200,0xB2C1,0xB381,0x7340,0xB101,0x71C0,0x7080,0xB041,
        0x5000,0x90C1,0x9181,0x5140,0x9301,0x53C0,0x5280,0x9241,
        0x9601,0x56C0,0x5780,0x9741,0x5500,0x95C1,0x9481,0x5440,
        0x9C01,0x5CC0,0x5D80,0x9D41,0x5F00,0x9FC1,0x9E81,0x5E40,
        0x5A00,0x9AC1,0x9B81,0x5B40,0x9901,0x59C0,0x5880,0x9841,
        0x8801,0x48C0,0x4980,0x8941,0x4B00,0x8BC1,0x8A81,0x4A40,
        0x4E00,0x8EC1,0x8F81,0x4F40,0x8D01,0x4DC0,0x4C80,0x8C41,
        0x4400,0x84C1,0x8581,0x4540,0x8701,0x47C0,0x4680,0x8641,
        0x8201,0x42C0,0x4380,0x8341,0x4100,0x81C1,0x8081,0x4040
    };
    uint16_t crc = 0xFFFF;
    while (length--) {
        uint8_t temp = *data++ ^ crc;
        crc >>= 8;
        crc ^= crc_table[temp];
    }
    // 与现有实现保持小端交换
    crc = (crc >> 8) | (crc << 8);
    return crc;
}

// 写应答校验
uint8_t ModbusTask::checkWriteResponse(uint8_t* buffer, uint16_t length, uint8_t device_id, uint16_t crc_of_right) {
    if (length < MBD_ACK_WRITE_FRAME_SIZE) return 0x04; // LENGTH 错误

    uint8_t* ptr = buffer;
    while (!(*ptr == device_id && *(ptr + 1) == CMD_WRITE)) {
        ptr++;
        if (ptr > buffer + length - MBD_ACK_WRITE_FRAME_SIZE) return 0x01; // FRAME 错
    }

    uint8_t ack_device_id = *ptr++;
    if (ack_device_id != device_id) return 0x02; // ID 错

    uint8_t function_code = *ptr++;
    if (function_code != CMD_WRITE) return 0x03; // 功能码错

    // 跳过地址与值
    ptr += 4;

    uint16_t received_crc = (static_cast<uint16_t>(*ptr++) << 8);
    received_crc |= *ptr;

    uint16_t calc_crc = lookupTableCRC((ptr - MBD_ACK_WRITE_FRAME_SIZE + 1), 6);
    if (received_crc != calc_crc) return 0x01; // FRAME 错
    if (received_crc != crc_of_right) return 0x05; // CRC 错
    return 0x00;
}

// 读应答校验
uint8_t ModbusTask::checkReadResponse(uint8_t* buffer, uint16_t length, uint8_t device_id) {
    if (length < MBD_ACK_READ_FRAME_SIZE) return 0x04; // LENGTH 错

    uint8_t* ptr = buffer;
    while (!(*ptr == device_id && *(ptr + 1) == CMD_READ)) {
        ptr++;
        if (ptr > buffer + length - MBD_ACK_READ_FRAME_SIZE) return 0x04; // LENGTH 错
    }

    uint8_t ack_device_id = *ptr++;
    if (ack_device_id != device_id) return 0x02; // ID 错

    uint8_t ack_function_code = *ptr++;
    if (ack_function_code != CMD_READ) return 0x03; // 功能码错

    uint8_t data_length = *ptr++;
    ptr += data_length;

    uint16_t calc_crc = lookupTableCRC(buffer, 3 + data_length);
    uint16_t received_crc = (static_cast<uint16_t>(*ptr++) << 8);
    received_crc |= *ptr;
    if (received_crc != calc_crc) return 0x01; // FRAME 错
    return 0x00;
}

void ModbusTask::initSerialPort(uint32_t baudrate) {
    if(_uart_port < 1) {
        _uart_port = 1;
    }
    else if(_uart_port > 6) {
        _uart_port = 6;
    }

    _port_index = static_cast<uint8_t>(_uart_port - 1);

    _baudrate = baudrate;

    static SerialConfig serial_cfg;
    serial_cfg = SerialConfig();
    serial_cfg.speed = baudrate;
    serial_cfg.cr2 = USART_CR2_STOP1_BITS;

    sdStop(serial_ports[_port_index]);
    sdStart(serial_ports[_port_index], &serial_cfg);
}

size_t ModbusTask::serialWrite(const uint8_t* data, size_t len) {
    return sdWrite(serial_ports[_port_index], data, len);
}

size_t ModbusTask::serialRead(uint8_t* buffer, size_t maxlen) {
    return sdReadTimeout(serial_ports[_port_index], buffer, maxlen, _read_timeout_ms);  // 20ms
}

} // namespace modbus_task