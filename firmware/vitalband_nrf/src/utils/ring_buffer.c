#include "utils/vb_utils.h"
#include "app/vitalband_types.h"
#include <string.h>

int vb_ring_buffer_init(vb_ring_buffer_t *rb, void *backing_mem, size_t elem_size, size_t capacity)
{
    if (rb == NULL || backing_mem == NULL || elem_size == 0u || capacity == 0u) {
        return VB_ERR_INVALID_ARG;
    }

    rb->storage = (uint8_t *)backing_mem;
    rb->elem_size = elem_size;
    rb->capacity = capacity;
    rb->head = 0u;
    rb->tail = 0u;
    rb->count = 0u;
    return VB_OK;
}

void vb_ring_buffer_reset(vb_ring_buffer_t *rb)
{
    if (rb == NULL) {
        return;
    }
    rb->head = 0u;
    rb->tail = 0u;
    rb->count = 0u;
}

bool vb_ring_buffer_is_empty(const vb_ring_buffer_t *rb)
{
    return (rb == NULL) || (rb->count == 0u);
}

bool vb_ring_buffer_is_full(const vb_ring_buffer_t *rb)
{
    return (rb != NULL) && (rb->count >= rb->capacity);
}

size_t vb_ring_buffer_count(const vb_ring_buffer_t *rb)
{
    return (rb == NULL) ? 0u : rb->count;
}

int vb_ring_buffer_push(vb_ring_buffer_t *rb, const void *elem)
{
    if (rb == NULL || elem == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (rb->count >= rb->capacity) {
        return VB_ERR_FULL;
    }

    memcpy(rb->storage + (rb->head * rb->elem_size), elem, rb->elem_size);
    rb->head = (rb->head + 1u) % rb->capacity;
    rb->count++;
    return VB_OK;
}

int vb_ring_buffer_pop(vb_ring_buffer_t *rb, void *elem)
{
    if (rb == NULL || elem == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (rb->count == 0u) {
        return VB_ERR_EMPTY;
    }

    memcpy(elem, rb->storage + (rb->tail * rb->elem_size), rb->elem_size);
    rb->tail = (rb->tail + 1u) % rb->capacity;
    rb->count--;
    return VB_OK;
}
