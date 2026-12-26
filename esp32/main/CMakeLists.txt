set(srcs main.c boardver.c display.c dome.c touch.c sdcard.c audio_rx.cpp ui.c seedstore.c click.c wheel.c carousel.c circles.c film.c mono_14.c mono_16.c coin_logos.c)
if(CONFIG_PUCK_DEV_UPDATE)
    list(APPEND srcs update.c)             # development build only: Update software over Wi-Fi
endif()
idf_component_register(
    SRCS ${srcs}
    INCLUDE_DIRS "."
    REQUIRES core trezor_crypto ggwave lvgl nvs_flash esp_lcd esp_driver_spi esp_driver_i2c esp_driver_i2s esp_driver_ledc
             esp_driver_gpio esp_driver_sdmmc fatfs sdmmc esp_timer bootloader_support esp_hw_support nvs_flash
             app_update esp_app_format esp_wifi esp_netif esp_event esp_http_server)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-format-truncation)
