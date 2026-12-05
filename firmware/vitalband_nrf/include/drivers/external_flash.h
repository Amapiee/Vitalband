#ifndef EXTERNAL_FLASH_H
#define EXTERNAL_FLASH_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Simulated / HAL external SPI NOR flash interface.
 * On host builds, backed by an in-memory buffer that can also simulate power loss.
 */
#define VB_EXT_FLASH_SECTOR_SIZE    4096u
#define VB_EXT_FLASH_SECTOR_COUNT   16u
#define VB_EXT_FLASH_TOTAL_BYTES    (VB_EXT_FLASH_SECTOR_SIZE * VB_EXT_FLASH_SECTOR_COUNT)

int external_flash_init(void);
int external_flash_read(uint32_t addr, uint8_t *buf, size_t len);
int external_flash_write(uint32_t addr, const uint8_t *buf, size_t len);
int external_flash_erase_sector(uint32_t addr);
int external_flash_erase_all(void);

#ifdef __cplusplus
}
#endif

#endif /* EXTERNAL_FLASH_H */
