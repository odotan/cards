set(M ../../main)
idf_component_register(
    SRCS start.c speech.c hear.c words.c sound.c ${M}/boards.c ${M}/boardver.c ${M}/display.c ${M}/dome.c ${M}/light.c ${M}/touch.c ${M}/keyboard.c ${M}/signs.c
    INCLUDE_DIRS . ${M} ../../core
    REQUIRES tinyasr lvgl nvs_flash esp_lcd esp_driver_spi esp_driver_i2c esp_driver_i2s esp_driver_ledc esp_driver_gpio esp_timer esp_psram spi_flash app_update esp_app_format)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-format-truncation -Wno-misleading-indentation)
