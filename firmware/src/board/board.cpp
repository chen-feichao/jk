/*
 * Copyright (C) 2014-2015  Zubax Robotics  <info@zubax.com>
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

#include "board.hpp"
#include <cstring>
#include <ch.hpp>
#include <hal.h>
#include <unistd.h>
#include <zubax_chibios/platform/stm32/flash_writer.hpp>
#include <zubax_chibios/platform/stm32/config_storage.hpp>

#if CORTEX_VTOR_INIT == 0
# error CORTEX_VTOR_INIT
#endif

/**
 * GPIO config for ChibiOS PAL driver
 */
const ::PALConfig pal_default_config =
{
  {VAL_GPIOA_MODER, VAL_GPIOA_OTYPER, VAL_GPIOA_OSPEEDR, VAL_GPIOA_PUPDR, VAL_GPIOA_ODR, VAL_GPIOA_AFRL, VAL_GPIOA_AFRH},
  {VAL_GPIOB_MODER, VAL_GPIOB_OTYPER, VAL_GPIOB_OSPEEDR, VAL_GPIOB_PUPDR, VAL_GPIOB_ODR, VAL_GPIOB_AFRL, VAL_GPIOB_AFRH},
  {VAL_GPIOC_MODER, VAL_GPIOC_OTYPER, VAL_GPIOC_OSPEEDR, VAL_GPIOC_PUPDR, VAL_GPIOC_ODR, VAL_GPIOC_AFRL, VAL_GPIOC_AFRH},
  {VAL_GPIOD_MODER, VAL_GPIOD_OTYPER, VAL_GPIOD_OSPEEDR, VAL_GPIOD_PUPDR, VAL_GPIOD_ODR, VAL_GPIOD_AFRL, VAL_GPIOD_AFRH},
  {VAL_GPIOE_MODER, VAL_GPIOE_OTYPER, VAL_GPIOE_OSPEEDR, VAL_GPIOE_PUPDR, VAL_GPIOE_ODR, VAL_GPIOE_AFRL, VAL_GPIOE_AFRH},
  {VAL_GPIOF_MODER, VAL_GPIOF_OTYPER, VAL_GPIOF_OSPEEDR, VAL_GPIOF_PUPDR, VAL_GPIOF_ODR, VAL_GPIOF_AFRL, VAL_GPIOF_AFRH},
  {VAL_GPIOG_MODER, VAL_GPIOG_OTYPER, VAL_GPIOG_OSPEEDR, VAL_GPIOG_PUPDR, VAL_GPIOG_ODR, VAL_GPIOG_AFRL, VAL_GPIOG_AFRH},
  {VAL_GPIOH_MODER, VAL_GPIOH_OTYPER, VAL_GPIOH_OSPEEDR, VAL_GPIOH_PUPDR, VAL_GPIOH_ODR, VAL_GPIOH_AFRL, VAL_GPIOH_AFRH},
  {VAL_GPIOI_MODER, VAL_GPIOI_OTYPER, VAL_GPIOI_OSPEEDR, VAL_GPIOI_PUPDR, VAL_GPIOI_ODR, VAL_GPIOI_AFRL, VAL_GPIOI_AFRH}
};

static thread_t *extWait_Publish_Thread = NULL;
static uint16_t signal_count_1ms = 0;
static uint16_t trigger_count_1ms = 0;
static uint16_t count_1s = 0;
uint16_t blink_freq = 1;
static void timer_callback(GPTDriver *gptp)
{
	(void)gptp;
	chSysLockFromISR();
	//blink led
	uint16_t cal_blink_count = blink_freq * 500;
	uint16_t count_state_off = cal_blink_count -  30;
	if((signal_count_1ms ++) > cal_blink_count)
	{
		signal_count_1ms = 0;
	}
    palWritePad(GPIO_PORT_LED_TOP_BLINK, GPIO_PIN_LED_TOP_BLINK, (signal_count_1ms > count_state_off));
    palWritePad(GPIO_PORT_LED_BOT_BLINK, GPIO_PIN_LED_BOT_BLINK, (signal_count_1ms > count_state_off));

    //sync to nx
	trigger_count_1ms ++;
	if((trigger_count_1ms) >= 50)	//20hz
	{
    	trigger_count_1ms = 0;
	}

	palWritePad(GPIO_PORT_TRIGGER, GPIO_PIN_TRIGGER, (trigger_count_1ms > 40));

	//publish signal
	if(((count_1s ++)%1000) == 0)	//1HZ
	{
		if(extWait_Publish_Thread != NULL)
		{
			chEvtSignalI(extWait_Publish_Thread, board::EVT_MASK_TIMER_1S);
		}
	}
	chSysUnlockFromISR();
}

static GPTConfig gpt9cfg =
{
    200000,                    /* timer clock.*/
	timer_callback,
	0,
	0
};

/// Provided by linker
const extern std::uint8_t DeviceSignatureStorage[];

namespace board
{
/**
 * SPI is clocked from PCLK1 which is clocked at 36 MHz.
 */
static const I2CConfig I2CCfg =
{
    OPMODE_I2C,
	100000,
	STD_DUTY_CYCLE,
};

// This can't be constexpr because of reinterpret_cast<>
static void* const ConfigStorageAddress = reinterpret_cast<void*>(0x08000000 + (896 * 1024));
constexpr unsigned ConfigStorageSize = 128* 1024;

eventmask_t extWait_Timer_Publish(uint8_t event_mask,systime_t time)
{
	if (extWait_Publish_Thread == NULL)
	{
		extWait_Publish_Thread = chThdGetSelfX();
	}
	return chEvtWaitOneTimeout(event_mask, time);
}


static const PWMConfig pwm12cfg = {
  1000000,                                   /* 100kHz PWM clock frequency.  */
  40,                                      /* PWM period is 40 cycles.    */
  NULL,
  {
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},       /* PB14 */
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},       /* PB15 */
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL}
  },
  /* HW dependent part.*/
  0,
  0,
  0
};

static const PWMConfig pwm3cfg = {
  1000000,                                   /* 100kHz PWM clock frequency.  */
  40,                                      /* PWM period is 40 cycles.    */
  NULL,
  {
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},   /* PB5 */
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},   /* PB0 */
   {PWM_OUTPUT_ACTIVE_HIGH, NULL}    /* PB1 */
  },
  /* HW dependent part.*/
  0,  //cr2
  0,  //bdtr
  0   //dier
};

static const PWMConfig pwm14cfg = {
  1000000,                                   /* 100kHz PWM clock frequency.  */
  40,                                      /* PWM period is 40 cycles.    */
  NULL,
  {
   {PWM_OUTPUT_ACTIVE_HIGH, NULL},
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL},
   {PWM_OUTPUT_DISABLED, NULL},
  },
  /* HW dependent part.*/
  0,  //cr2
  0,  //bdtr
  0   //dier
};

os::watchdog::Timer init(unsigned wdt_timeout_ms)
{
    /*
     * OS
     *
     * GPIO ---> firmware/src/sys/board.h
     * todo: gpio_init()
     */
    halInit();
    chSysInit();
    sdStart(&STDOUT_SD, NULL);
    i2cStart(&I2CD1, &I2CCfg);
    gptStart(&GPTD9, &gpt9cfg);
    gptStartContinuous(&GPTD9, 200); // dT = 200,000 / 200 = 1,000Hz
    adcStart(&ADCD1, NULL);
    /*
     * Watchdog
     */
    os::watchdog::init();
    os::watchdog::Timer wdt;
    wdt.startMSec(wdt_timeout_ms);

    //
    palWritePad(GPIO_PORT_LED_TOP_BLINK, GPIO_PIN_LED_TOP_BLINK, false);
    palWritePad(GPIO_PORT_LED_BOT_BLINK, GPIO_PIN_LED_BOT_BLINK, false);

    palWritePad(GPIO_PORT_POWERBOARD_EN, GPIO_PIN_POWERBOARD_EN, false);
    palWritePad(GPIO_PORT_NX_REVOVER, GPIO_PIN_NX_REVOVER, true);	//set recover pin = 1

    palWritePad(GPIO_PORT_HUB_RESET, GPIO_PIN_HUB_RESET, true);

    pwmStart(&PWMD12, &pwm12cfg);
    pwmStart(&PWMD3, &pwm3cfg);
    pwmStart(&PWMD14, &pwm14cfg);
    pwmEnableChannel(&PWMD12, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, 0));	//T12C1
    pwmEnableChannel(&PWMD12, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD12, 0));	//T12C2

    pwmEnableChannel(&PWMD3, 1, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, 0));	//T3C2	PB5
    pwmEnableChannel(&PWMD3, 3, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, 0));	//T3C3	PB0
    pwmEnableChannel(&PWMD3, 2, PWM_PERCENTAGE_TO_WIDTH(&PWMD3, 0));	//T3C4	PB1
    pwmEnableChannel(&PWMD14, 0, PWM_PERCENTAGE_TO_WIDTH(&PWMD14, 0));	//T14C1 PA7

    /*
     * Version check
     */
    const auto hw_ver = detectHardwareVersion();


    /*
     * Configuration manager
     */
    static os::stm32::ConfigStorageBackend config_storage_backend(ConfigStorageAddress, ConfigStorageSize);
    const int config_init_res = os::config::init(&config_storage_backend);
    if (config_init_res < 0)
    {
        die(config_init_res);
    }

    /*
     * Prompt
     */
    os::lowsyslog(PRODUCT_NAME_STRING " %d.%d %d.%d.%08x / %d %s\n",
                  hw_ver.major, hw_ver.minor,
                  FW_VERSION_MAJOR, FW_VERSION_MINOR, GIT_HASH, config_init_res,
                  watchdogTriggeredLastReset() ? "WDTRESET" : "OK");

    return wdt;
}

__attribute__((noreturn))
void die(int error)
{
    os::lowsyslog("Fatal error %i\n", error);
    while (1)
    {
        setStatusLed(false);
        ::usleep(25000);
        setStatusLed(true);
        ::usleep(25000);
    }
}

//void setCANLed(unsigned iface_index, bool state)
//{
//    switch (iface_index)
//    {
//    case 0:
//    {
//        palWritePad(GPIO_PORT_LED_CAN1, GPIO_PIN_LED_CAN1, state);
//        break;
//    }
//    case 1:
//    {
//        palWritePad(GPIO_PORT_LED_CAN2, GPIO_PIN_LED_CAN2, state);
//        break;
//    }
//    default:
//    {
//        break;
//    }
//    }
//}

void setStatusLed(bool state)
{
	state = !state ;
//	palWritePad(GPIO_PORT_LED_STATUS, GPIO_PIN_LED_STATUS, state);
}

void restart()
{
    NVIC_SystemReset();
}

void readUniqueID(UniqueID& out_bytes)
{
    std::memcpy(out_bytes.data(), reinterpret_cast<const void*>(0x1FFF7A10), std::tuple_size<UniqueID>::value);
}

bool tryReadDeviceSignature(DeviceSignature& out_sign)
{
    std::memcpy(out_sign.data(), &DeviceSignatureStorage[0], std::tuple_size<DeviceSignature>::value);

    bool valid = false;
    for (auto x : out_sign)
    {
        if (x != 0xFF && x != 0x00)          // All 0xFF/0x00 is not a valid signature, it's empty storage
        {
            valid = true;
            break;
        }
    }

    return valid;
}

bool tryWriteDeviceSignature(const DeviceSignature& sign)
{
    {
        DeviceSignature dummy;
        if (tryReadDeviceSignature(dummy))
        {
            return false;               // Already written
        }
    }

    // Before flash can be written, the source must be aligned.
    alignas(4) std::uint8_t aligned_buffer[std::tuple_size<DeviceSignature>::value];
    std::copy(std::begin(sign), std::end(sign), std::begin(aligned_buffer));

    os::stm32::FlashWriter writer;

    return writer.write(&DeviceSignatureStorage[0], &aligned_buffer[0], sizeof(aligned_buffer));
}

HardwareVersion detectHardwareVersion()
{
    auto v = HardwareVersion();

    v.major = HW_VERSION_MAJOR;

    /*
    if (palReadPad(GPIO_PORT_HWID, GPIO_PIN_HWID_BIT0))
    {
        v.minor += 1;
    }

    if (!palReadPad(GPIO_PORT_HWID, GPIO_PIN_HWID_BIT1_INVERSE))
    {
        v.minor += 2;
    }

    if (palReadPad(GPIO_PORT_HWID, GPIO_PIN_HWID_BIT2))
    {
        v.minor += 4;
    }
    */

    return v;
}

}

/*
 * Early init from ChibiOS
 */
extern "C"
{

void __early_init(void)
{
    stm32_clock_init();
}

void boardInit(void)
{
//    uint32_t mapr = AFIO->MAPR;
//    mapr &= ~AFIO_MAPR_SWJ_CFG; // these bits are write-only
//
//    // Enable SWJ only, JTAG is not needed at all:
//    mapr |= AFIO_MAPR_SWJ_CFG_JTAGDISABLE;
//
//    AFIO->MAPR = mapr | AFIO_MAPR_CAN_REMAP_REMAP1;
    DBGMCU->CR &= ~DBGMCU_CR_TRACE_IOEN;

    /*
     * Making sure the CAN controller is disabled!
     * The bootloader may or may not leave it enabled.
     * Let paranoia begin.
     */
    RCC->APB1RSTR |=  (RCC_APB1RSTR_CAN1RST);
    RCC->APB1RSTR &= ~(RCC_APB1RSTR_CAN1RST);

    CAN1->IER = 0;                                  // Disable interrupts
    CAN1->MCR = CAN_MCR_SLEEP | CAN_MCR_RESET;      // Software reset

    NVIC_ClearPendingIRQ(CAN1_RX0_IRQn);
    NVIC_ClearPendingIRQ(CAN1_RX1_IRQn);
    NVIC_ClearPendingIRQ(CAN1_TX_IRQn);
    NVIC_ClearPendingIRQ(CAN1_SCE_IRQn);
    // End of paranoia here.

    /*
     * Enabling the CAN controllers, then configuring GPIO functions for CAN_TX.
     * Order matters, otherwise the CAN_TX pins will twitch, disturbing the CAN bus.
     * This is why we can't perform this initialization using ChibiOS GPIO configuration.
     *
     * NOTE: Check this - the problem may only appear when CAN pin remapping is used,
     *       because ChibiOS initializes AFIO after GPIO.
     */
    RCC->APB1ENR |= RCC_APB1ENR_CAN1EN;
    //palSetPadMode(GPIOB, 9, PAL_MODE_STM32_ALTERNATE_PUSHPULL);

#if UAVCAN_STM32_NUM_IFACES > 1
    RCC->APB1ENR |= RCC_APB1ENR_CAN2EN;
//    palSetPadMode(GPIOB, 13, PAL_MODE_STM32_ALTERNATE_PUSHPULL);
#endif
	palWritePad(GPIOC, 5, true);
}

}
