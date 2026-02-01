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

/// Provided by linker
const extern std::uint8_t DeviceSignatureStorage[];

namespace board
{

os::watchdog::Timer init(unsigned wdt_timeout_ms)
{
    /*
     * OS
     */
    halInit();
    chSysInit();
    sdStart(&STDOUT_SD, nullptr);

    /*
     * Watchdog
     */
    os::watchdog::init();
    os::watchdog::Timer wdt;
    wdt.startMSec(wdt_timeout_ms);

    /*
     * Version check
     */
    const auto hw_ver = detectHardwareVersion();

    /*
    if (hw_ver.major != 2)
    {
        chibios_rt::System::halt("BAD HW");
    }

    if (hw_ver.minor != 2)
    {
        chibios_rt::System::halt("BAD HW");
    }
    */

    /*
     * Hardware
     */
    palWritePad(GPIO_PORT_LED_TOP_BLINK, GPIO_PIN_LED_TOP_BLINK, false);
    palWritePad(GPIO_PORT_LED_BOT_BLINK, GPIO_PIN_LED_BOT_BLINK, false);

    palWritePad(GPIO_PORT_POWERBOARD_EN, GPIO_PIN_POWERBOARD_EN, true);
    palWritePad(GPIO_PORT_NX_REVOVER, GPIO_PIN_NX_REVOVER, true);	//set recover pin = 1

    palWritePad(GPIO_PORT_HUB_RESET, GPIO_PIN_HUB_RESET, true);

    palWritePad(GPIOB, 15, false);
    palWritePad(GPIOB, 14, false);
    palWritePad(GPIOC, 1, true);

    setCANLed(0, false);        // Default state
    setCANLed(1, false);

    // CAN removed to save flash space
    /*
    {
        os::CriticalSectionLocker locker;

        RCC->APB1ENR  |=  RCC_APB1ENR_CAN1EN;           // CAN1
        RCC->APB1RSTR |=  RCC_APB1RSTR_CAN1RST;
        RCC->APB1RSTR &= ~RCC_APB1RSTR_CAN1RST;
        // CAN2 is not used
    }
    */

    /*
     * Prompt
     */
    os::lowsyslog("========================================\n");
    os::lowsyslog("%s Bootloader %d.%d\n", PRODUCT_NAME_STRING, BL_VERSION_MAJOR, BL_VERSION_MINOR);
    os::lowsyslog("Hardware: v%d.%d\n", hw_ver.major, hw_ver.minor);
    os::lowsyslog("Git Hash: %08X\n", GIT_HASH);
    os::lowsyslog("Reset: %s\n", watchdogTriggeredLastReset() ? "WDTRESET" : "OK");
    os::lowsyslog("Flash: %u B\n", getFlashSize());
    os::lowsyslog("========================================\n");

    return wdt;
}

void setCANLed(unsigned iface_index, bool state)
{
	(void)iface_index;
	(void)state;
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
}

void setStatusLed(bool state)
{
	state = !state ;
//    palWritePad(GPIO_PORT_LED_STATUS, GPIO_PIN_LED_STATUS, state);
}

void restart()
{
    NVIC_SystemReset();

    for (;;) { }    // No return
}

void bootApplication()
{
    // Loading and validating the application entry point
    const unsigned stacktop   = *reinterpret_cast<unsigned*>(FLASH_BASE + APPLICATION_OFFSET);
    const unsigned entrypoint = *reinterpret_cast<unsigned*>(FLASH_BASE + APPLICATION_OFFSET + 4);

    if ((stacktop <= SRAM_BASE) ||
        (stacktop > (SRAM_BASE + 1024 * 1024)))
    {
        chibios_rt::System::halt("STACKTOP");
    }

    if ((entrypoint < (FLASH_BASE + APPLICATION_OFFSET)) ||
        (entrypoint >= (FLASH_BASE + getFlashSize())))
    {
        chibios_rt::System::halt("ENTRYPOINT");
    }

    // We cordially extend our thanks to David Sidrane and Ben Dyer, whose ideas have somewhat inspired this thing.
    asm volatile("cpsid i");

    // Deinit all peripherals that may have been used
    // It is crucial to disable ALL peripherals, else a spurious interrupt will crash the application
    //RCC->APB1RSTR |= RCC_APB1RSTR_CAN1RST | RCC_APB1RSTR_USART3RST | RCC_APB1RSTR_USBRST;

    // Kill the sys tick
    SysTick->CTRL = 0;

    // Update the vector table location
    asm volatile("dsb");
    asm volatile("isb");
    SCB->VTOR = FLASH_BASE + APPLICATION_OFFSET;
    asm volatile("dsb");

    // Let's roll!
    asm volatile("msr msp, %[stacktop]          \n"
                 "bx       %[entrypoint]        \n"
                 :: [stacktop] "r"(stacktop), [entrypoint] "r"(entrypoint):);

    for (;;) { }        // Noreturn
}

UniqueID readUniqueID()
{
    UniqueID out_bytes;
    std::memcpy(out_bytes.data(), reinterpret_cast<const void*>(0x1FFF7A10), std::tuple_size<UniqueID>::value);
    return out_bytes;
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

} // namespace board


namespace os
{

void applicationHaltHook()
{
    // Panic indication
    board::setStatusLed(true);
    board::setCANLed(0, true);
    board::setCANLed(1, true);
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
     * Enabling the CAN controllers, then configuring GPIO functions for CAN_TX.
     * Order matters, otherwise the CAN_TX pins will twitch, disturbing the CAN bus.
     * This is why we can't perform this initialization using ChibiOS GPIO configuration.
     *
     * NOTE: Check this - the problem may only appear when CAN pin remapping is used,
     *       because ChibiOS initializes AFIO after GPIO.
     */
    RCC->APB1ENR |= RCC_APB1ENR_CAN1EN;
    //palSetPadMode(GPIOB, 9, PAL_MODE_STM32_ALTERNATE_PUSHPULL);
}

}
