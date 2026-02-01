/*
 * Copyright (C) 2014-2017  Zubax Robotics  <info@zubax.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Author: Pavel Kirienko <pavel.kirienko@zubax.com>
 */

#include "interface_uart.hpp"
#include <ctime>
#include <cstring>
#include <zubax_chibios/os.hpp>
#include "node.hpp"
#include <uavcan/uavcan.hpp>
#include <uavcan/equipment/gnss/RTCMStream.hpp>
#include <uavcan/protocol/debug/KeyValue.hpp>
#include "../UA_UAVCAN/dsdl/generated/ua/SdkTunnel.hpp"

static unsigned short const wCRC16Table[256] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
	0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
	0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
	0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
	0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
	0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
	0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
	0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
	0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
	0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
	0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
	0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
	0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
	0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
	0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
	0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
	0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
	0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
	0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
	0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
	0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
	0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
	0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
	0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
	0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
	0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
	0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
	0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
};

namespace NP_uart
{
void CRC16(const unsigned char* pDataIn, int iLenIn, unsigned short* pCRCOut)
{
	unsigned short wResult = 0;
	unsigned short wTableNo = 0;
	int i = 0;
	for( i = 0; i < iLenIn; i++)
	{
	wTableNo = ((wResult & 0xff) ^ (pDataIn[i] & 0xff));
	wResult = ((wResult >> 8) & 0xff) ^ wCRC16Table[wTableNo];
	}
	*pCRCOut = wResult;
}

bool MessageReceiver::nextByte(const Timestamps& ts, std::uint8_t byte)
{
   bool ret_value = false;
//   os::lowsyslog("%02x \n", byte);
   switch (box_state)
   {
		case BOX_State::FixHead1:
		{
			if (byte == 0xAA)
			{
				box_state = BOX_State::FixHead2;
				sync_char_ts = ts;
				payload_buffer[0] = 0xAA;
			}
			break;
		}
		case BOX_State::FixHead2:
		{
			if(byte == 0xAA){
				box_state = BOX_State::FixHead1;
				return false;
			}
			payload_len_expected = byte;
			payload_buffer[1] = byte;
			box_state = BOX_State::DATA;
			payload_len_received = 2;

			break;
		}
		case BOX_State::DATA:
		{
//			os::lowsyslog("DATA read:%d   %02x\n",payload_len_received,byte);
			payload_buffer[payload_len_received] = byte;
			payload_len_received++;
			if (payload_len_received >=(payload_len_expected-2))
			{
				box_state = BOX_State::CheckSum;
			}
			break;
		}
		case BOX_State::CheckSum:
		{
			payload_buffer[payload_len_received] = byte;
			payload_len_received++;
			if (payload_len_received >= payload_len_expected)
			{
				CRC16(payload_buffer,(payload_len_expected-2),&checksum);
				if(checksum != ((payload_buffer[payload_len_expected-1]<<8) | payload_buffer[payload_len_expected-2]))
				{
					os::lowsyslog("checksum:%x  %02x  %02x\n",checksum,payload_buffer[payload_len_expected-1],payload_buffer[payload_len_expected-2]);
				}
				else{
					os::lowsyslog("CRC16 OK\n");
					box_state = BOX_State::FixHead1;
					ret_value = true;
				}
				box_state = BOX_State::FixHead1;
			}
			break;
		}
		default:
		{
//			assert(0);
			reset();
		}
   }

   return ret_value;
}


unsigned MessageReceiver::getReadLenHint() const
{
    unsigned retval = 1;
    if ((state == State::Payload) && (payload_len_expected > payload_len_received))
    {
        retval = payload_len_expected - payload_len_received;
    }
    assert(retval > 0);
    return retval;
}

Send_data MessageReceiver::make_data_frame() const
{
	Send_data pack_state{};

	for(uint8_t i=0; i<128;i++){
		pack_state.buffer[i] = payload_buffer[i];
	}
	return pack_state;
}

void MessageReceiver::reset()
{
	box_state = BOX_State::FixHead1;
//    os::lowsyslog("go back idle...\n");
    msg_head_len = 0;
    payload_len_expected = 0;
	rx_total_index = 0;
}

/*
 * IOManager
 */
constexpr unsigned IOManager::ValidBaudRates[];


void IOManager::handle_card_msg(const Send_data &msg)
{
    if (on_message)
    {
        on_message(msg);
    }
}

bool IOManager::configure(os::watchdog::Timer& wdt)
{
    wdt.reset();
    platform_.portSetBaudRate(TargetBaudRate);
    rx_.reset();

    return true;
}

void IOManager::spin(unsigned timeout_ms)
{
    const auto deadline = platform_.getMonotonicUSec() + timeout_ms * 1000ULL;
    do
    {
        /*
         * Read from the port
         */
        constexpr unsigned ReadTimeoutMs = 1;
        constexpr unsigned BufferSize = 128;
        std::uint8_t buffer[BufferSize];
        Timestamps read_ts;
        unsigned bytes_read = BufferSize;
        bytes_read = platform_.portRead(buffer, bytes_read, ReadTimeoutMs);
        read_ts.real_usec = platform_.getRealUSec();
        read_ts.mono_usec = platform_.getMonotonicUSec();

        /*
         * Pass the data to the receiver state machine byte-by-byte
         */
//        uint8_t test = 0x5a;
//        send_direct(&test, 1);
        const std::uint8_t* byte_ptr = buffer;
        if(bytes_read > 0)
        {
        	Send_data msg;
        	msg.len = bytes_read;
        	memcpy(msg.buffer, byte_ptr, msg.len);
//        	os::lowsyslog("bytes_read :%d, %x\n",bytes_read, msg.buffer[0]);
        	handle_card_msg(msg);
        }
    }
    while (platform_.getMonotonicUSec() < deadline);
}

void IOManager::send_direct(const uint8_t *msg, uint8_t len)
{
	platform_.portWrite(msg,len);
}

/*
 * Driver
 */

void Driver::Handle_card_msg(const Send_data &msg)
{
	_data.len = msg.len;
	memcpy(_data.buffer, msg.buffer, msg.len);
	if (on_fix)
	{
		on_fix(_data);
	}
}


bool Driver::configure(os::watchdog::Timer& wdt)
{
    wdt.reset();
    if (!io_.on_message)
    {
        io_.on_message = std::bind(&Driver::Handle_card_msg, this, std::placeholders::_1);
    }
    wdt.reset();

    if (!io_.configure(wdt))
    {
        return false;
    }
    configured_at_mono_usec_ = io_.getMonotonicUSec();
    configureCanAcceptanceFilters(node::getNode(), uavcan::CanAcceptanceFilterConfigurator::IgnoreAnonymousMessages);
    static uavcan::Subscriber<ua::SdkTunnel> misc_sub(node::getNode());
	const int log_sub_start_res = misc_sub.start(
	   [&](const uavcan::ReceivedDataStructure<ua::SdkTunnel>& msg)
	   {
			io_.send_direct(&msg.buffer[0], msg.buffer[1]);
	   });

       if (log_sub_start_res < 0)
	   {
    	   os::lowsyslog("sub fail\n");
	   }
    configureCanAcceptanceFilters(node::getNode(), uavcan::CanAcceptanceFilterConfigurator::IgnoreAnonymousMessages);
	wdt.reset();
	return true;
}


void Driver::spin(unsigned timeout_ms)
{
    io_.spin(timeout_ms);
}


void Driver::printUbloxBasicInfo()
{
}
}
