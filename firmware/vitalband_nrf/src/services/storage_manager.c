#include "services/storage_manager.h"
#include "drivers/external_flash.h"
#include "utils/vb_utils.h"
#include <string.h>

/*
 * Persistent slot layout inside external_flash:
 * Each slot is 64 bytes (64 slots fit in a single 4KB sector, or 1024 slots total).
 * Keep slot count modest for prototype while persisting every record & ACK flag to Flash.
 */
#define STORAGE_SLOT_MAGIC      0x56534C54u /* "VSLT" */
#define STORAGE_FLAG_PENDING    0xFFu       /* NOR-flash friendly: 0xFF -> 0xFE on ACK */
#define STORAGE_FLAG_ACKED      0xFEu
#define STORAGE_SLOT_SIZE       128u
#define STORAGE_MAX_SLOTS       128u

typedef struct {
    uint32_t magic;
    uint8_t ack_flag;
    uint8_t reserved[3];
    vb_sensor_record_t record;
    uint16_t crc16;
} __attribute__((packed)) storage_flash_slot_t;

_Static_assert(sizeof(storage_flash_slot_t) <= STORAGE_SLOT_SIZE,
               "storage_flash_slot_t exceeds STORAGE_SLOT_SIZE");

typedef struct {
    bool occupied;
    bool acked;
    uint32_t sequence;
    uint32_t addr;
} storage_index_entry_t;

static storage_index_entry_t g_index[STORAGE_MAX_SLOTS];
static uint32_t g_write_slot = 0u;
static bool g_initialized = false;

static uint16_t compute_slot_crc(const storage_flash_slot_t *slot)
{
    /* Exclude ack_flag (byte 4..7) and trailing crc16 so ACK update doesn't invalidate record CRC */
    uint8_t buf[sizeof(vb_sensor_record_t)];
    memcpy(buf, &slot->record, sizeof(vb_sensor_record_t));
    return vb_crc16_ccitt(buf, sizeof(buf));
}

static uint32_t slot_address(uint32_t slot_idx)
{
    return slot_idx * STORAGE_SLOT_SIZE;
}

static int find_slot_by_sequence(uint32_t sequence)
{
    for (uint32_t i = 0u; i < STORAGE_MAX_SLOTS; ++i) {
        if (g_index[i].occupied && g_index[i].sequence == sequence) {
            return (int)i;
        }
    }
    return -1;
}

int storage_manager_init(void)
{
    int err = external_flash_init();
    if (err != VB_OK) {
        return err;
    }

    memset(g_index, 0, sizeof(g_index));
    g_write_slot = 0u;

    /* Scan external flash to recover persisted records & ACK status after reboot/power loss */
    for (uint32_t i = 0u; i < STORAGE_MAX_SLOTS; ++i) {
        storage_flash_slot_t slot;
        uint32_t addr = slot_address(i);
        if (external_flash_read(addr, (uint8_t *)&slot, sizeof(slot)) != VB_OK) {
            continue;
        }
        if (slot.magic != STORAGE_SLOT_MAGIC) {
            continue;
        }
        if (compute_slot_crc(&slot) != slot.crc16) {
            /* Corrupted / torn write during power loss: safely ignore */
            continue;
        }

        g_index[i].occupied = true;
        g_index[i].acked = (slot.ack_flag == STORAGE_FLAG_ACKED);
        g_index[i].sequence = slot.record.sequence;
        g_index[i].addr = addr;
        g_write_slot = (i + 1u) % STORAGE_MAX_SLOTS;
    }

    g_initialized = true;
    return VB_OK;
}

int storage_manager_append(const vb_sensor_record_t *record)
{
    if (!g_initialized) {
        int err = storage_manager_init();
        if (err != VB_OK) {
            return err;
        }
    }
    if (record == NULL || !record->is_valid) {
        return VB_ERR_INVALID_ARG;
    }

    /* Deduplication: ignore if sequence already persisted */
    if (find_slot_by_sequence(record->sequence) >= 0) {
        return VB_OK;
    }

    /* Find free or already-acked slot starting from g_write_slot */
    int target = -1;
    for (uint32_t offset = 0u; offset < STORAGE_MAX_SLOTS; ++offset) {
        uint32_t idx = (g_write_slot + offset) % STORAGE_MAX_SLOTS;
        if (!g_index[idx].occupied || g_index[idx].acked) {
            target = (int)idx;
            break;
        }
    }
    if (target < 0) {
        return VB_ERR_FULL;
    }

    uint32_t slot_idx = (uint32_t)target;
    uint32_t addr = slot_address(slot_idx);

    /* If reclaiming an ACKed slot in a sector where all slots are clean/reusable,
       erase sector first in real NOR flash; on host flash driver, write directly if erased or handle sector */
    if (g_index[slot_idx].occupied) {
        /* Prototype simplification: mark sector erase only when wrapping onto dirty sector */
        uint32_t sector_base = (addr / VB_EXT_FLASH_SECTOR_SIZE) * VB_EXT_FLASH_SECTOR_SIZE;
        uint32_t slots_per_sector = VB_EXT_FLASH_SECTOR_SIZE / STORAGE_SLOT_SIZE;
        uint32_t sector_start_slot = sector_base / STORAGE_SLOT_SIZE;
        bool any_pending_in_sector = false;
        for (uint32_t s = 0u; s < slots_per_sector && (sector_start_slot + s) < STORAGE_MAX_SLOTS; ++s) {
            uint32_t check_idx = sector_start_slot + s;
            if (g_index[check_idx].occupied && !g_index[check_idx].acked) {
                any_pending_in_sector = true;
                break;
            }
        }
        if (any_pending_in_sector) {
            return VB_ERR_FULL;
        }
        int erase_err = external_flash_erase_sector(sector_base);
        if (erase_err != VB_OK) {
            return erase_err;
        }
        for (uint32_t s = 0u; s < slots_per_sector && (sector_start_slot + s) < STORAGE_MAX_SLOTS; ++s) {
            g_index[sector_start_slot + s].occupied = false;
            g_index[sector_start_slot + s].acked = false;
        }
    }

    storage_flash_slot_t slot;
    memset(&slot, 0xFF, sizeof(slot));
    slot.magic = STORAGE_SLOT_MAGIC;
    slot.ack_flag = STORAGE_FLAG_PENDING;
    slot.record = *record;
    slot.crc16 = compute_slot_crc(&slot);

    int err = external_flash_write(addr, (const uint8_t *)&slot, sizeof(slot));
    if (err != VB_OK) {
        return err;
    }

    g_index[slot_idx].occupied = true;
    g_index[slot_idx].acked = false;
    g_index[slot_idx].sequence = record->sequence;
    g_index[slot_idx].addr = addr;
    g_write_slot = (slot_idx + 1u) % STORAGE_MAX_SLOTS;
    return VB_OK;
}

int storage_manager_get_next_pending(vb_storage_cursor_t *cursor,
                                     vb_sensor_record_t *record)
{
    if (!g_initialized || cursor == NULL || record == NULL) {
        return VB_ERR_INVALID_ARG;
    }

    int best_idx = -1;
    uint32_t best_seq = 0u;

    for (uint32_t i = 0u; i < STORAGE_MAX_SLOTS; ++i) {
        if (g_index[i].occupied && !g_index[i].acked &&
            g_index[i].sequence >= cursor->next_sequence) {
            if (best_idx < 0 || g_index[i].sequence < best_seq) {
                best_idx = (int)i;
                best_seq = g_index[i].sequence;
            }
        }
    }

    if (best_idx < 0) {
        return VB_ERR_EMPTY;
    }

    storage_flash_slot_t slot;
    int err = external_flash_read(g_index[best_idx].addr, (uint8_t *)&slot, sizeof(slot));
    if (err != VB_OK) {
        return err;
    }
    if (slot.magic != STORAGE_SLOT_MAGIC || compute_slot_crc(&slot) != slot.crc16) {
        return VB_ERR_CRC;
    }

    *record = slot.record;
    cursor->next_sequence = slot.record.sequence + 1u;
    return VB_OK;
}

int storage_manager_mark_acked(uint32_t sequence)
{
    if (!g_initialized) {
        return VB_ERR_INVALID_STATE;
    }

    int idx = find_slot_by_sequence(sequence);
    if (idx < 0) {
        return VB_ERR_NOT_FOUND;
    }
    if (g_index[idx].acked) {
        return VB_OK;
    }

    uint8_t ack_byte = STORAGE_FLAG_ACKED;
    uint32_t ack_addr = g_index[idx].addr + offsetof(storage_flash_slot_t, ack_flag);
    int err = external_flash_write(ack_addr, &ack_byte, sizeof(ack_byte));
    if (err != VB_OK) {
        return err;
    }

    g_index[idx].acked = true;
    return VB_OK;
}

int storage_manager_flush(void)
{
    /* Writes are persisted synchronously to flash slots in prototype */
    return g_initialized ? VB_OK : VB_ERR_INVALID_STATE;
}

uint32_t storage_manager_pending_count(void)
{
    uint32_t count = 0u;
    for (uint32_t i = 0u; i < STORAGE_MAX_SLOTS; ++i) {
        if (g_index[i].occupied && !g_index[i].acked) {
            count++;
        }
    }
    return count;
}
