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

#include <ch.hpp>
#include <hal.h>
#include <unistd.h>
#include <cstdlib>
#include <cassert>
#include <utility>
#include <zubax_chibios/os.hpp>
#include <zubax_chibios/platform/stm32/flash_writer.hpp>
#include <zubax_chibios/bootloader/bootloader.hpp>
#include "bootloader_app_interface.hpp"
#include "board/board.hpp"
#include "board/app_storage_backend.hpp"
//#include "board/usb_cdc_acm.hpp"
// UAVCAN removed to save flash space
//#include "uavcan.hpp"
#include "cli.hpp"

namespace app
{
namespace
{
/**
 * This watchdog timeout will be applied to the bootloader itself, and also to the application boot process.
 * In other words, the application will have to reset the watchdog in this time after boot.
 * 
 * Note: Increased to 60 seconds to allow for slow Flash erase operations during firmware updates.
 */
constexpr unsigned WatchdogTimeoutMSec = 60000;


static inline std::pair<unsigned, unsigned> bootloaderStateToLEDOnOffDurationMSec(os::bootloader::State state)
{
    switch (state)
    {
    case os::bootloader::State::NoAppToBoot:
    {
        return {50, 50};
    }
    case os::bootloader::State::BootCancelled:
    {
        return {50, 950};
    }
    case os::bootloader::State::AppUpgradeInProgress:
    {
        return {500, 500};
    }
    case os::bootloader::State::BootDelay:
    case os::bootloader::State::ReadyToBoot:
    {
        return {0, 0};
    }
    }
    assert(false);
    return {0, 0};
}

}
}


int main()
{
    /*
     * Initialization
     */
    auto wdt = board::init(app::WatchdogTimeoutMSec);

    wdt.reset();
//    board::usb_cdc_acm::init();
    wdt.reset();

    chibios_rt::BaseThread::setPriority(LOWPRIO);
    /*
     * Bootloader logic initialization
     */
    board::AppStorageBackend backend;

    const ::systime_t bootloader_init_started_at = chVTGetSystemTimeX();

    // This class is large, do not allocate it on the stack
    static os::bootloader::Bootloader bl(backend, board::getFlashSize());

    os::lowsyslog("Bootloader: Inited in %u ms\n", unsigned(ST2MS(chVTTimeElapsedSinceX(bootloader_init_started_at))));

    cli::init(bl);
    os::lowsyslog("Bootloader Ver:26-1-9.1\n");
    /*
     * UAVCAN support removed to save flash space.
     * Use serial port (download/download2 commands) for firmware updates.
     */

    /*
     * Main loop
     */
    while (!os::isRebootRequested())
    {
        wdt.reset();

        const auto bl_state = bl.getState();
        if (bl_state == os::bootloader::State::ReadyToBoot)
        {
            break;
        }

        board::setStatusLed(true);      // Always on
        const auto duration = app::bootloaderStateToLEDOnOffDurationMSec(bl_state);
        if (duration.first == 0 && duration.second == 0)
        {
            chThdSleepMilliseconds(100);
        }
        else
        {
            board::setCANLed(1, true);                  // Using CAN2 LED for state indication purposes
            chThdSleepMilliseconds(duration.first);
            board::setCANLed(1, false);
            chThdSleepMilliseconds(duration.second);
        }
    }

    if (os::isRebootRequested())
    {
        os::lowsyslog("\nREBOOTING\n");
        chThdSleepMilliseconds(500);       // Providing some time for other components to react
        board::restart();
    }

    /*
     * Starting the application
     */
    os::lowsyslog("\nBOOTING\n");
    os::requestReboot();         // Notifying other components that we're going down
    chThdSleepMilliseconds(500); // Providing some time for other components to react

    // UAVCAN removed - no CAN bus parameters to write
    // Application will use default or stored configuration

    wdt.reset();                 // The final reset, the application will have time to boot and init until next timeout
    board::bootApplication();

    return 0;
}


#define MATCH_GCC_VERSION(major, minor, patch)  \
    ((__GNUC__ == (major)) && (__GNUC_MINOR__ == (minor)) && (__GNUC_PATCHLEVEL__ == (patch)))

// 更宽松的版本检查，支持GCC 7.x系列
#if !defined(__GNUC__) || __GNUC__ < 7 || (__GNUC__ == 7 && __GNUC_MINOR__ < 2)
# error "This compiler is not supported. Required: GCC 7.2 or later"
#endif
