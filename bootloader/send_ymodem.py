#!/usr/bin/env python3
"""
Simple YModem sender for bootloader firmware upload
Usage: python3 send_ymodem.py /dev/ttyUSB1 firmware.bin
"""

import serial
import sys
import time
import os
from pathlib import Path

# YModem control characters
SOH = 0x01  # Start of 128-byte block
STX = 0x02  # Start of 1024-byte block  
EOT = 0x04  # End of transmission
ACK = 0x06  # Acknowledge
NAK = 0x15  # Negative acknowledge
CAN = 0x18  # Cancel
CRC16 = 0x43  # 'C' - Request CRC mode

def calc_crc16(data):
    """Calculate CRC-16-CCITT"""
    crc = 0
    for byte in data:
        crc ^= byte << 8
        for _ in range(8):
            if crc & 0x8000:
                crc = (crc << 1) ^ 0x1021
            else:
                crc = crc << 1
            crc &= 0xFFFF
    return crc

def calc_checksum(data):
    """Calculate simple checksum (sum of all bytes mod 256)"""
    return sum(data) & 0xFF

def send_block(ser, block_num, data, use_1k=False, use_crc=True, debug=False):
    """Send a single YModem block"""
    block_size = 1024 if use_1k else 128
    header = STX if use_1k else SOH
    
    # Pad data to block size
    if len(data) < block_size:
        data = data + bytes([0x1A] * (block_size - len(data)))
    
    # Build packet
    packet = bytes([header])
    packet += bytes([block_num & 0xFF])
    packet += bytes([(255 - block_num) & 0xFF])
    packet += data[:block_size]
    
    # Calculate and append checksum or CRC
    if use_crc:
        crc = calc_crc16(data[:block_size])
        packet += bytes([crc >> 8, crc & 0xFF])
        if debug:
            print(f"  Block {block_num}: header=0x{header:02X}, seq=0x{block_num:02X}, ~seq=0x{(255-block_num)&0xFF:02X}, CRC=0x{crc:04X}")
    else:
        checksum = calc_checksum(data[:block_size])
        packet += bytes([checksum])
        if debug:
            print(f"  Block {block_num}: header=0x{header:02X}, seq=0x{block_num:02X}, ~seq=0x{(255-block_num)&0xFF:02X}, checksum=0x{checksum:02X}, data_len={len(data[:block_size])}")
    
    # Send packet
    ser.write(packet)
    ser.flush()
    
    return len(packet)

def wait_for_char(ser, expected, timeout=10):
    """Wait for a specific character"""
    start_time = time.time()
    while time.time() - start_time < timeout:
        if ser.in_waiting > 0:
            ch = ser.read(1)[0]
            if ch == expected:
                return True
            elif ch == CAN:
                print(f"Received CAN, transfer cancelled")
                return False
    return False

def send_ymodem(port, filename, baudrate=115200):
    """Send file using YModem protocol"""
    
    if not os.path.exists(filename):
        print(f"Error: File '{filename}' not found")
        return False
    
    file_size = os.path.getsize(filename)
    file_name = Path(filename).name
    
    print(f"YModem Sender")
    print(f"Port: {port}")
    print(f"Baudrate: {baudrate}")
    print(f"File: {filename}")
    print(f"Size: {file_size} bytes")
    print()
    
    try:
        # Open serial port
        ser = serial.Serial(port, baudrate, timeout=1)
        print(f"Serial port opened: {port}")
        
        # Wait for initial NAK or 'C', or ERASE_DONE message
        print("Waiting for receiver to start...")
        print("The bootloader will first erase Flash (10-20 seconds)")
        print("Then send 'ERASE_DONE' signal before starting YModem")
        start_time = time.time()
        initial_char = None
        retry_count = 0
        max_retries = 120  # 2分钟超时
        
        erase_done = False
        buffer = b''
        
        while time.time() - start_time < max_retries:
            if ser.in_waiting > 0:
                data = ser.read(ser.in_waiting)
                buffer += data
                
                # 检查是否收到ERASE_DONE
                if b'ERASE_DONE' in buffer:
                    print("\nReceived ERASE_DONE signal!")
                    print("Flash erase complete, starting YModem transfer...")
                    erase_done = True
                    buffer = b''  # 清空缓冲区
                    time.sleep(0.5)  # 等待一下
                    continue
                
                # 检查是否收到ERASING
                if b'ERASING' in buffer:
                    print("\nBootloader is erasing Flash, please wait...")
                    buffer = b''
                    continue
                
                # 检查是否收到ERASE_FAILED
                if b'ERASE_FAILED' in buffer:
                    print("\nERROR: Flash erase failed!")
                    return False
                
                # 如果已经擦除完成，等待NAK或C
                if erase_done:
                    for byte in data:
                        if byte == NAK or byte == CRC16:
                            initial_char = byte
                            print(f"Received: 0x{byte:02X} ({'NAK' if byte == NAK else 'C'})")
                            break
                    if initial_char:
                        break
            else:
                # 每5秒显示一次等待状态
                if int(time.time() - start_time) > retry_count:
                    retry_count = int(time.time() - start_time)
                    if retry_count % 5 == 0 and retry_count > 0:
                        if erase_done:
                            print(f"Waiting for YModem handshake... ({retry_count}s)")
                        else:
                            print(f"Waiting for erase to complete... ({retry_count}s)")
                time.sleep(0.1)
        
        if initial_char is None:
            print("Timeout waiting for receiver")
            return False
        
        use_crc = (initial_char == CRC16)
        print(f"Using {'CRC-16' if use_crc else 'checksum'} mode")
        
        # Send block 0 (file info)
        print("\nSending block 0 (file info)...")
        file_info = file_name.encode() + b'\x00'
        file_info += str(file_size).encode() + b'\x00'
        send_block(ser, 0, file_info, use_1k=False, use_crc=use_crc, debug=True)
        
        if not wait_for_char(ser, ACK, timeout=5):
            print("No ACK for block 0")
            return False
        print("Block 0 ACK received")
        
        # Wait for NAK or 'C' for data blocks
        print("Waiting for data block request...")
        start_time = time.time()
        data_char = None
        while time.time() - start_time < 5:
            if ser.in_waiting > 0:
                ch = ser.read(1)[0]
                if ch == NAK or ch == CRC16:
                    data_char = ch
                    print(f"Received: 0x{ch:02X} ({'NAK' if ch == NAK else 'C'})")
                    break
        
        if data_char is None:
            print("No request for data blocks")
            return False
        
        # Update CRC mode if changed
        use_crc = (data_char == CRC16)
        print(f"Data blocks will use {'CRC-16' if use_crc else 'checksum'} mode")
        print("Ready for data blocks")
        
        # Send file data
        print(f"\nSending {file_size} bytes...")
        with open(filename, 'rb') as f:
            block_num = 1
            bytes_sent = 0
            
            while True:
                data = f.read(1024)
                if not data:
                    break
                
                # Send block
                send_block(ser, block_num, data, use_1k=True, use_crc=use_crc, debug=(block_num <= 3))
                
                # Wait for ACK
                if not wait_for_char(ser, ACK, timeout=5):
                    print(f"\nNo ACK for block {block_num}")
                    return False
                
                bytes_sent += len(data)
                progress = (bytes_sent / file_size) * 100
                print(f"\rProgress: {bytes_sent}/{file_size} bytes ({progress:.1f}%)", end='', flush=True)
                
                block_num = (block_num + 1) & 0xFF
        
        print("\n\nSending EOT...")
        ser.write(bytes([EOT]))
        ser.flush()
        
        if not wait_for_char(ser, ACK, timeout=5):
            print("No ACK for EOT")
            return False
        
        print("Transfer complete!")
        
        ser.close()
        return True
        
    except serial.SerialException as e:
        print(f"Serial error: {e}")
        return False
    except Exception as e:
        print(f"Error: {e}")
        return False

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python3 send_ymodem.py <serial_port> <firmware_file>")
        print("Example: python3 send_ymodem.py /dev/ttyUSB1 firmware.bin")
        print("         python3 send_ymodem.py COM4 firmware.bin")
        sys.exit(1)
    
    port = sys.argv[1]
    filename = sys.argv[2]
    
    success = send_ymodem(port, filename)
    sys.exit(0 if success else 1)
