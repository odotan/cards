set(srcs main.c boards.c crash.c safe.c boardver.c light.c dome.c globe.c swap.c line.c line_vm.c line_poem.c touch.c ui.c seedstore.c pinstore.c pinwork.c wheel.c spin_ring.c carousel.c circles.c rows.c roll.c forget.c one_line.c clock.c film.c him.c bounce.c roam.c show.c wake.c bulb.c top_area.c address.c guide.c guide_lv.c slider.c scroll_text.c keyboard.c quick.c signs.c mono_16.c mono_18.c percent_48.c coin_logos.c amounts.c)
if(IDF_TARGET STREQUAL "esp32s3")         # what this family of boards draws, hears and reads with (boards.h)
    list(APPEND srcs display.c audio_rx.cpp click.c sdcard.c recorder.c recfile.c js/avatar_js.cpp js/jsrt.cpp js/jscanvas.cpp js/jspage.cpp)
    if(CONFIG_PUCK_DEV_UPDATE)
        list(APPEND srcs speech_get.c hear.c alike.c sound_down.c)
    endif()
    set(parts ggwave esp_driver_i2s esp_driver_sdmmc fatfs sdmmc esp_wifi esp_netif esp_event esp_http_server esp_http_client esp-tls mbedtls lwip ears)
else()
    list(APPEND srcs display_strips.c plain.c absent.c)
    set(parts)
endif()
if(CONFIG_PUCK_DEV_UPDATE)
    list(APPEND srcs net.c net_saved.c update.c newer.c newer_notes.c)   # Wi-Fi and new versions over it; the offline build has none of them
elseif(CONFIG_PUCK_AWAY)
    list(APPEND srcs net_saved.c newer_away.c newer_notes.c)
endif()
idf_component_register(
    SRCS ${srcs}
    INCLUDE_DIRS "." LDFRAGMENTS small.lf
    REQUIRES core trezor_crypto lvgl nvs_flash esp_lcd esp_driver_spi esp_driver_i2c esp_driver_ledc
             esp_driver_gpio esp_timer bootloader_support esp_hw_support nvs_flash spi_flash esp_psram
             app_update esp_app_format ${parts})
set_source_files_properties(js/avatar_js.cpp js/jsrt.cpp js/jscanvas.cpp PROPERTIES COMPILE_OPTIONS "-w")
set_source_files_properties(ui.c keyboard.c guide.c guide_lv.c PROPERTIES COMPILE_OPTIONS "-Os")   # pages, not pictures: smaller, so that there is room for more languages
set_source_files_properties(js/avatar_js.cpp PROPERTIES COMPILE_OPTIONS "-w;-Os")   # a lot of code, run now and then: smaller is quicker here
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-format-truncation -Wno-misleading-indentation)   # a line may hold a short if and what comes after it
target_link_libraries(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=esp_panic_handler")   # crash.c notes why before the chip starts again
target_link_libraries(${COMPONENT_LIB} INTERFACE "-u __wrap_lv_free_core" "-Wl,--wrap=lv_free_core" "-Wl,--wrap=lv_realloc_core")   # forget.c
target_link_libraries(${COMPONENT_LIB} INTERFACE "-u __wrap_lv_font_get_glyph_dsc_fmt_txt" "-Wl,--wrap=lv_font_get_glyph_dsc_fmt_txt" "-Wl,--wrap=lv_font_get_bitmap_fmt_txt")   # one_line.c
if(NOT IDF_TARGET STREQUAL "esp32s3")
    target_link_libraries(${COMPONENT_LIB} INTERFACE "-u __wrap_lv_draw_sw_fill" "-Wl,--wrap=lv_draw_sw_fill" "-Wl,--wrap=lv_draw_sw_image")   # plain.c draws the plain ones
endif()
