/*
 * Copyright (C) 2017  Zubax Robotics  <info@zubax.com>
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

#include "board.hpp"
#include <cstring>
#include <cstdlib>


namespace board
{
/**
 * This class contains logic and hardcoded values that are SPECIFIC FOR THIS PARTICULAR MCU AND APPLICATION.
 */
class AppStorageBackend : public os::bootloader::IAppStorageBackend
{
    static constexpr unsigned ApplicationAddress = FLASH_BASE + APPLICATION_OFFSET;

    static bool correctOffsetAndSize(std::size_t& offset, std::size_t& size)
    {
        const auto flash_end = FLASH_BASE + board::getFlashSize();
        offset += ApplicationAddress;
        if UNLIKELY(offset >= flash_end)
        {
            return false;
        }
        if UNLIKELY((offset + size) >= flash_end)
        {
            size = flash_end - offset;
        }
        return true;
    }

public:
    static constexpr std::int16_t ErrEraseFailed = 9001;
    static constexpr std::int16_t ErrWriteFailed = 9002;

    AppStorageBackend()
    {
        DEBUG_LOG("Flash %u B\n", board::getFlashSize());
    }

    int beginUpgrade()   override { return 0; }
    int endUpgrade(bool) override { return 0; }

    int write(std::size_t offset, const void* data, std::size_t size) override
    {
        if (!correctOffsetAndSize(offset, size))
        {
            return 0;
        }

        // Custom Flash erase and write implementation
        // 自定义Flash擦除和写入实现
        // This bypasses FlashWriter to avoid potential issues
        // 绕过FlashWriter以避免潜在问题
        
        const std::size_t flash_addr = offset;
        const uint8_t* write_data = reinterpret_cast<const uint8_t*>(data);
        
        // Disable interrupts
        chSysLock();
        
        // Unlock Flash
        if (FLASH->CR & FLASH_CR_LOCK)
        {
            FLASH->KEYR = 0x45670123UL;
            FLASH->KEYR = 0xCDEF89ABUL;
        }
        
        // Clear error flags
        FLASH->SR = FLASH_SR_EOP | FLASH_SR_WRPERR | FLASH_SR_PGAERR | 
                   FLASH_SR_PGPERR | FLASH_SR_PGSERR;
        
        // Wait for Flash to be ready
        while (FLASH->SR & FLASH_SR_BSY) { }
        
        // Erase sectors that cover this address range
        // 擦除覆盖此地址范围的扇区
        const std::size_t end_addr = flash_addr + size;
        
        for (std::size_t addr = flash_addr; addr < end_addr; )
        {
            // Determine sector number
            int sector = -1;
            std::size_t sector_size = 0;
            
            if (addr < 0x08004000) { sector = 0; sector_size = 16384; }
            else if (addr < 0x08008000) { sector = 1; sector_size = 16384; }
            else if (addr < 0x0800C000) { sector = 2; sector_size = 16384; }
            else if (addr < 0x08010000) { sector = 3; sector_size = 16384; }
            else if (addr < 0x08020000) { sector = 4; sector_size = 65536; }
            else if (addr < 0x08040000) { sector = 5; sector_size = 131072; }
            else if (addr < 0x08060000) { sector = 6; sector_size = 131072; }
            else if (addr < 0x08080000) { sector = 7; sector_size = 131072; }
            else if (addr < 0x080A0000) { sector = 8; sector_size = 131072; }
            else if (addr < 0x080C0000) { sector = 9; sector_size = 131072; }
            else if (addr < 0x080E0000) { sector = 10; sector_size = 131072; }
            else if (addr < 0x08100000) { sector = 11; sector_size = 131072; }
            
            if (sector < 0)
            {
                break;  // Invalid address
            }
            
            // Check if sector needs erasing
            bool needs_erase = false;
            const uint8_t* check_ptr = reinterpret_cast<const uint8_t*>(addr);
            for (std::size_t i = 0; i < sector_size && (addr + i) < end_addr; i++)
            {
                if (check_ptr[i] != 0xFF)
                {
                    needs_erase = true;
                    break;
                }
            }
            
            if (needs_erase)
            {
                // Erase sector
                FLASH->CR = FLASH_CR_SER | (sector << 3) | FLASH_CR_PSIZE_1;  // x32 parallelism
                FLASH->CR |= FLASH_CR_STRT;
                
                // Wait for erase to complete
                while (FLASH->SR & FLASH_SR_BSY) { }
                
                // Check for errors
                if (FLASH->SR & (FLASH_SR_WRPERR | FLASH_SR_PGAERR | FLASH_SR_PGPERR | FLASH_SR_PGSERR))
                {
                    FLASH->CR = 0;
                    FLASH->CR = FLASH_CR_LOCK;
                    chSysUnlock();
                    return -ErrEraseFailed;
                }
                
                FLASH->CR = 0;
            }
            
            addr += sector_size;
        }
        
        // Write data
        FLASH->CR = FLASH_CR_PG | FLASH_CR_PSIZE_0;  // x16 programming
        
        volatile uint16_t* flash_ptr = reinterpret_cast<volatile uint16_t*>(flash_addr);
        const uint16_t* data_ptr = reinterpret_cast<const uint16_t*>(write_data);
        const std::size_t num_halfwords = (size + 1) / 2;
        
        for (std::size_t i = 0; i < num_halfwords; i++)
        {
            *flash_ptr++ = *data_ptr++;
            
            // Wait for write to complete
            while (FLASH->SR & FLASH_SR_BSY) { }
            
            // Check for errors
            if (FLASH->SR & (FLASH_SR_WRPERR | FLASH_SR_PGAERR | FLASH_SR_PGPERR | FLASH_SR_PGSERR))
            {
                FLASH->CR = 0;
                FLASH->CR = FLASH_CR_LOCK;
                chSysUnlock();
                return -ErrWriteFailed;
            }
        }
        
        FLASH->CR = 0;
        
        // Lock Flash
        FLASH->CR = FLASH_CR_LOCK;
        
        // Re-enable interrupts
        chSysUnlock();
        
        // Verify write
        if (std::memcmp(reinterpret_cast<const void*>(flash_addr), data, size) != 0)
        {
            return -ErrWriteFailed;
        }
        
        return size;
    }

    int read(std::size_t offset, void* data, std::size_t size) const override
    {
        if LIKELY(correctOffsetAndSize(offset, size))
        {
            std::memcpy(data, reinterpret_cast<const void*>(offset), size);
            return size;
        }
        else
        {
            return 0;
        }
    }
};

}
