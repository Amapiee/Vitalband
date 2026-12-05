cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(vitalband_nrf LANGUAGES C)

target_include_directories(app PRIVATE
    include
)

target_sources(app PRIVATE
    src/main.c
    src/app/app_controller.c
    src/app/app_fsm.c
    src/app/app_events.c
    src/app/app_config.c
    src/services/power_manager.c
    src/services/sensor_manager.c
    src/services/data_processor.c
    src/services/kcal_estimator.c
    src/services/storage_manager.c
    src/services/ble_manager.c
    src/services/diagnostics.c
    src/protocols/m1_protocol.c
    src/protocols/m2_protocol.c
    src/protocols/phone_protocol.c
    src/drivers/m2_spi_driver.c
    src/drivers/external_flash.c
    src/drivers/load_switch.c
    src/drivers/battery_monitor.c
    src/drivers/ui_driver.c
    src/utils/ring_buffer.c
    src/utils/crc.c
    src/utils/timestamp.c
)
