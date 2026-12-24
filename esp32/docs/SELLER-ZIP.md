# The seller's JC3636W518 zip

`JC3636W518EN.zip` from Guition (JCZN), 141,893,851 bytes, SHA-256
e79aa4c7ff37a95988afa211290501e8beeed878c91f22c89e8d663999860145. Unpacked: 3,353 files, 407 MB.
Read as data only; nothing in it was run.

| Folder | What is in it | Useful for the puck |
|---|---|---|
| User precautions.txt | One line: for AIDA64 use, only folder 1 matters | No |
| 1-Instructions | The spec PDF again, `aida_remote_1.85.rslcd` (an AIDA64 screen layout, XML), and an MJPEG conversion tool for Windows (exe and dll, 106 MB) | No |
| 2-Program Example | Two Arduino demos (version 1 and 2) with `pincfg.h`, the screen driver setup, LVGL 8.3.11, Espressif's ESP32_Display_Panel 0.1.4 and ESP32_IO_Expander 0.0.2, plus two text files of screen start-up commands (the panel maker's BOE V1.7 list) | **Yes, the most useful part**: pins, the screen's start-up settings for both versions, touch registers, color inversion |
| 3-Specification | The spec PDF (9 pages: ST77916 screen, CST816 touch, 360 x 360 IPS, 5 V, about 180 mA, 58 x 58 x 11 mm, Qi wireless charging, AIDA64 setup) and the screen's outline drawing | Confirms chips and size |
| 4-Chip manual | Datasheets: TI PCM5100A (the headphone sound chip) and Espressif ESP32-S3R8 | Reference |
| 5-Dimension | Two product photos and `JC3636W518_V1.0 Structural diagram.DWG` (AutoCAD) | For a case later |
| 6-Schematic diagram | Five PDF pages: USB-C and SD card, ESP32-S3, sound chip, screen, Qi charging | **Yes**: confirms every pin, the MSM261 microphone, the SD card's 4 data lines, USB-C straight to the ESP32 |
| 7-User's manual | "Getting started" PDF (16 pages): installing Arduino and the ESP32 boards, a hello-world | No |
| 8-Tool | Two Windows tools as RAR archives: a serial monitor (sscom32) and a network test tool | No |
| 9-Burn | Espressif's Flash Download Tool 3.9.3 for Windows, its picture instructions, and two factory firmware files | **Yes**: the factory files bring back the AIDA64 software if wanted |

## What the puck takes from it

- **Pins: all match** the puck's `main/board.h` (screen 9-14, CS 10, reset 47, backlight 15; touch 7, 8,
  interrupt 41, reset 40; microphone 45, 42, 46; sound chip 16, 17, 18, mute 48; SD 2, 3, 4).
- **Two board versions.** The version 1 demo uses Espressif's default ST77916 settings and an I2S microphone.
  The version 2 demo sends its own settings and leaves the microphone's clock pin unused (a PDM microphone).
  The puck's first settings came from a community copy that differed from both, so the puck now uses the seller's,
  with one firmware file per version, and finds the microphone kind by itself.
- **Touch:** the CST816 is read from register 0x02, as the puck does.
- **Screen commands:** 0x02 before a command and 0x32 before pixels, as the puck does; colors inverted.
- **Flashing:** the seller flashes one file at address 0x0 with Espressif's Windows tool (chip ESP32-S3, USB,
  QIO, 80 MHz). The puck's file goes in the same way, or from Chrome with Espressif's browser flasher.
- The SD card is wired for 4 data lines; the puck uses 1, which is plenty.

## Files that couldn't be opened here

- Two `.rar` archives in 8-Tool (no RAR tool on this computer; they are Windows programs anyway).
- The AutoCAD drawing `.DWG` in 5-Dimension (no CAD viewer here).
- Windows programs (`.exe`, `.dll`) in 1-Instructions and 9-Burn: not opened or run, on purpose.
- The two factory firmware `.bin` files: machine code, readable only as bytes. Both are whole-flash images
  that start at 0x0.
