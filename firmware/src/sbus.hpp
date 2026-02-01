#ifndef SBUS_HPP_
#define SBUS_HPP_

#include <cstdint>
#include <functional>
#include <math.h>
#include <unistd.h>

namespace sbus
{
#define SBUS_FRAME_SIZE 25
#define SBUS_RANGE_MIN 200.0f
#define SBUS_RANGE_MAX 1800.0f
#define SBUS_TARGET_MIN 1000.0f
#define SBUS_TARGET_MAX 2000.0f
#define SBUS_SCALE_FACTOR ((SBUS_TARGET_MAX - SBUS_TARGET_MIN)/(SBUS_RANGE_MAX-SBUS_RANGE_MIN))//0.625f
#define SBUS_SCALE_OFFSET (int)(SBUS_TARGET_MIN - (SBUS_SCALE_FACTOR * SBUS_RANGE_MIN + 0.5f)) //874.5f
#define SBUS_FIX_HEAD                (0X0F)
#define SBUS_FIX_END                 (0X00)

struct RcChannelsOverride
{
    uint64_t timestamp_last_signal;
    uint8_t channel_count;
    uint32_t rssi;
    bool rc_lost;
    uint8_t input_source;
    uint16_t values[18];
};

struct Timestamps
{
    std::uint64_t mono_usec = 0;
    std::uint64_t real_usec = 0;
};

struct RxMessage
{
    std::uint8_t cls = 0;
    std::uint8_t id = 0;
    const std::uint8_t* payload = nullptr;
    std::uint16_t len = 0;

    template <typename MessageStruct>
    const MessageStruct* tryCastTo() const
    {
        if (cls == MessageStruct::Class && id == MessageStruct::ID)
        {
            return reinterpret_cast<const MessageStruct*>(payload);
        }
        return nullptr;
    }
};

class MessageReceiver
{
    enum class State
    {
        SyncChar1,
        SyncChar2,
        ID,
        Payload,
        Checksum,
        EndChar
    } state = State::SyncChar1;

    enum RX_State
    {
    	FixHead,
    	DATA,
    	END1,
		END2
    } _rx_state = RX_State::FixHead;

    const unsigned payload_buffer_len;
    std::uint16_t payload_len_received = 0;
    std::uint16_t payload_len_expected = 0;
    std::uint8_t cls = 0;
    std::uint8_t id = 0;
    std::uint8_t* const payload_buffer;
    std::uint8_t checksum = 0;
    uint8_t rx_len_data = 0;

public:
    MessageReceiver(std::uint8_t* const arg_payload_buffer, unsigned arg_payload_buffer_length)
        : payload_buffer_len(arg_payload_buffer_length)
        , payload_buffer(arg_payload_buffer)
    { }

    bool nextByte(std::uint8_t byte);

    RxMessage getReceivedMessage() const;
    RcChannelsOverride make_SBUS_frame() const;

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

    IPlatform& platform_;
    RcChannelsOverride last_received_msg;
    std::uint8_t payload_buffer_[PayloadBufferSize];
    MessageReceiver rx_;

    void handle_sbus_msg(const RcChannelsOverride &msg);

public:
    IOManager(IPlatform& arg_platform)
        : platform_(arg_platform)
        , rx_(payload_buffer_, PayloadBufferSize)
    { }

    bool configure();
    void spin(unsigned timeout_ms);

    std::function<void (const RcChannelsOverride&)> on_message;
};

class Driver
{
    IOManager io_;
    RcChannelsOverride rc_;

public:
    Driver(IPlatform& arg_platform)
        : io_(arg_platform)
    { }

    bool configure();
    void spin(unsigned timeout_ms);
};

void init();
void stop();

}

#endif
