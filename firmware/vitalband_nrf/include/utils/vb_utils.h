#ifndef VB_UTILS_H
#define VB_UTILS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* CRC16-CCITT (poly 0x1021, init 0xFFFF) */
uint16_t vb_crc16_ccitt(const uint8_t *data, size_t len);

/* Fixed-element generic ring buffer */
typedef struct {
    uint8_t *storage;
    size_t elem_size;
    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;
} vb_ring_buffer_t;

int vb_ring_buffer_init(vb_ring_buffer_t *rb, void *backing_mem, size_t elem_size, size_t capacity);
void vb_ring_buffer_reset(vb_ring_buffer_t *rb);
bool vb_ring_buffer_is_empty(const vb_ring_buffer_t *rb);
bool vb_ring_buffer_is_full(const vb_ring_buffer_t *rb);
size_t vb_ring_buffer_count(const vb_ring_buffer_t *rb);
int vb_ring_buffer_push(vb_ring_buffer_t *rb, const void *elem);
int vb_ring_buffer_pop(vb_ring_buffer_t *rb, void *elem);

/* Timestamp management */
void vb_timestamp_init(void);
void vb_timestamp_set_ms(uint64_t now_ms);
void vb_timestamp_advance_ms(uint64_t delta_ms);
uint64_t vb_timestamp_now_ms(void);
bool vb_timestamp_is_valid(uint64_t ts_ms, uint64_t prev_ts_ms);

#ifdef __cplusplus
}
#endif

#endif /* VB_UTILS_H */
