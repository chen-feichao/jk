#!/usr/bin/env python3
"""
Remote firmware update script
Implements the kdg protocol for bootloader communication
"""

import serial
import sys
import time
import os
from pathlib import Path

# YModem control characters
SOH = 0x01
STX = 0x02
EOT = 0x04
ACK = 0x06
NAK = 0x15
CAN = 0x18

def calc_checksum(data):
    """Calculate simple checksum"""
    return sum(data) & 0xFF

def send_block(ser, block_num, data, use_1k=False):
    """Send a single YModem block"""
    block_size = 1024 if use_1k else 128
    header = STX if use_1k else SOH
    
    if len(data) < block_size:
        data = data + bytes([0x1A] * (block_size - len(data)))
    
    packet = bytes([header])
    packet += bytes([block_num & 0xFF])
    packet += bytes([(255 - block_num) & 0xFF])
    packet += data[:block_size]
    
    checksum = calc_checksum(data[:block_size])
    packet += bytes([checksum])
    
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

def send_command(ser, command, timeout=5):
    """Send command and wait for response"""
    print(f"Sending: {command}")
    ser.write((command + "\r\n").encode())
    ser.flush()
    
    # Wait for response
    start_time = time.time()
    buffer = b''
    
    while time.time() - start_time < timeout:
        if ser.in_waiting > 0:
            data = ser.read(ser.in_waiting)
            buffer += data
            
            # Print received data for debugging
            try:
                text = data.decode('utf-8', errors='ignore')
                if text.strip():
                    print(f"Received: {repr(text)}", end='', flush=True)
            except:
                pass
            
            # Check if we have a complete line
            if b'\n' in buffer:
                lines = buffer.split(b'\n')
                for line in lines[:-1]:
                    line_str = line.decode('utf-8', errors='ignore').strip()
                    if line_str:
                        print(f"\nReceived: {line_str}")
                        return line_str
                buffer = lines[-1]
        
        time.sleep(0.1)
    
    print(f"\nTimeout waiting for response")
    return None

def send_command_with_dual_response(ser, command, expected_response1, expected_response2, max_retries=15, retry_delay=0.5):
    """Send command with retry until one of two expected responses is received
    Returns: 0=no response, 1=response1, 2=response2"""
    for attempt in range(max_retries):
        if attempt > 0:
            print(f"Retry {attempt}/{max_retries}...")
            time.sleep(retry_delay)
        
        print(f"Sending: {command}")
        ser.write((command + "\r\n").encode())
        ser.flush()
        
        # Wait for response
        start_time = time.time()
        buffer = b''
        timeout = 3
        
        while time.time() - start_time < timeout:
            if ser.in_waiting > 0:
                data = ser.read(ser.in_waiting)
                buffer += data
                
                # Decode buffer for checking
                buffer_str = buffer.decode('utf-8', errors='ignore')
                
                # Check for response 2 FIRST (bootloader has priority)
                # This prevents matching :1 when :2 is present
                if expected_response2 in buffer_str:
                    print(f"✓ Received: {expected_response2}")
                    return 2
                
                # Check for response 1 (from application)
                if expected_response1 in buffer_str:
                    print(f"✓ Received: {expected_response1}")
                    return 1
            
            time.sleep(0.05)
        
        print(f"No valid response on attempt {attempt + 1}")
    
    print(f"ERROR: Failed after {max_retries} attempts")
    return 0

def send_command_with_retry(ser, command, expected_response, max_retries=15, retry_delay=0.5):
    """Send command with retry until expected response is received"""
    for attempt in range(max_retries):
        if attempt > 0:
            print(f"Retry {attempt}/{max_retries}...")
            time.sleep(retry_delay)
        
        print(f"Sending: {command}")
        ser.write((command + "\r\n").encode())
        ser.flush()
        
        # Wait for response
        start_time = time.time()
        buffer = b''
        timeout = 3  # Reduced from 5 to 3 seconds
        
        while time.time() - start_time < timeout:
            if ser.in_waiting > 0:
                data = ser.read(ser.in_waiting)
                buffer += data
                
                # Check if expected response is in buffer
                if expected_response.encode() in buffer:
                    print(f"✓ Received expected response: {expected_response}")
                    return True
            
            time.sleep(0.05)  # Reduced from 0.1 to 0.05
        
        print(f"No valid response on attempt {attempt + 1}")
    
    print(f"ERROR: Failed after {max_retries} attempts")
    return False

def remote_update(port, filename, baudrate=115200):
    """Perform remote firmware update"""
    
    if not os.path.exists(filename):
        print(f"Error: File '{filename}' not found")
        return False
    
    file_size = os.path.getsize(filename)
    file_name = Path(filename).name
    
    print(f"=== Remote Firmware Update ===")
    print(f"Port: {port}")
    print(f"Baudrate: {baudrate}")
    print(f"File: {filename}")
    print(f"Size: {file_size} bytes")
    print()
    
    try:
        # Open serial port
        ser = serial.Serial(port, baudrate, timeout=1)
        print(f"Serial port opened: {port}")
        print()
        
        # Step 1: Send start request (with retry for bootloader reboot)
        print("=== Step 1: Handshake ===")
        print("Sending start command (will retry if device is rebooting)...")
        
        # Try to detect both responses:
        # - "kdg_boot@update_Answer.start:1" from application (will reboot)
        # - "kdg_boot@update_Answer.start:2" from bootloader (already in bootloader)
        response_received = send_command_with_dual_response(
            ser, 
            "kdg_app@update_Request.start:1",
            "kdg_boot@update_Answer.start:1",  # From app
            "kdg_boot@update_Answer.start:2",  # From bootloader
            max_retries=15, 
            retry_delay=0.5
        )
        
        if response_received == 0:
            print("ERROR: No valid start response")
            print("Make sure the device is powered on and UART2 is connected")
            ser.close()
            return False
        elif response_received == 1:
            print("✓ Application acknowledged, device will reboot to bootloader")
            print("Waiting for bootloader to start...")
            time.sleep(3)  # Wait longer for reboot (increased from 2 to 3 seconds)
            
            # Clear serial buffer aggressively to remove ALL stale data
            print("Clearing serial buffer...")
            total_discarded = 0
            for _ in range(10):  # Try up to 10 times
                ser.reset_input_buffer()
                ser.reset_output_buffer()
                time.sleep(0.1)
                # Read and discard any remaining data
                if ser.in_waiting > 0:
                    discarded = ser.read(ser.in_waiting)
                    total_discarded += len(discarded)
                else:
                    break  # No more data, buffer is clean
            
            if total_discarded > 0:
                print(f"Discarded {total_discarded} bytes total from buffer")
            
            time.sleep(0.5)
            
            # After reboot, send start command again to bootloader
            print("Sending start command to bootloader...")
            
            # Use a more aggressive approach: send command multiple times and look for :2
            response_received = 0
            for attempt in range(10):
                if attempt > 0:
                    print(f"Retry {attempt}/10...")
                    time.sleep(0.5)
                
                # Clear buffer before sending
                ser.reset_input_buffer()
                time.sleep(0.1)
                
                print(f"Sending: kdg_app@update_Request.start:1")
                ser.write(("kdg_app@update_Request.start:1" + "\r\n").encode())
                ser.flush()
                
                # Wait for response with shorter timeout
                start_time = time.time()
                buffer = b''
                timeout = 2
                
                while time.time() - start_time < timeout:
                    if ser.in_waiting > 0:
                        data = ser.read(ser.in_waiting)
                        buffer += data
                        
                        # Decode and check for :2 (bootloader response)
                        buffer_str = buffer.decode('utf-8', errors='ignore')
                        
                        if "kdg_boot@update_Answer.start:2" in buffer_str:
                            print(f"✓ Received: kdg_boot@update_Answer.start:2")
                            response_received = 2
                            break
                    
                    time.sleep(0.05)
                
                if response_received == 2:
                    break
            
            if response_received != 2:
                print("ERROR: Bootloader did not respond with :2")
                print("This may indicate the bootloader is not receiving commands on UART2")
                ser.close()
                return False
            
            print("✓ Bootloader confirmed with :2")
        elif response_received == 2:
            print("✓ Already in bootloader, proceeding directly to YModem")
        
        print("✓ Handshake successful")
        print()
        
        # At this point, we should have received :2 from bootloader
        # Bootloader will automatically erase flash and start YModem
        print("=== Step 2: Flash Erase ===")
        print("Bootloader will erase flash automatically...")
        print("This may take 10-20 seconds...")
        time.sleep(2)  # Give bootloader time to start erasing
        print()
        
        # Step 3: YModem transfer
        print("=== Step 3: Transfer Firmware ===")
        print("Waiting for YModem handshake...")
        
        # Wait for NAK
        start_time = time.time()
        initial_char = None
        while time.time() - start_time < 10:
            if ser.in_waiting > 0:
                ch = ser.read(1)[0]
                if ch == NAK:
                    initial_char = ch
                    print(f"Received NAK, starting transfer...")
                    break
        
        if initial_char is None:
            print("ERROR: No NAK received from bootloader")
            return False
        
        # Send block 0 (file info)
        print(f"Sending file info...")
        file_info = file_name.encode() + b'\x00'
        file_info += str(file_size).encode() + b'\x00'
        send_block(ser, 0, file_info, use_1k=False)
        
        if not wait_for_char(ser, ACK, timeout=5):
            print("ERROR: No ACK for block 0")
            return False
        
        # Wait for NAK for data blocks
        if not wait_for_char(ser, NAK, timeout=5):
            print("ERROR: No NAK for data blocks")
            return False
        
        # Send file data
        print(f"Sending {file_size} bytes...")
        with open(filename, 'rb') as f:
            block_num = 1
            bytes_sent = 0
            
            while True:
                data = f.read(1024)
                if not data:
                    break
                
                send_block(ser, block_num, data, use_1k=True)
                
                if not wait_for_char(ser, ACK, timeout=5):
                    print(f"\nERROR: No ACK for block {block_num}")
                    return False
                
                bytes_sent += len(data)
                progress = (bytes_sent / file_size) * 100
                print(f"\rProgress: {bytes_sent}/{file_size} bytes ({progress:.1f}%)", end='', flush=True)
                
                block_num = (block_num + 1) & 0xFF
        
        print("\n\nSending EOT...")
        ser.write(bytes([EOT]))
        ser.flush()
        
        if not wait_for_char(ser, ACK, timeout=5):
            print("ERROR: No ACK for EOT")
            return False
        
        print()
        print("=== Transfer Complete ===")
        print("✓ Firmware update successful!")
        print("The device will reboot automatically...")
        
        ser.close()
        return True
        
    except serial.SerialException as e:
        print(f"Serial error: {e}")
        return False
    except Exception as e:
        print(f"Error: {e}")
        import traceback
        traceback.print_exc()
        return False

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python3 remote_update.py <serial_port> <firmware_file>")
        print("Example: python3 remote_update.py /dev/ttyUSB0 firmware.bin")
        print("         python3 remote_update.py COM4 firmware.bin")
        sys.exit(1)
    
    port = sys.argv[1]
    filename = sys.argv[2]
    
    success = remote_update(port, filename)
    sys.exit(0 if success else 1)

