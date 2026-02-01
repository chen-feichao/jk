#include "sbus.hpp"
#include <uavcan/uavcan.hpp>
#include <ch.hpp>
#include <hal.h>
#include <zubax_chibios/os.hpp>
#include <unistd.h>
#include <cstring>
#include "node.hpp"
#include "../UA_UAVCAN/dsdl/generated/ua/RcChannelsOverride.hpp"
#include <ctime>
#include <uavcan/equipment/range_sensor/Measurement.hpp>
#include "../../UA_UAVCAN/config.h"
#include <uavcan/protocol/debug/KeyValue.hpp>
#include <zubax_chibios/util/helpers.hpp>

namespace sbus
{

namespace
{
SerialDriver* const serial_port3 = &SD3;//left  bottom
SerialDriver* const serial_port4 = &SD4;//right bottom
SerialDriver* const serial_port5 = &SD5;//left  top
SerialDriver* const serial_port6 = &SD6;//right top

os::config::Param<unsigned> param_sbus_hgt_prio("sbus.prio-uart5",
                                                16,
                                                uavcan::TransferPriority::NumericallyMin,
                                                uavcan::TransferPriority::NumericallyMax);

os::config::Param<unsigned> param_sbus_uart_set("sbus_uart_set",2,0,3);//3、4、5、6


class Platform_uart : public IPlatform
{
    SerialDriver* _serial_port;

public:
    Platform_uart(SerialDriver* serial_port) : _serial_port(serial_port) {}

    void portWrite(const std::uint8_t* data, unsigned len) override
    {
        sdWrite(_serial_port, data, len);
    }

    unsigned portRead(std::uint8_t* out_data, unsigned max_len, unsigned timeout_ms) override
    {
        return sdReadTimeout(_serial_port, out_data, max_len, MS2ST(timeout_ms));
    }

    void portSetBaudRate(unsigned new_baudrate) override
    {
        static SerialConfig serial_cfg;
        serial_cfg = SerialConfig();
        serial_cfg.speed = new_baudrate;
        serial_cfg.cr1 = USART_CR1_M;//9
      //  serial_cfg.cr1 &= ~USART_CR1_M; // 8

        serial_cfg.cr2 = USART_CR2_STOP2_BITS;
        serial_cfg.cr1 |= USART_CR1_PCE; // Enable parity check
        serial_cfg.cr1 |= USART_CR1_PS;  // Set to even parity

        sdStop(_serial_port);
        sdStart(_serial_port, &serial_cfg);

    }

    std::uint64_t getMonotonicUSec() const override
    {
        return uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
    }

    std::uint64_t getRealUSec() const override
    {
        return uavcan_stm32::SystemClock::instance().getUtc().toUSec();
    }
};

class GnssThread : public chibios_rt::BaseStaticThread<3000>
{
    bool keep_going_ = true;
    mutable os::watchdog::Timer watchdog_;

    mutable Platform_uart platform_uart3 = Platform_uart(serial_port3);
    mutable Driver driver_uart3 = Driver(platform_uart3);

    mutable Platform_uart platform_uart4 = Platform_uart(serial_port4);
    mutable Driver driver_uart4 = Driver(platform_uart4);

    mutable Platform_uart platform_uart5 = Platform_uart(serial_port5);
    mutable Driver driver_uart5 = Driver(platform_uart5);

    mutable Platform_uart platform_uart6 = Platform_uart(serial_port6);
    mutable Driver driver_uart6 = Driver(platform_uart6);

    std::array<Driver*, 4> driver_uart = {&driver_uart3, &driver_uart4, &driver_uart5, &driver_uart6};
    std::array<Platform_uart*, 4> platform_uart = {&platform_uart3, &platform_uart4, &platform_uart5, &platform_uart6};

    bool shouldKeepGoing() const
    {
        return keep_going_ && !os::isRebootRequested();
    }

    void pauseOneSec() const
    {
        watchdog_.reset();
        ::usleep(500000);
        watchdog_.reset();
        ::usleep(500000);
        watchdog_.reset();
    }

    void tryInit() const
    {
    	uint8_t uart_num = param_sbus_uart_set.get();
       	std::array<const char*, 4> uart_names = {"uart3","uart4", "uart5", "uart6"};

       	platform_uart[uart_num]->portSetBaudRate(100000);
		while (shouldKeepGoing() && (!driver_uart[uart_num]->configure()))
		{
			os::lowsyslog("%s init failed\n", uart_names[uart_num]);
			pauseOneSec();
		}
		os::lowsyslog("%s init success\n", uart_names[uart_num]);
    }

    void tryRun() const
    {
    	uint8_t uart_num = param_sbus_uart_set.get();
        do
        {
            watchdog_.reset();
            driver_uart[uart_num]->spin(100);
        }
        while (shouldKeepGoing());
    }

    void publish_RcChannelsOverride_msg(const RcChannelsOverride& oa) const
    {
        ua::RcChannelsOverride msg;
        for (uint8_t i = 0; i < 18; ++i)
        {
            msg.values[i] = oa.values[i];
        }

        node::Lock locker;
        static uavcan::Publisher<ua::RcChannelsOverride> pub(node::getNode());
        EXECUTE_ONCE_NON_THREAD_SAFE
        {
            pub.setPriority(param_sbus_hgt_prio.get());
        }
        (void)pub.broadcast(msg);
    }

public:
    virtual ~GnssThread() {}

    void main() override
    {
        watchdog_.startMSec(1000);
        setName("sbus");

        pauseOneSec();
        node::markComponentInitialized(node::ComponentID::Gnss);

        while (shouldKeepGoing())
        {
            os::lowsyslog("sbus start\n");
            pauseOneSec();
            tryInit();
            tryRun();
            node::setComponentHealth(node::ComponentID::Gnss, uavcan::protocol::NodeStatus::HEALTH_ERROR);
        }

        while (true)
        {
            pauseOneSec();
        }
    }

    void stop() override
    {
        keep_going_ = false;
    }

    void printUbloxInfo()
    {

    }
} sbus_thread;

}

void init()
{
    (void)sbus_thread.start(HIGHPRIO - 4);
}

void stop()
{
    sbus_thread.stop();
}

void printUbloxInfo()
{
    return sbus_thread.printUbloxInfo();
}

bool MessageReceiver::nextByte(std::uint8_t byte)
{
	bool ret_value = false;
	//os::lowsyslog("  %x\n",byte);
	switch(_rx_state)
	{
		case RX_State::FixHead:
		{
			//os::lowsyslog("HEAD: %x\n ",byte);
			if (byte == 0x0f)
			{
				payload_buffer[0] = byte;
				//os::lowsyslog("%x\n ",byte);
				rx_len_data = 1;
				_rx_state = RX_State::DATA;
			}
			break;
		}
		case RX_State::DATA:
		{
			//os::lowsyslog("DATA[%d]= %d\n ",rx_len_data,byte);
			payload_buffer[rx_len_data] = byte;
		    rx_len_data++;
		    if(rx_len_data >= 23)
			{
			  _rx_state = RX_State::END1;
			}
			break;
		}
		case RX_State::END1:
		{
			payload_buffer[23] = byte;
			 _rx_state = RX_State::END2;
			break;
		}
		case RX_State::END2:
		{
			//os::lowsyslog("end %x\n ",byte);
			payload_buffer[24] = byte;
			rx_len_data = 0;
			ret_value = true;
			 _rx_state = RX_State::FixHead;
			break;
		}
	}
	return ret_value;
}

float constrain(float value, float min_value, float max_value)
{
  if (value < min_value)
  return  min_value;
  else if (value > max_value)
  return max_value;
  else
  return value;
}

float deadzone(float value, float dz) {
    float x = constrain(value,-1.0f,1.0f);
    float dzc = constrain(dz,0.0f,0.99f);

    float out = (x - copysignf(1.0f, x) * dzc) / (1.0f - dzc);
    return out * (fabsf(x) > dzc);
};

uint16_t constraint_uint16_t(uint16_t val, uint16_t max, uint16_t min)
{
  if (val > max)
  {
    val = 2000;
  }
  if (val < min)
  {
    val = 1000;
  }
  return val;
}

RcChannelsOverride MessageReceiver::make_SBUS_frame() const
{
    RcChannelsOverride rc_data;
    uint8_t byteindex = 1;
    uint8_t offset = 0;
    uint16_t rc_values[18]={};

    for (int i = 0; i < 16; ++i)
    {
        uint16_t value = ((payload_buffer[byteindex + 2] << 16) | (payload_buffer[byteindex + 1] << 8) | payload_buffer[byteindex]) >> offset;
        value &= 0x07FF;

        rc_values[i]= (uint16_t)((value * SBUS_SCALE_FACTOR) + SBUS_SCALE_OFFSET + 0.5f);

        if(rc_values[i]>=980)//940+ when lose control
        {
            rc_data.values[i]= (deadzone((float)rc_values[i]/500.0-3.0, 50.0/1000.0*0.99)+1)*500+1000;

			if(i<4)
			{
			  rc_data.values[i] = constraint_uint16_t(rc_data.values[i], 1900, 1100);
			}
			else rc_data.values[i] = constraint_uint16_t(rc_data.values[i], 1850, 1150);
        }
        else rc_data.values[i] = 900;

        /* update byteindex and offset for next data*/
        offset += 11;
        byteindex += offset / 8;
        offset %= 8;
    }

    return rc_data;
}

void publish_RcChannelsOverride(const RcChannelsOverride& oa)
{
/*
uint64_t timestamp_last_signal;
uint8_t channel_count;
uint32_t rssi;
bool rc_lost;
uint8_t input_source;
uint16_t values[18];
*/
	ua::RcChannelsOverride msg;
	msg.timestamp_last_signal = 0;
	msg.channel_count = 16;
    msg.rssi = 0;
    msg.rc_lost = false;
    msg.input_source = ua::RcChannelsOverride::RC_INPUT_SOURCE_UAT_SBUS;
    for(uint8_t i=0; i< msg.channel_count;++i)
    {
    	msg.values[i] = oa.values[i];
    }

	node::Lock locker;
	static uavcan::Publisher<ua::RcChannelsOverride> pub(node::getNode());
	EXECUTE_ONCE_NON_THREAD_SAFE
	{
		pub.setPriority(param_sbus_hgt_prio.get());
	}
	(void)pub.broadcast(msg);
}

void IOManager::spin(unsigned timeout_ms)
{
	const auto deadline = platform_.getMonotonicUSec() + timeout_ms * 1000ULL;
	do
	{
		constexpr unsigned ReadTimeoutMs = 100;
		constexpr unsigned BufferSize = 128;
		std::uint8_t buffer[BufferSize];
		Timestamps read_ts;
		uint16_t bytes_read = platform_.portRead(buffer, BufferSize, ReadTimeoutMs);
		read_ts.real_usec = platform_.getRealUSec();
		read_ts.mono_usec = platform_.getMonotonicUSec();
		const std::uint8_t* byte_ptr = buffer;
		while (bytes_read --> 0)
		{
			if (rx_.nextByte(*byte_ptr++))
			{
				last_received_msg = rx_.make_SBUS_frame();
				publish_RcChannelsOverride(last_received_msg);
			}
		}
	}
	while (platform_.getMonotonicUSec() < deadline);
}

bool Driver::configure()
{
    return true;
}

void Driver::spin(unsigned timeout_ms)
{
    io_.spin(timeout_ms);
}

}
