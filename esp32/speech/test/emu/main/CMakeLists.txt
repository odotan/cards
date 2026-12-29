idf_component_register(SRCS emu.c ../../../main/words.c ../../../main/sound.c INCLUDE_DIRS ../../../main ../../../../main ../../../../core REQUIRES tinyasr esp_driver_i2s esp_driver_gpio esp_timer esp_psram spi_flash app_update)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-misleading-indentation -Wno-unused-function)
