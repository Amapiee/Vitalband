#include "drivers/external_flash.h"
#include "app/vitalband_types.h"
#include <stdbool.h>
#include <string.h>

/*
 * Prototype / host NOR Flash emulation.
 * Replace internals with Zephyr flash_read / flash_write / flash_erase
 * once the external SPI NOR Flash part (32MB / 32Mbit) is finalized.
 */
static uint8_t g_flash_mem[VB_EXT_FLASH_TOTAL_BYTES];
static bool g_flash_initialized = false;

int external_flash_init(void)
{
    if (!g_flash_initialized) {
        memset(g_flash_mem, 0xFF, sizeof(g_flash_mem));
        g_flash_initialized = true;
    }
    return VB_OK;
}

int external_flash_read(uint32_t addr, uint8_t *buf, size_t len)
{
    if (!g_flash_initialized || buf == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if ((uint64_t)addr + (uint64_t)len > VB_EXT_FLASH_TOTAL_BYTES) {
        return VB_ERR_INVALID_ARG;
    }
    memcpy(buf, &g_flash_mem[addr], len);
    return VB_OK;
}

int external_flash_write(uint32_t addr, const uint8_t *buf, size_t len)
{
    if (!g_flash_initialized || buf == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if ((uint64_t)addr + (uint64_t)len > VB_EXT_FLASH_TOTAL_BYTES) {
        return VB_ERR_INVALID_ARG;
    }
    /* NOR flash semantics: writes can only transition bits 1 -> 0 */
    for (size_t i = 0u; i < len; ++i) {
        g_flash_mem[addr + i] &= buf[i];
    }
    return VB_OK;
}

int external_flash_erase_sector(uint32_t addr)
{
    if (!g_flash_initialized) {
        return VB_ERR_INVALID_STATE;
    }
    uint32_t sector_base = (addr / VB_EXT_FLASH_SECTOR_SIZE) * VB_EXT_FLASH_SECTOR_SIZE;
    if (sector_base + VB_EXT_FLASH_SECTOR_SIZE > VB_EXT_FLASH_TOTAL_BYTES) {
        return VB_ERR_INVALID_ARG;
    }
    memset(&g_flash_mem[sector_base], 0xFF, VB_EXT_FLASH_SECTOR_SIZE);
    return VB_OK;
}

int external_flash_erase_all(void)
{
    memset(g_flash_mem, 0xFF, sizeof(g_flash_mem));
    g_flash_initialized = true;
    return VB_OK;
}
