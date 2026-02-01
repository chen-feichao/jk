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

#pragma once

#include <cassert>
#include <cstdint>
#include <functional>
#include <algorithm>
#include <zubax_chibios/os.hpp>
#include <zubax_chibios/util/shell.hpp>
#include <ch.hpp>
#include <list>
#include <ctime>
#include <uavcan/transport/can_acceptance_filter_configurator.hpp>
namespace NP_uart
{
#define GPS_EPOCH_SECS ((time_t)1234567890ULL)
#define RXDATA_FIX1 0x5A
#define RXDATA_FIX2 0x5A
#define RXDATA_LOCK 0x01
#define RXDATA_UNLOCK 0x00
#define  PI  3.141592653

#define NOVATEL_HARDWARE 1

enum DeviceBusType {
	DeviceBusType_UNKNOWN = 0,
	DeviceBusType_I2C     = 1,
	DeviceBusType_SPI     = 2,
	DeviceBusType_UAVCAN  = 3,
};

struct DeviceStructure {
	enum DeviceBusType bus_type : 3;
	uint8_t bus: 5;    // which instance of the bus type
	uint8_t address;   // address on the bus (eg. I2C address)
	uint8_t devtype;   // device class specific device type
};

union DeviceId {
	struct DeviceStructure devid_s;
	uint32_t devid;
};


struct Message
{
    std::uint8_t cls = 0;
    std::uint8_t id = 0;
    const std::uint8_t* payload = nullptr;
    std::uint16_t len = 0;

    template <typename MessageStruct>
    static Message make(const MessageStruct& msgstruct, unsigned len = sizeof(MessageStruct))
    {
        auto message = Message();
        message.cls = MessageStruct::Class;
        message.id  = MessageStruct::ID;
        message.len = len;
        message.payload = reinterpret_cast<const std::uint8_t*>(&msgstruct);
        return message;
    }
};

struct Timestamps
{
    std::uint64_t mono_usec = 0;
    std::uint64_t real_usec = 0;
};

struct RxMessage : public Message, public Timestamps
{
    template <typename PayloadStruct>
    const PayloadStruct* tryCastTo() const
    {
        if (cls == PayloadStruct::Class && id == PayloadStruct::ID)
        {
            return reinterpret_cast<const PayloadStruct*>(payload);
        }
        return nullptr;
    }
};


#define UBX_RX_NAV_PVT_FLAGS_GNSSFIXOK		0x01	/**< gnssFixOK (A valid fix (i.e within DOP & accuracy masks)) */
#define UBX_RX_NAV_PVT_FLAGS_DIFFSOLN		0x02	/**< diffSoln (1 if differential corrections were applied) */
#define UBX_RX_NAV_PVT_FLAGS_PSMSTATE		0x1C	/**< psmState (Power Save Mode state (see Power Management)) */
#define UBX_RX_NAV_PVT_FLAGS_HEADVEHVALID	0x20	/**< headVehValid (Heading of vehicle is valid) */
#define UBX_RX_NAV_PVT_FLAGS_CARRSOLN		0xC0	/**< Carrier phase range solution (RTK mode) */
/*
 * Output data structures
 */

#define SOL_TYPE_SINGLE 			16
#define SOL_TYPE_NARROW_FLOAT		34
#define SOL_TYPE_NARROW_INT			50
#define SOL_STATUS_SOL_COMPUTED		0

struct Send_data
{
	uint8_t len;
    uint8_t buffer[256];
};

struct Utc
{
	Timestamps ts;
	std::tm tm;
	std::uint64_t utc_usec;
	bool utc_valid;
};


struct ChecksumComputer
{
    std::uint8_t checksum_a = 0;
    std::uint8_t checksum_b = 0;

    void add(std::uint8_t byte);
    void add(const std::uint8_t* data, unsigned len);
};

class MessageReceiver
{
    // Suspicious invalid values
    static constexpr std::uint8_t InvalidClassValues[] = { 0x00, 0xFF };

    enum class State
    {
        SyncChar1,
        SyncChar2,
        Class,
        ID,
        Length1,
        Length2,
        Payload,
        ChecksumA,
        ChecksumB
    } state = State::SyncChar1;

    enum class BOX_State
	{
		FixHead1,
		FixHead2,
		DATA,
		CheckSum
	} box_state = BOX_State::FixHead1;
//    enum class RX_state
//    {
//    	RX_START_FIX1,
//    	RX_START_FIX2,
//		RX_START_LOCK,
//    	RX_MSG_DATA,
//    	RX_MSG_CS
//    } rx_state = RX_state::RX_START_FIX1;

    unsigned payload_buffer_len;
    std::uint8_t* const payload_buffer;
    Timestamps sync_char_ts;
    std::uint16_t payload_len_expected = 0;
    std::uint16_t payload_len_received = 0;
    std::uint8_t cls = 0;
    std::uint8_t id = 0;
//    std::uint8_t checksum_a = 0;
//    std::uint8_t checksum_b = 0;
    std::uint16_t checksum = 0;

    std::uint8_t* const msg_payload_buf;
    std::uint8_t* msg_total_buf;
    uint16_t rx_total_index = 0;
    uint16_t rx_parse_index = 0;
    uint8_t msg_head_len = 0;
    uint16_t msg_id = 0;
    uint32_t msg_crc = 0;

public:
    MessageReceiver(std::uint8_t* const arg_payload_buffer, unsigned arg_payload_buffer_length, uint8_t* const arg_total_buffer)
        : payload_buffer_len(arg_payload_buffer_length)
        , payload_buffer(arg_payload_buffer)
		,msg_payload_buf(arg_payload_buffer)
		, msg_total_buf(arg_total_buffer)
    { }

    bool nextByte(const Timestamps& ts, std::uint8_t byte);

    unsigned getReadLenHint() const;
    Send_data make_data_frame() const;
    void reset();
};

class IPlatform
{
public:
    virtual ~IPlatform() { }
    virtual void portWrite(const std::uint8_t* data, unsigned len) = 0;
    virtual unsigned portRead(std::uint8_t* out_data, unsigned max_len, unsigned timeout_ms) = 0;
    virtual void portSetBaudRate(unsigned new_baudrate) = 0;
    virtual std::uint64_t getMonotonicUSec() const = 0;
    virtual std::uint64_t getRealUSec() const = 0;
};

class IOManager
{
    static constexpr unsigned PayloadBufferSize = 1024;
    static constexpr unsigned DefaultAckTimeoutMs = 300;
    static constexpr unsigned ValidBaudRates[] = { 9600, 115200, 57600, 38400, 19200, 4800 };
    static constexpr unsigned TargetBaudRate = 115200;

    IPlatform& platform_;
    RxMessage last_received_msg_;
    Send_data last_card_msg;
    std::uint8_t payload_buffer_[PayloadBufferSize];
    uint8_t _Msg_Total_Buf[PayloadBufferSize];
    MessageReceiver rx_ = MessageReceiver(payload_buffer_, PayloadBufferSize, _Msg_Total_Buf);

    void handleReceivedMessage(const RxMessage& raw_msg);
    void handle_card_msg(const Send_data &msg);
public:
    IOManager(IPlatform& arg_platform)
        : platform_(arg_platform)
    { }

    bool configure(os::watchdog::Timer& wdt);

    void spin(unsigned timeout_ms);

    template <typename MessageStruct>
    MessageStruct* allocateMessage()
    {
        static_assert(sizeof(MessageStruct) <= PayloadBufferSize, "TX message is too long");
        std::fill_n(payload_buffer_, PayloadBufferSize, 0);
        auto ptr = reinterpret_cast<MessageStruct*>(payload_buffer_);
        *ptr = MessageStruct();
        return ptr;
    }

    void send_direct(const uint8_t* msg, uint8_t len);
    void send(const Message& msg);
    bool sendAndWaitAck(const Message& msg, unsigned ack_timeout_ms = DefaultAckTimeoutMs);

    template <typename MessageStruct>
    std::pair<const MessageStruct*, std::uint16_t> pollWithLength(unsigned timeout_ms = DefaultAckTimeoutMs)
    {
        const auto deadline = platform_.getMonotonicUSec() + timeout_ms * 1000ULL;

        auto msg = Message();
        msg.cls = MessageStruct::Class;
        msg.id  = MessageStruct::ID;
        send(msg);

        last_received_msg_ = RxMessage();

        while (platform_.getMonotonicUSec() < deadline)
        {
            spin(0);
            if (auto msg = last_received_msg_.tryCastTo<MessageStruct>())
            {
                return {msg, last_received_msg_.len};
            }
        }
        return {nullptr, 0};
    }

    template <typename MessageStruct>
    const MessageStruct* poll(unsigned timeout_ms = DefaultAckTimeoutMs)
    {
        return pollWithLength<MessageStruct>(timeout_ms).first;
    }

    std::uint64_t getMonotonicUSec() const { return platform_.getMonotonicUSec(); }

    std::function<void (const Send_data&)> on_message;
};

/*
 * Driver core
 */
struct Config
{
    enum class DynamicModel : std::uint8_t
    {
        Automotive,
        Sea,
        Airborne
    };

    static constexpr std::uint8_t NumDynamicModels = 3; ///< Please maintain this carefully!

    float fix_rate_hz = 10;
    float aux_rate_hz = 1;

    DynamicModel dynamic_model = DynamicModel::Airborne;
};

class Driver
{
    IOManager io_;
    Config cfg_;
    std::uint64_t configured_at_mono_usec_ = 0;

    Send_data _data = Send_data();
    Utc utc_ = Utc();


    struct UbloxProtocolVersion
    {
        std::uint8_t major = 0;
        std::uint8_t minor = 0;

        bool operator>=(const UbloxProtocolVersion& r) const
        {
            return (major * 1000U + minor) >= (r.major * 1000U + r.minor);
        }

        bool operator<=(const UbloxProtocolVersion& r) const { return r >= *this; }
    } protocol_version_;

    void HandleReceivedMessage(const Send_data& msg);
    void Handle_card_msg(const Send_data &msg);

    struct OnlineMessageInfo
	{
		std::uint8_t cls = 0;
		std::uint8_t id = 0;
		float freq = 0;
		std::uint8_t count = 0;
	};

    static constexpr unsigned CaptureMessageNumMax = 10;
    struct OnlineMessageInfo onlineMessageInfoArray_[CaptureMessageNumMax];
    std::list<struct OnlineMessageInfo> onlineMessageInfoList;
    std::uint8_t onlineMessageNum = 0;
    void onlineMessageCaptureSpinOnce();

public:
    Driver(IPlatform& arg_platform)
        : io_(arg_platform)
    { }

    bool configure(os::watchdog::Timer& wdt);

    void spin(unsigned timeout_ms);

    std::function<void (const Send_data&)> on_fix;
    std::function<void (const Utc&)> on_utc_update;

    const Send_data& getFix() const { return _data; }
    const Utc& getUtc() const { return utc_; }

    bool areRatesValid() const;
    void printUbloxBasicInfo();
};

}
