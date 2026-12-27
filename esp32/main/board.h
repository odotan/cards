/*
 * board.h - the wires that the drivers of a family of boards need when they are built. Which board it is, what it has and the wires that
 * differ within a family: boards.h, boards.c.
 *
 * ESP32-S3: Guition JC3636W518 ("1.8 inch round screen QSPI 360x360, ESP32-S3, 8 MB PSRAM, 16 MB flash").
 * Pins checked against the seller's own zip (JC3636W518EN): the demo's pincfg.h and the schematic.
 * They also agree with the community setups (clowrey/esphome-guition-360x360-jc3636w518,
 * patrick3399/esphome_components, LovyanGFX LGFX_JC3636W518.hpp).
 * The seller has two board versions: version 1 (I2S microphone, Espressif's default screen settings) and
 * version 2 (PDM microphone, its own screen settings). One firmware runs on both: see boardver.c.
 *
 * ESP32-C3: ESP32-2424S012 ("1.28 inch round screen 240x240, ESP32-C3, 4 MB flash"). Pins: esp32-2424S012C.json in
 * github.com/rzeldent/platformio-espressif32-sunton at e49cbfed, and Ofir's board, which ran small-puck-test-1 on 2026-12-26.
 */
#pragma once
#include "driver/gpio.h"

/* The page that every screen is laid out on, whatever the glass has (boards.h) */
#define LCD_W               360
#define LCD_H               360

#if CONFIG_IDF_TARGET_ESP32C3
/* Screen: GC9A01, 240 x 240, one data wire; it has no reset wire of its own */
#define LCD_SPI_HOST        SPI2_HOST
#define LCD_PIN_SCLK        GPIO_NUM_6
#define LCD_PIN_D0          GPIO_NUM_7
#define LCD_PIN_CS          GPIO_NUM_10
#define LCD_PIN_DC          GPIO_NUM_2
#define LCD_PCLK_HZ         (80 * 1000 * 1000)
#else
/* Screen: ST77916, 360 x 360, quad SPI */
#define LCD_SPI_HOST        SPI2_HOST
#define LCD_PIN_SCLK        GPIO_NUM_9
#define LCD_PIN_D0          GPIO_NUM_11
#define LCD_PIN_D1          GPIO_NUM_12
#define LCD_PIN_D2          GPIO_NUM_13
#define LCD_PIN_D3          GPIO_NUM_14
#define LCD_PIN_CS          GPIO_NUM_10
#define LCD_PIN_RST         GPIO_NUM_47
#define LCD_PIN_BL          GPIO_NUM_15
#define LCD_PCLK_HZ         (40 * 1000 * 1000)

/* Microphone: MSM261 on I2S (version 1), or PDM with WS as its clock (version 2, where the demo leaves
   the I2S clock pin unused). */
#define MIC_PIN_WS          GPIO_NUM_45
#define MIC_PIN_BCLK        GPIO_NUM_42
#define MIC_PIN_DIN         GPIO_NUM_46

/* Headphone jack: PCM5100A DAC, used for the click wheel's click (click.c). MUTE low = silent. */
#define DAC_PIN_WS          GPIO_NUM_16
#define DAC_PIN_BCLK        GPIO_NUM_18
#define DAC_PIN_MCLK        GPIO_NUM_21
#define DAC_PIN_DOUT        GPIO_NUM_17
#define DAC_PIN_MUTE        GPIO_NUM_48

/* SD card: SD-MMC. Wired for 4 bits (D1 1, D2 6, D3 5); the puck uses 1 bit, which is plenty for a seed file. */
#define SD_PIN_CLK          GPIO_NUM_3
#define SD_PIN_CMD          GPIO_NUM_4
#define SD_PIN_D0           GPIO_NUM_2
#endif
