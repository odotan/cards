set(M ../../main)
set(srcs)
foreach(f main.c boards.c crash.c boardver.c light.c dome.c globe.c swap.c line.c line_vm.c line_poem.c touch.c ui.c seedstore.c wheel.c carousel.c circles.c rows.c roll.c clock.c film.c him.c show.c ask.c address.c guide.c guide_lv.c slider.c quick.c signs.c mono_14.c mono_16.c percent_48.c coin_logos.c amounts.c
        display_strips.c plain.c absent.c net.c net_saved.c update.c newer.c newer_notes.c)   # as main/CMakeLists.txt; the linker leaves out what the updater never calls
    list(APPEND srcs ${M}/${f})
endforeach()
idf_component_register(
    SRCS ${srcs}
    INCLUDE_DIRS ${M} LDFRAGMENTS ${M}/small.lf
    REQUIRES core trezor_crypto lvgl nvs_flash esp_lcd esp_driver_spi esp_driver_i2c esp_driver_ledc
             esp_driver_gpio esp_timer bootloader_support esp_hw_support spi_flash esp_psram app_update esp_app_format
             esp_wifi esp_netif esp_event esp_http_server esp_http_client esp-tls mbedtls lwip)
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-format-truncation -Wno-misleading-indentation)
target_link_libraries(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=esp_panic_handler" "-u __wrap_lv_draw_sw_fill" "-Wl,--wrap=lv_draw_sw_fill" "-Wl,--wrap=lv_draw_sw_image")
