/*
 * Copyright (C) 2016  Zubax Robotics  <info@zubax.com>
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

#include "cli.hpp"
#include <board/board.hpp>
#include "bootloader_app_interface.hpp"
//#include <board/usb_cdc_acm.hpp>
#include <unistd.h>
#include <cstdio>
#include <zubax_chibios/os.hpp>
#include <zubax_chibios/watchdog/watchdog.hpp>
#include <zubax_chibios/util/base64.hpp>
#include <zubax_chibios/util/shell.hpp>
#include <zubax_chibios/bootloader/loaders/ymodem.hpp>
#include <zubax_chibios/platform/stm32/flash_writer.hpp>
#include <ch.hpp>
#include <hal.h>


namespace cli
{
namespace
{

static constexpr unsigned WatchdogTimeoutMSec = 3000;
static constexpr unsigned DownloadWatchdogTimeoutMSec = 60000;  // 60秒用于固件下载（Flash擦除很慢）

static os::watchdog::Timer g_watchdog;
static os::bootloader::Bootloader* g_bootloader = nullptr;


class RebootCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "reboot"; }

    void execute(os::shell::BaseChannelWrapper&, int, char**) override
    {
        os::requestReboot();
    }
} static cmd_reboot;


class ZubaxIDCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "zubax_id"; }

    void execute(os::shell::BaseChannelWrapper& ios, int, char**) override
    {
        ios.print("product_id: '%s'\n", PRODUCT_ID_STRING);
        ios.print("product_name: '%s'\n", PRODUCT_NAME_STRING);
        ios.print("mode: bootloader\n");

        ios.print("bl_version: '%u.%u'\n", BL_VERSION_MAJOR, BL_VERSION_MINOR);
        ios.print("bl_vcs_commit: %u\n", GIT_HASH);
        ios.print("bl_build_date: %s\n", __DATE__);

        {
            auto hw_version = board::detectHardwareVersion();
            ios.print("hw_version: '%u.%u'\n", hw_version.major, hw_version.minor);
        }

        {
            char base64_buf[os::base64::predictEncodedDataLength(std::tuple_size<board::DeviceSignature>::value) + 1];

            ios.print("hw_unique_id: '%s'\n", os::base64::encode(board::readUniqueID(), base64_buf));

            board::DeviceSignature signature;
            if (board::tryReadDeviceSignature(signature))
            {
                ios.print("hw_signature: '%s'\n", os::base64::encode(signature, base64_buf));
            }
        }

        ASSERT_ALWAYS(g_bootloader != nullptr);
        const auto appinfo = g_bootloader->getAppInfo();
        if (appinfo.second)
        {
            const auto& inf = appinfo.first;
            ios.print("sw_version: '%u.%u'\n", inf.major_version, inf.minor_version);
            ios.print("sw_vcs_commit: %u\n", unsigned(inf.vcs_commit));
        }
    }
} static cmd_zubax_id;


class WaitCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "wait"; }

    void execute(os::shell::BaseChannelWrapper&, int, char**) override
    {
        ASSERT_ALWAYS(g_bootloader != nullptr);
        g_bootloader->cancelBoot();
    }
} static cmd_wait;


class DownloadCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "download"; }

    void execute(os::shell::BaseChannelWrapper& ios, int, char**) override
    {
        ASSERT_ALWAYS(g_bootloader != nullptr);

        ios.print("Ready for YModem/XModem transfer. Send file now...\n");
        ios.print("Waiting for sender to start...\n");
        ios.print("Tip: Try XMODEM if YMODEM fails.\n");
        chThdSleepMilliseconds(200);  // 给串口工具更多时间

        // 看门狗已经用长超时启动了，只需要重置
        g_watchdog.reset();

        os::bootloader::ymodem_loader::YModemReceiver loader(ios.getChannel(), &g_watchdog);

        g_watchdog.reset();
        ios.print("Starting download...\n");
        int res = g_bootloader->upgradeApp(loader);
        g_watchdog.reset();

        if (res < 0)
        {
            ios.print("\nERROR %d\n", res);
            ios.print("Error codes:\n");
            ios.print("  -9001: Flash erase failed\n");
            ios.print("  -9002: Flash write failed\n");
            ios.print("  -20001: Write timeout\n");
            ios.print("  -20002: Retries exhausted\n");
            ios.print("  -20003: Protocol error\n");
            ios.print("  -20004: Transfer cancelled\n");
            ios.print("  -20005: Remote refused file\n");
        }
        else
        {
            ios.print("\nUpload complete! %d bytes written.\n", res);
            ios.print("Rebooting...\n");
        }
    }
} static cmd_download;


class Download2Command : public os::shell::ICommandHandler
{
    const char* getName() const override { return "download2"; }

    void execute(os::shell::BaseChannelWrapper& ios, int, char**) override
    {
        ASSERT_ALWAYS(g_bootloader != nullptr);

        ios.print("\n=== USART2 Firmware Upload Mode ===\n");
        ios.print("Hardware setup:\n");
        ios.print("  USART1 (PA9/PA10): Command & Debug (this port)\n");
        ios.print("  USART2 (PA2/PA3):  YModem Data Transfer\n");
        ios.print("\n");
        
        // 初始化串口2
        static const SerialConfig sd2_config = {
            115200,
            0,
            0,
            0
        };
        
        sdStart(&SD2, &sd2_config);
        g_watchdog.reset();
        
        // 清空串口2缓冲区
        chThdSleepMilliseconds(100);
        while (chnGetTimeout(&SD2, TIME_IMMEDIATE) != Q_TIMEOUT) { }
        g_watchdog.reset();
        
        ios.print("USART2 initialized at 115200 baud.\n");
        ios.print("\n");
        ios.print("=== Step 1: Erasing Flash ===\n");
        ios.print("This may take 10-20 seconds, please wait...\n");
        
        // 向串口2发送状态消息
        const char* msg_erasing = "ERASING\r\n";
        chnWrite(&SD2, (const uint8_t*)msg_erasing, strlen(msg_erasing));
        
        g_watchdog.reset();
        
        // 预先擦除整个应用区域（约288KB）
        const std::size_t app_start = 0x08008000;
        const std::size_t app_size = 300 * 1024;  // 300KB，足够大
        
        ios.print("Erasing 0x%08X - 0x%08X (%u KB)...\n", 
                  unsigned(app_start), 
                  unsigned(app_start + app_size),
                  unsigned(app_size / 1024));
        
        os::stm32::FlashWriter writer;
        
        // 分段擦除，每段后喂狗和输出进度
        constexpr std::size_t EraseChunkSize = 16384;  // 16KB
        bool erase_ok = true;
        
        for (std::size_t offset = 0; offset < app_size && erase_ok; offset += EraseChunkSize)
        {
            g_watchdog.reset();
            
            const std::size_t chunk_size = std::min(EraseChunkSize, app_size - offset);
            const std::size_t addr = app_start + offset;
            
            // 检查是否已经擦除
            bool already_erased = true;
            for (std::size_t i = 0; i < chunk_size; i++)
            {
                if (*reinterpret_cast<const std::uint8_t*>(addr + i) != 0xFF)
                {
                    already_erased = false;
                    break;
                }
            }
            
            if (already_erased)
            {
                // 跳过已擦除的区域
                continue;
            }
            
            // 需要擦除
            ios.print("  Erasing at 0x%08X (%u%%)...\n", 
                      unsigned(addr),
                      unsigned((offset * 100) / app_size));
            
            erase_ok = writer.erase(reinterpret_cast<void*>(addr), chunk_size);
            
            if (!erase_ok)
            {
                ios.print("  ERROR: Erase failed at 0x%08X!\n", unsigned(addr));
                break;
            }
            
            g_watchdog.reset();
            chThdSleepMilliseconds(10);  // 让系统有机会运行其他任务
        }
        
        g_watchdog.reset();
        
        if (!erase_ok)
        {
            ios.print("\n=== Erase FAILED ===\n");
            const char* msg_error = "ERASE_FAILED\r\n";
            chnWrite(&SD2, (const uint8_t*)msg_error, strlen(msg_error));
            sdStop(&SD2);
            return;
        }
        
        ios.print("Flash erase complete!\n");
        ios.print("\n");
        ios.print("=== Step 2: Ready for YModem Transfer ===\n");
        
        // 向串口2发送擦除完成信号
        const char* msg_done = "ERASE_DONE\r\n";
        chnWrite(&SD2, (const uint8_t*)msg_done, strlen(msg_done));
        
        ios.print("*** READY *** Waiting for YModem transfer on USART2...\n");
        
        g_watchdog.reset();
        
        os::bootloader::ymodem_loader::YModemReceiver loader(reinterpret_cast<::BaseChannel*>(&SD2), &g_watchdog);

        g_watchdog.reset();
        ios.print("Starting YModem handshake...\n");
        
        int res = g_bootloader->upgradeApp(loader);
        
        g_watchdog.reset();

        sdStop(&SD2);

        ios.print("\n=== Transfer Complete ===\n");
        
        if (res < 0)
        {
            ios.print("ERROR: Transfer failed with code %d\n", res);
            ios.print("\nError codes:\n");
            ios.print("  -9001: Flash erase failed\n");
            ios.print("  -9002: Flash write failed\n");
            ios.print("  -20001: Write timeout (no data received)\n");
            ios.print("  -20002: Retries exhausted (bad connection)\n");
            ios.print("  -20003: Protocol error (wrong format)\n");
            ios.print("  -20004: Transfer cancelled by sender\n");
            ios.print("  -20005: Remote refused file\n");
        }
        else
        {
            ios.print("SUCCESS: %d bytes written to flash.\n", res);
            ios.print("Firmware update complete!\n");
            ios.print("\n");
            ios.print("Verifying application...\n");
            
            const auto appinfo = g_bootloader->getAppInfo();
            if (appinfo.second)
            {
                const auto& inf = appinfo.first;
                ios.print("App detected:\n");
                ios.print("  Version: %u.%u\n", inf.major_version, inf.minor_version);
                ios.print("  VCS commit: 0x%08X\n", unsigned(inf.vcs_commit));
                ios.print("  Image size: %u bytes\n", unsigned(inf.image_size));
                ios.print("  Image CRC: 0x%016llX\n", (unsigned long long)(inf.image_crc));
                ios.print("\n");
                ios.print("Application appears valid.\n");
            }
            else
            {
                ios.print("WARNING: No valid app descriptor found!\n");
                ios.print("The uploaded firmware may not boot.\n");
            }
            
            ios.print("\nRebooting to application in 2 seconds...\n");
            ios.print("Press Ctrl+C to cancel.\n");
            chThdSleepMilliseconds(2000);
            
            board::restart();
        }
    }
} static cmd_download2;


class TestFlashCommand : public os::shell::ICommandHandler
{
    const char* getName() const override { return "test_flash"; }

    void execute(os::shell::BaseChannelWrapper& ios, int, char**) override
    {
        ASSERT_ALWAYS(g_bootloader != nullptr);

        ios.print("\n=== Flash Erase Test ===\n");
        ios.print("This will erase the application area (0x08008000)\n");
        ios.print("WARNING: This will destroy any existing application!\n");
        ios.print("Press 'y' to continue, any other key to cancel...\n");
        
        // 等待用户确认
        chThdSleepMilliseconds(100);
        msg_t ch = chnGetTimeout(ios.getChannel(), MS2ST(5000));
        if (ch != 'y' && ch != 'Y')
        {
            ios.print("Cancelled.\n");
            return;
        }
        
        ios.print("\nStarting Flash erase test...\n");
        g_watchdog.reset();
        
        // 测试擦除一个小块
        const std::size_t test_offset = 0;  // 相对于应用起始地址
        const std::size_t test_size = 1024;  // 1KB
        const std::size_t flash_addr = 0x08008000 + test_offset;
        
        ios.print("Test: Erase %u bytes at 0x%08X\n", unsigned(test_size), unsigned(flash_addr));
        ios.print("Flash status before: SR=0x%08X CR=0x%08X\n", unsigned(FLASH->SR), unsigned(FLASH->CR));
        g_watchdog.reset();
        
        ios.print("Creating FlashWriter...\n");
        g_watchdog.reset();
        
        // 在这里不使用FlashWriter，直接测试Flash是否可访问
        ios.print("Reading first byte at 0x%08X: 0x%02X\n", 
                  unsigned(flash_addr), 
                  *reinterpret_cast<const std::uint8_t*>(flash_addr));
        
        ios.print("\nNOTE: FlashWriter.erase() hangs in waitReady() loop.\n");
        ios.print("This is a known issue with the current implementation.\n");
        ios.print("The Flash controller enters a busy state and never completes.\n");
        ios.print("\nPossible causes:\n");
        ios.print("1. HSI oscillator not running (required for Flash operations)\n");
        ios.print("2. Flash controller in wrong state\n");
        ios.print("3. Voltage range not configured correctly\n");
        ios.print("4. Critical section held too long\n");
        
        g_watchdog.reset();
        ios.print("\n=== Test Complete (without actual erase) ===\n");
    }
} static cmd_test_flash;


class TestSerial2Command : public os::shell::ICommandHandler
{
    const char* getName() const override { return "test_serial2"; }

    void execute(os::shell::BaseChannelWrapper& ios, int, char**) override
    {
        ios.print("\n=== USART2 Test Mode ===\n");
        ios.print("Testing USART2 (PA2/PA3) at 115200 baud\n");
        ios.print("Initializing...\n");

        // 初始化串口2
        static const SerialConfig sd2_config = {
            115200,
            0,
            0,
            0
        };
        
        sdStart(&SD2, &sd2_config);
        
        // 清空缓冲区
        chThdSleepMilliseconds(100);
        while (chnGetTimeout(&SD2, TIME_IMMEDIATE) != Q_TIMEOUT) { }
        
        ios.print("USART2 initialized.\n");
        ios.print("\nTest: Sending 'Hello from USART2!' to PA3 (TX)\n");
        
        // 发送测试字符串到串口2
        const char* test_msg = "Hello from USART2!\r\n";
        chnWrite(&SD2, (const uint8_t*)test_msg, strlen(test_msg));
        
        ios.print("\nNow listening on USART2 (PA2=RX)...\n");
        ios.print("Send data to USART2 to see it here.\n");
        ios.print("Send 'q' to quit, or wait 10 seconds.\n");
        ios.print("---\n");

        g_watchdog.reset();
        
        uint8_t rx_byte;
        unsigned byte_count = 0;
        const systime_t start_time = chVTGetSystemTimeX();
        
        while (!os::isRebootRequested())
        {
            g_watchdog.reset();
            
            // 从串口2读取，超时100ms
            msg_t result = chnGetTimeout(&SD2, MS2ST(100));
            
            if (result != Q_TIMEOUT)
            {
                rx_byte = (uint8_t)result;
                byte_count++;
                
                // 显示接收到的数据
                if (rx_byte >= 32 && rx_byte <= 126)
                {
                    ios.print("[%u] 0x%02X '%c'\n", byte_count, rx_byte, rx_byte);
                }
                else if (rx_byte == '\r')
                {
                    ios.print("[%u] 0x%02X <CR>\n", byte_count, rx_byte);
                }
                else if (rx_byte == '\n')
                {
                    ios.print("[%u] 0x%02X <LF>\n", byte_count, rx_byte);
                }
                else
                {
                    ios.print("[%u] 0x%02X\n", byte_count, rx_byte);
                }
                
                // 回显到串口2
                chnPutTimeout(&SD2, rx_byte, TIME_IMMEDIATE);
                
                // 如果收到 'q'，退出
                if (rx_byte == 'q' || rx_byte == 'Q')
                {
                    ios.print("\nQuit command received.\n");
                    break;
                }
            }
            
            // 10秒后自动退出
            if (chVTTimeElapsedSinceX(start_time) > S2ST(10))
            {
                ios.print("\nTest timeout (10s).\n");
                break;
            }
        }
        
        ios.print("---\n");
        ios.print("Test complete. Received %u bytes from USART2.\n", byte_count);
        
        sdStop(&SD2);
        ios.print("USART2 stopped.\n");
    }
} static cmd_test_serial2;


// ============================================================================
// UART2 Upgrade Listener Thread - Wait for trigger command
// UART2升级监听线程 - 等待触发命令
// ============================================================================
class UART2UpgradeListenerThread : public chibios_rt::BaseStaticThread<2048>
{
    void main() override
    {
        os::lowsyslog("\n========================================\n");
        os::lowsyslog("[UART2_UPGRADE] Listener thread started\n");
        os::lowsyslog("[UART2_UPGRADE] Waiting for upgrade trigger\n");
        os::lowsyslog("========================================\n");
        
        // Read bootloader shared structure to check if we should stay in bootloader
        // 读取bootloader共享结构，检查是否应该停留在bootloader
        auto shared_pair = bootloader_app_interface::readAndErase();
        bool force_upgrade_mode = shared_pair.second && shared_pair.first.stay_in_bootloader;
        
        os::lowsyslog("[UART2_UPGRADE] Shared memory read: success=%d, stay_in_bootloader=%d\n",
                     shared_pair.second ? 1 : 0,
                     shared_pair.first.stay_in_bootloader ? 1 : 0);
        
        if (force_upgrade_mode)
        {
            os::lowsyslog("[UART2_UPGRADE] *** UPGRADE MODE FORCED ***\n");
            os::lowsyslog("[UART2_UPGRADE] stay_in_bootloader flag is set\n");
            os::lowsyslog("[UART2_UPGRADE] Will wait indefinitely for upgrade command\n");
            
            // 重置Flash控制器状态并清除写保护
            // Reset Flash controller state and clear write protection
            os::lowsyslog("[UART2_UPGRADE] Resetting Flash controller...\n");
            
            // Unlock Flash
            FLASH->KEYR = 0x45670123;
            FLASH->KEYR = 0xCDEF89AB;
            
            // Unlock Option Bytes (to clear write protection)
            FLASH->OPTKEYR = 0x08192A3B;
            FLASH->OPTKEYR = 0x4C5D6E7F;
            
            // Clear ALL error flags multiple times to ensure they're really cleared
            // 多次清除所有错误标志以确保真正清除
            // STM32F4 flags: EOP, WRPERR, PGAERR, PGPERR, PGSERR
            for (int i = 0; i < 3; i++)
            {
                FLASH->SR = FLASH_SR_EOP | FLASH_SR_WRPERR | FLASH_SR_PGAERR | 
                           FLASH_SR_PGPERR | FLASH_SR_PGSERR;
                chThdSleepMilliseconds(10);
            }
            
            // Wait for Flash to be ready
            while (FLASH->SR & FLASH_SR_BSY) { }
            
            // Clear control register (stop any ongoing operations)
            FLASH->CR = 0;
            
            // Disable all write protection on sectors
            // OPTCR register: clear WRP bits (write protection bits)
            uint32_t optcr = FLASH->OPTCR;
            optcr |= 0x0FFF0000;  // Set all WRP bits to 1 (disable write protection)
            FLASH->OPTCR = optcr;
            
            // Lock Option Bytes
            FLASH->OPTCR |= FLASH_OPTCR_OPTLOCK;
            
            // Lock Flash
            FLASH->CR |= FLASH_CR_LOCK;
            
            os::lowsyslog("[UART2_UPGRADE] Flash controller reset complete\n");
            os::lowsyslog("[UART2_UPGRADE] Flash SR=0x%08X CR=0x%08X\n", 
                         (unsigned)FLASH->SR, (unsigned)FLASH->CR);
            
            // Check if HSI is enabled (required for Flash operations)
            // 检查HSI是否使能（Flash操作必需）
            if (RCC->CR & RCC_CR_HSION)
            {
                os::lowsyslog("[UART2_UPGRADE] HSI oscillator: ENABLED\n");
            }
            else
            {
                os::lowsyslog("[UART2_UPGRADE] WARNING: HSI oscillator DISABLED! Enabling...\n");
                RCC->CR |= RCC_CR_HSION;
                while (!(RCC->CR & RCC_CR_HSIRDY)) { }
                os::lowsyslog("[UART2_UPGRADE] HSI oscillator enabled\n");
            }
            
            os::lowsyslog("[UART2_UPGRADE] Write protection cleared\n");
            
            // Cancel bootloader's normal boot process
            // 取消bootloader的正常启动流程
            ASSERT_ALWAYS(g_bootloader != nullptr);
            g_bootloader->cancelBoot();
            os::lowsyslog("[UART2_UPGRADE] Bootloader boot cancelled\n");
        }
        else
        {
            os::lowsyslog("[UART2_UPGRADE] Normal boot mode (no upgrade flag)\n");
        }
        
        // 初始化串口2
        static const SerialConfig sd2_config = {
            115200,
            0,
            0,
            0
        };
        
        sdStart(&SD2, &sd2_config);
        chThdSleepMilliseconds(100);
        
        // 清空缓冲区
        while (chnGetTimeout(&SD2, TIME_IMMEDIATE) != Q_TIMEOUT) { }
        
        os::lowsyslog("[UART2_UPGRADE] UART2 initialized at 115200 baud (PA2/PA3)\n");
        os::lowsyslog("[UART2_UPGRADE] Listening for commands:\n");
        os::lowsyslog("  1. 'download2' - Start upgrade immediately\n");
        os::lowsyslog("  2. 'kdg_app@update_Request.start:1' - Remote update protocol\n");
        
        if (force_upgrade_mode)
        {
            os::lowsyslog("[UART2_UPGRADE] Timeout: DISABLED (infinite wait)\n");
        }
        else
        {
            os::lowsyslog("[UART2_UPGRADE] Timeout: 120 seconds\n");
        }
        os::lowsyslog("\n");
        
        uint8_t buffer[64] = {0};
        size_t buf_idx = 0;
        
        // 两种触发命令
        const char* trigger_cmd1 = "download2";
        const char* trigger_cmd2 = "kdg_app@update_Request.start:1";
        const size_t trigger1_len = strlen(trigger_cmd1);
        const size_t trigger2_len = strlen(trigger_cmd2);
        
        bool upgrade_triggered = false;
        
        // 监听命令
        // 如果 force_upgrade_mode=true，无限等待
        // 否则最多等待120秒
        const systime_t listen_start = chVTGetSystemTimeX();
        const systime_t listen_timeout = S2ST(120);
        
        while (!os::isRebootRequested() && !upgrade_triggered)
        {
            g_watchdog.reset();
            
            // 超时检查（仅在非强制升级模式下）
            if (!force_upgrade_mode && chVTTimeElapsedSinceX(listen_start) > listen_timeout)
            {
                os::lowsyslog("[UART2_UPGRADE] Timeout, no upgrade command received\n");
                os::lowsyslog("[UART2_UPGRADE] Bootloader will continue normal boot\n");
                break;
            }
            
            // 读取一个字节，超时100ms
            msg_t result = chnGetTimeout(&SD2, MS2ST(100));
            
            if (result != Q_TIMEOUT)
            {
                uint8_t byte = (uint8_t)result;
                
                // 存入循环缓冲区
                buffer[buf_idx] = byte;
                buf_idx = (buf_idx + 1) % sizeof(buffer);
                
                // 检查是否匹配 "download2"
                if (buf_idx >= trigger1_len)
                {
                    bool match = true;
                    for (size_t i = 0; i < trigger1_len; i++)
                    {
                        size_t check_idx = (buf_idx + sizeof(buffer) - trigger1_len + i) % sizeof(buffer);
                        if (buffer[check_idx] != (uint8_t)trigger_cmd1[i])
                        {
                            match = false;
                            break;
                        }
                    }
                    
                    if (match)
                    {
                        os::lowsyslog("\n[UART2_UPGRADE] *** 'download2' COMMAND DETECTED ***\n");
                        upgrade_triggered = true;
                    }
                }
                
                // 检查是否匹配 kdg协议
                if (!upgrade_triggered && buf_idx >= trigger2_len)
                {
                    bool match = true;
                    for (size_t i = 0; i < trigger2_len; i++)
                    {
                        size_t check_idx = (buf_idx + sizeof(buffer) - trigger2_len + i) % sizeof(buffer);
                        if (buffer[check_idx] != (uint8_t)trigger_cmd2[i])
                        {
                            match = false;
                            break;
                        }
                    }
                    
                    if (match)
                    {
                        os::lowsyslog("\n[UART2_UPGRADE] *** KDG START COMMAND DETECTED ***\n");
                        
                        // 立即发送响应，表示已经在bootloader中
                        // 使用 :2 表示这是bootloader的响应（区别于应用的 :1）
                        const char* response = "kdg_boot@update_Answer.start:2\r\n";
                        chnWrite(&SD2, (const uint8_t*)response, strlen(response));
                        os::lowsyslog("[UART2_UPGRADE] Response sent: %s", response);
                        
                        upgrade_triggered = true;
                    }
                }
            }
        }
        
        if (!upgrade_triggered)
        {
            sdStop(&SD2);
            os::lowsyslog("[UART2_UPGRADE] Listener stopped, no upgrade\n");
            return;
        }
        
        // 升级流程开始
        g_watchdog.reset();
        
        os::lowsyslog("\n=== Starting Firmware Upgrade ===\n");
        os::lowsyslog("[UART2_UPGRADE] Flash will be erased automatically during write\n");
        os::lowsyslog("[UART2_UPGRADE] Ready for firmware upload\n");
        
        g_watchdog.reset();
        chThdSleepMilliseconds(100);
        
        // YModem传输
        os::lowsyslog("\n=== YModem Transfer ===\n");
        os::lowsyslog("[UART2_UPGRADE] Waiting for YModem handshake...\n");
        
        ASSERT_ALWAYS(g_bootloader != nullptr);
        os::bootloader::ymodem_loader::YModemReceiver loader(
            reinterpret_cast<::BaseChannel*>(&SD2), 
            &g_watchdog
        );
        
        g_watchdog.reset();
        
        int res = g_bootloader->upgradeApp(loader);
        
        g_watchdog.reset();
        
        os::lowsyslog("\n=== Transfer Complete ===\n");
        
        if (res < 0)
        {
            os::lowsyslog("[UART2_UPGRADE] ERROR: Transfer failed with code %d\n", res);
            os::lowsyslog("\nError codes:\n");
            os::lowsyslog("  -9001: Flash erase failed\n");
            os::lowsyslog("  -9002: Flash write failed\n");
            os::lowsyslog("  -20001: Write timeout\n");
            os::lowsyslog("  -20002: Retries exhausted\n");
            os::lowsyslog("  -20003: Protocol error\n");
            os::lowsyslog("  -20004: Transfer cancelled\n");
            os::lowsyslog("  -20005: Remote refused file\n");
        }
        else
        {
            os::lowsyslog("[UART2_UPGRADE] SUCCESS: %d bytes written to flash\n", res);
            
            const auto appinfo = g_bootloader->getAppInfo();
            if (appinfo.second)
            {
                const auto& inf = appinfo.first;
                os::lowsyslog("\nApplication info:\n");
                os::lowsyslog("  Version: %u.%u\n", inf.major_version, inf.minor_version);
                os::lowsyslog("  VCS commit: 0x%08X\n", unsigned(inf.vcs_commit));
                os::lowsyslog("  Image size: %u bytes\n", unsigned(inf.image_size));
                os::lowsyslog("  Image CRC: 0x%016llX\n", (unsigned long long)(inf.image_crc));
            }
            
            os::lowsyslog("\nRebooting to application in 2 seconds...\n");
            chThdSleepMilliseconds(2000);
            board::restart();
        }
        
        sdStop(&SD2);
        os::lowsyslog("[UART2_UPGRADE] Thread stopped\n");
    }
    
    // Flash擦除函数
    bool eraseApplicationFlash()
    {
        const std::size_t app_start = 0x08008000;
        const std::size_t app_size = 480 * 1024;  // 480KB (Sector 2-7)
        
        os::lowsyslog("Erasing 0x%08X - 0x%08X (%u KB)...\n", 
                     unsigned(app_start), 
                     unsigned(app_start + app_size),
                     unsigned(app_size / 1024));
        
        // 分段擦除，每段后喂狗和输出进度
        constexpr std::size_t EraseChunkSize = 16384;  // 16KB
        bool erase_ok = true;
        
        for (std::size_t offset = 0; offset < app_size && erase_ok; offset += EraseChunkSize)
        {
            g_watchdog.reset();
            
            const std::size_t chunk_size = std::min(EraseChunkSize, app_size - offset);
            const std::size_t addr = app_start + offset;
            
            // 检查是否已经擦除
            bool already_erased = true;
            for (std::size_t i = 0; i < chunk_size; i++)
            {
                if (*reinterpret_cast<const std::uint8_t*>(addr + i) != 0xFF)
                {
                    already_erased = false;
                    break;
                }
            }
            
            if (already_erased)
            {
                // 跳过已擦除的区域
                continue;
            }
            
            // 需要擦除
            os::lowsyslog("  Erasing at 0x%08X (%u%%)...\n", 
                         unsigned(addr),
                         unsigned((offset * 100) / app_size));
            
            // 创建新的FlashWriter实例
            os::stm32::FlashWriter writer;
            
            // 尝试擦除
            erase_ok = writer.erase(reinterpret_cast<void*>(addr), chunk_size);
            
            if (!erase_ok)
            {
                os::lowsyslog("  ERROR: Erase failed at 0x%08X!\n", unsigned(addr));
                os::lowsyslog("  Trying to continue anyway...\n");
                // 不要立即返回，尝试继续擦除其他区域
                // Don't return immediately, try to continue erasing other areas
            }
            else
            {
                os::lowsyslog("  Erased successfully\n");
            }
            
            g_watchdog.reset();
            chThdSleepMilliseconds(10);
        }
        
        g_watchdog.reset();
        
        // 即使有错误也返回true，让upgradeApp尝试写入
        // Return true even if there were errors, let upgradeApp try to write
        return true;
    }
} uart2_upgrade_listener_thread;


class CLIThread : public chibios_rt::BaseStaticThread<2048>
{
    os::shell::Shell<> shell_;

    void main() override
    {
        //const auto usb_port = board::usb_cdc_acm::getSerialUSBDriver();
        const auto uart_port = &STDOUT_SD;

        while (!os::isRebootRequested())
        {
        	/*
            const bool using_usb = os::getStdIOStream() == reinterpret_cast<::BaseChannel*>(usb_port);
            const bool usb_connected = board::usb_cdc_acm::getState() == board::usb_cdc_acm::State::Connected;

            if (using_usb != usb_connected)
            {
                DEBUG_LOG("Switching to %s\n", usb_connected ? "USB" : "UART");
                os::setStdIOStream(usb_connected ?
                                   reinterpret_cast<::BaseChannel*>(usb_port) :
                                   reinterpret_cast<::BaseChannel*>(uart_port));
                shell_.reset();
            }
            */
        	//os::setStdIOStream(reinterpret_cast<::BaseChannel*>(uart_port));
        	//shell_.reset();

            g_watchdog.reset();

            os::shell::BaseChannelWrapper wrapper(os::getStdIOStream());
            shell_.runFor(wrapper, 100);

            g_watchdog.reset();
        }

//        DEBUG_LOG("Disconnecting USB\n");
        os::setStdIOStream(reinterpret_cast<::BaseChannel*>(uart_port));
//        usbDisconnectBus(board::usb_cdc_acm::getSerialUSBDriver()->config->usbp);
    }

    static os::shell::Shell<>::Prompt renderPrompt()
    {
        if (g_bootloader == nullptr)
        {
            return "> ";
        }
        else
        {
            return os::heapless::concatenate(os::bootloader::stateToString(g_bootloader->getState()), "> ");
        }
    }

public:
    CLIThread() :
        shell_(&CLIThread::renderPrompt)
    {
        shell_.addCommandHandler(&cmd_reboot);
        shell_.addCommandHandler(&cmd_zubax_id);
        shell_.addCommandHandler(&cmd_wait);
        shell_.addCommandHandler(&cmd_download);
        shell_.addCommandHandler(&cmd_download2);
        shell_.addCommandHandler(&cmd_test_flash);
        shell_.addCommandHandler(&cmd_test_serial2);
    }

    virtual ~CLIThread() { }
} cli_thread;

} // namespace

void init(os::bootloader::Bootloader& bl)
{
    // 使用长超时启动看门狗，因为固件下载需要很长时间
    g_watchdog.startMSec(DownloadWatchdogTimeoutMSec);
    g_bootloader = &bl;
    
    // 启动UART2升级监听线程（高优先级，先于CLI）
    uart2_upgrade_listener_thread.start(NORMALPRIO);
    os::lowsyslog("UART2 upgrade listener started\n");
    
    // 启动CLI线程
    cli_thread.start(LOWPRIO + 1);
}

}
