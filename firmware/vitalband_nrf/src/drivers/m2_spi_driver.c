#include "drivers/m2_spi_driver.h"
#include "app/vitalband_types.h"
#include <string.h>

static bool g_spi_ready = false;

int m2_spi_driver_init(void)
{
    /* TODO: Bind Zephyr spi_dt_spec once M2 SPI pins & speed are finalized in app.overlay */
    g_spi_ready = true;
    return VB_OK;
}

int m2_spi_driver_transfer(const uint8_t *tx, uint8_t *rx, size_t len)
{
    if (!g_spi_ready || len == 0u) {
        return VB_ERR_INVALID_STATE;
    }
    if (rx != NULL && tx != NULL) {
        memcpy(rx, tx, len);
    } else if (rx != NULL) {
        memset(rx, 0, len);
    }
    return VB_OK;
}

int m2_spi_driver_read_frame(uint8_t *buf, size_t max_len, size_t *out_len)
{
    (void)buf;
    (void)max_len;
    if (!g_spi_ready || out_len == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    *out_len = 0u;
    return VB_ERR_EMPTY;
}
