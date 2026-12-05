#ifndef PROTO_ENDIAN_H
#define PROTO_ENDIAN_H

#include <stdint.h>

static inline void proto_put_u16_be(uint8_t *dst, uint16_t val)
{
    dst[0] = (uint8_t)((val >> 8) & 0xFFu);
    dst[1] = (uint8_t)(val & 0xFFu);
}

static inline void proto_put_u32_be(uint8_t *dst, uint32_t val)
{
    dst[0] = (uint8_t)((val >> 24) & 0xFFu);
    dst[1] = (uint8_t)((val >> 16) & 0xFFu);
    dst[2] = (uint8_t)((val >> 8) & 0xFFu);
    dst[3] = (uint8_t)(val & 0xFFu);
}

static inline void proto_put_u64_be(uint8_t *dst, uint64_t val)
{
    for (int i = 0; i < 8; ++i) {
        dst[i] = (uint8_t)((val >> (56 - (i * 8))) & 0xFFu);
    }
}

static inline uint16_t proto_get_u16_be(const uint8_t *src)
{
    return (uint16_t)(((uint16_t)src[0] << 8) | (uint16_t)src[1]);
}

static inline uint32_t proto_get_u32_be(const uint8_t *src)
{
    return ((uint32_t)src[0] << 24) |
           ((uint32_t)src[1] << 16) |
           ((uint32_t)src[2] << 8) |
           (uint32_t)src[3];
}

static inline uint64_t proto_get_u64_be(const uint8_t *src)
{
    uint64_t val = 0u;
    for (int i = 0; i < 8; ++i) {
        val = (val << 8) | (uint64_t)src[i];
    }
    return val;
}

#endif /* PROTO_ENDIAN_H */
