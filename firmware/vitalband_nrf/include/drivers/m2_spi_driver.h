#ifndef M2_SPI_DRIVER_H
#define M2_SPI_DRIVER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int m2_spi_driver_init(void);
int m2_spi_driver_transfer(const uint8_t *tx, uint8_t *rx, size_t len);
int m2_spi_driver_read_frame(uint8_t *buf, size_t max_len, size_t *out_len);

#ifdef __cplusplus
}
#endif

#endif /* M2_SPI_DRIVER_H */
