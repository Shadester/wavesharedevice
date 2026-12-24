# CLAUDE.md

Arduino project for Waveshare ESP32-S3-Touch-LCD-3.5-C.

## Device (probed over USB with esptool)

- Chip: ESP32-S3 (QFN56) rev v0.2, dual core 240MHz, Wi-Fi + BT 5 LE
- Flash: 16MB, PSRAM: 8MB, crystal 40MHz
- USB: native USB-Serial/JTAG, VID `0x303A` PID `0x1001`
- Port (macOS): `/dev/cu.usbmodem1101`
- Board: Waveshare ESP32-S3-Touch-LCD-3.5-C (SKU 30934; base model SKU 30733). "-C" = Camera model (user-confirmed). Has onboard OV5640 camera, so camera pins below apply.

## Hardware (from Waveshare docs + GitHub demo)

- Display: 3.5" IPS 320x480, ST7796 over SPI
- Touch: FT6336 capacitive, I2C
- I/O expander: TCA9554 at I2C `0x20`. LCD reset is expander pin 1 (not a GPIO). Toggle high-low-high with delays.
- Power: AXP2101. IMU: QMI8658. RTC: PCF85063. Audio codec: ES8311 (mic + MX1.25 speaker header).
- microSD: 1-bit SD_MMC. Camera header: OV5640/OV2640. Buttons: BOOT, RESET, PWR.

### Board label (photo of back, user-supplied)

Label confirms: ESP32-S3-Touch-LCD-3.5-C, Touch FT6336, Display ST7796, 16MB flash, 8MB PSRAM, QMI8658, PCF85063, ES8311, AXP2101, TCA9554, microSD, **onboard OV5640 camera** (fixed, not a header module), mic, speaker, USB-C, PWR/RST/BOOT buttons. Board sits in a black case. No revision (V1/V2) printed on label.

2x16 header, left to right (GPIO numbers):
- Top: 5V, GND, 19, 20, 11, 10, 9, 17, 18, 0, RST, PWR, SCL, SDA, GND, 3V3
- Bottom: BAT, GND, 21, 38, 39, 40, 41, 42, 45, 46, 47, 48, TX, RX, GND, 3V3

Header GPIOs 9/10/11 (SD), 17/18/21/38-42/45-48 (camera) are shared with onboard SD and camera. Not free when those are used. Free-looking: 19, 20 (USB D-/D+ on ESP32-S3, avoid), 0 (BOOT strapping).

### Verified pins (from `08_gfx_helloworld.ino`)

| Signal | GPIO |
|---|---|
| LCD SCLK | 5 |
| LCD MOSI | 1 |
| LCD MISO | 2 |
| LCD DC | 3 |
| LCD CS | none (-1) |
| LCD RST | none (-1), via TCA9554 pin 1 |
| LCD backlight | 6 |
| I2C SDA | 8 |
| I2C SCL | 7 |

Shared I2C bus (SDA 8, SCL 7) carries: TCA9554 `0x20`, FT6336 touch, AXP2101, QMI8658, PCF85063, ES8311, camera SCCB.

Touch: no INT/RST GPIO in demo. Polled via `TouchDrvFT6X36` (`touch.begin(Wire, FT6X36_SLAVE_ADDRESS)`). Shares expander pin 1 reset with LCD.

microSD (SD_MMC, 1-bit, `SD_MMC.setPins(11, 10, 9)`, `SD_MMC.begin("/sdcard", true)`):

| CLK | CMD | D0 |
|---|---|---|
| 11 | 10 | 9 |

Audio ES8311 (I2S; I2C addr macro `ES8311_ADDRRES_0` from `es8311.h`; no PA enable pin in demo):

| MCLK | BCLK | LRCK | DOUT (record) | DIN (playback) |
|---|---|---|---|---|
| 12 | 13 | 15 | 16 | 14 |

Camera (OV5640/OV2640, PWDN/RESET unused): XCLK 38, SIOD 8, SIOC 7, D0-D7 = 45, 47, 48, 46, 42, 40, 39, 21, VSYNC 17, HREF 18, PCLK 41.

PMU init (AXP2101, needed for camera demo): VBUS min 4.36V, VBUS max 1500mA, BLDO1 1500mV, BLDO2 2800mV, enable both. Libs: `XPowersLib`.

Pins above come from example sketches 03, 04, 07, 08, 11. Not verified against schematic. Audio DIN/DOUT labels from demo comments (DOUT=record, DIN=playback) look swapped vs ESP32 convention. Check before use.

## Build

- Core: `esp32:esp32` **3.3.11** (vendor tested version)
- FQBN (vendor, `.github/product.json`):
  `esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,FlashMode=qio,PartitionScheme=app3M_fat9M_16MB,USBMode=hwcdc,CDCOnBoot=cdc`
- Compile: `arduino-cli compile --fqbn <FQBN> .`
- Upload: `arduino-cli upload -p /dev/cu.usbmodem1101 --fqbn <FQBN> .`
- `arduino-cli board list` misdetects as "ESP32 Family Device" / "Ozobot DRVKit". Ignore.
- Upload fails? Hold BOOT, tap RESET.
- Serial baud 115200.

## Device state

- Runs **Rouse** v2.0.1, a free but closed-source ESP32 bedside alarm clock (radio, weather, photos, noise, alarms). No GitHub repo. Site: https://rouseclock.com/ , Hackaday: https://hackaday.io/project/207295-rouse-an-esp32-alarm-clock-with-radio-and-weather . Installed via web installer (Chrome/Edge) or esptool, FULL image at 0x0. Firmware has a web UI (hostname `rouse`), settings export `rouse-settings.json`. Can be reinstalled from the site, so the backup is a convenience, not the only copy.
- Backup contains Wi-Fi credentials and settings in flash. Treat as private. Never upload or commit.
- Other repos using this board (not Rouse): https://github.com/peoteo/The-iclock , https://github.com/DadaSauce/Waveshare_S3_35 , https://github.com/atrociouslyterrific/esp32-s3-touch-lcd-3.5c (Arduino sketches for exactly the -C) , https://github.com/MIP01/esp32s3-lcd3.5 , https://github.com/HermannBjorgvin/Clawdmeter/pull/305 (-C support PR), https://github.com/Keralots/BambuHelper (Bambu printer monitor)
- atrociouslyterrific repo has 3 sketches: `hello_touch` (screen/touch test, start here), `recorder` (camera + IMU to SD), `bloop_room` (virtual pet). Pins in each sketch's `board.h`. Needs GFX Library for Arduino >= 1.6.9 (older fails on esp32 core >= 3.3.6), SensorLib, TCA9554, XPowersLib. SD must be FAT32 (not exFAT). No license stated.
- Community gotchas (from Clawdmeter PR #305, unverified on our unit): ST7796 needs SPI mode 0 (Arduino_GFX default mode 3 is ignored). First I2C transaction after `Wire.begin()` can fail, so retry expander writes. FT6336 touch at I2C `0x38`, polled, no INT/RST. LCD Wizard (https://lcdwizard.com/boards/waveshare-touch-lcd-35) claims LCD reset = TCA9554 pin 0, Waveshare demo uses pin 1. Check schematic.
- Not this board (different panel): 3.5B uses AXS15231B QSPI display. Repos for 3.5B (waveshareteam/ESP32-S3-Touch-LCD-3.5B, mctainsh/WaveshareRtkServer) need driver changes.
- Serial log shows Wi-Fi join (home network), weather fetch, views: radio, weather, photos. Flashing anything erases it.
- Full 16MB flash backup: `backup/factory_16MB.bin` (gitignored, sha256 `9dc735168d25761a476e29bf8eb0f0bffd8e770fc9c61f631e1009399b3f5063`). Local only. Back up again before flashing.
- Backup/restore must use `--no-stub`. Default stub flasher fails around offset 0x36000 ("Serial data stream stopped").
  - Backup: `esptool --port /dev/cu.usbmodem1101 --no-stub read-flash 0 0x1000000 backup/factory_16MB.bin` (~5 min)
  - Restore: `esptool --port /dev/cu.usbmodem1101 --no-stub write-flash 0 backup/factory_16MB.bin` (~5 min, verified once)
  - esptool path: `~/Library/Arduino15/packages/esp32/tools/esptool_py/*/esptool`
- No battery installed (checked 2026-12-02 with `battery_probe/battery_probe.ino`: AXP2101 reports `isBatteryConnect=0`, VBUS 5.16V). Board is USB powered only. No battery-backed features. RTC (PCF85063) has no backup cell either, unverified.
- `battery_probe/`: tiny sketch printing AXP2101 battery/VBUS status each second. Needs `XPowersLib` (installed, 0.3.3). Arduino core installed: esp32 3.3.12 (vendor tested 3.3.11).

## Screen and touch orientation (measured 2026-12-13 in the ESP-IDF project `../aisdevice/`, same board; not yet checked with the Arduino GFX / LVGL stack)

- Native frame: 320x480 portrait. Upright with the **USB-C port at the bottom**. Raw FT6336 touch in this frame: top-left ~(0,0), bottom-right ~(319,479). No mirroring needed for touch.
- Display (ST7796 via `esp_lcd`): BGR element order, colour invert on, and **mirror_x = true** at the default rotation, otherwise text is mirrored left-right.
- LVGL 9 hardware rotation (`lv_display_set_rotation`, `sw_rotate` off): the `esp_lvgl_port` flips panel swap_xy/mirror and `lv_display_get_horizontal/vertical_resolution` swap. No CPU cost. `LV_DISPLAY_ROTATION_NONE` = USB-C bottom, `LV_DISPLAY_ROTATION_90` = USB-C on the **left** (confirmed upright), `ROT_270` = USB-C on the right and `ROT_180` = USB-C at the top (the user reported rotation correct in all four holds, 2026-12-13).
- **Touch rotation trap:** LVGL's `indev_pointer_proc` rotates pointer coordinates itself for rotated displays and expects the native 320x480 frame. A touch driver must report raw native coordinates. Rotating in the driver too double-rotates (symptom: dragging in y moves x in landscape, taps hit the wrong spot).
- IMU: QMI8658 at I2C `0x6B` (WHO_AM_I reg 0 = 0x05). CTRL1 0x02 = 0x40, CTRL2 0x03 = 0x06 (2 g, 125 Hz), CTRL7 0x08 = 0x01, accel XYZ int16 LE at 0x35, 16384 LSB/g. Portrait with USB-C at the bottom reads **x = -1 g**: sensor +x points toward the USB-C end. The sign of y was inferred, not measured: with the table in `aisdevice/main/orient.c (touch in main/touch.c)` (`pick()`: x<0 NONE, x>0 180, y>0 ROT_90, y<0 ROT_270) all four orientations were reported correct by the user (portrait and USB-left checked first, the rest reported fixed later).

## Libraries

- Display: `Arduino_GFX_Library` (ST7796 via `Arduino_ESP32SPI`), `TCA9554`
- UI: LVGL **9** Each sketch keeps own `lv_conf.h`.
- Vendor bundles libs in `examples/arduino/libraries/` of the repo. Copy into sketchbook `libraries`.

## References

- Repo (examples 01-14: audio, AXP2101, camera, ES8311, RTC, IMU, SD, GFX, LVGL): https://github.com/waveshareteam/ESP32-S3-Touch-LCD-3.5
- Docs: https://docs.waveshare.com/ESP32-S3-Touch-LCD-3.5
- Wiki: https://www.waveshare.com/wiki/ESP32-S3-Touch-LCD-3.5
- Resources page: https://docs.waveshare.com/ESP32-S3-Touch-LCD-3.5/Resources-And-Documents
- Schematic V1: https://files.waveshare.com/wiki/ESP32-S3-Touch-LCD-3.5/ESP32-S3-Touch-LCD-3.5-Schematic.pdf
- Schematic V2: https://files.waveshare.com/wiki/ESP32-S3-Touch-LCD-3.5/ESP32-S3-Touch-LCD-3.5_Rev2.0.pdf
- 2D/3D files: https://files.waveshare.com/wiki/ESP32-S3-Touch-LCD-3.5/ESP32-S3-Touch-LCD-3.5-2Dand3D.zip
- Datasheets: [ESP32-S3](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf), [TRM](https://documentation.espressif.com/esp32-s3_technical_reference_manual_en.pdf), [ST7796S](https://files.waveshare.com/wiki/common/ST7796S_Datasheet.pdf), [FT6336U](https://files.waveshare.com/wiki/common/FT6336U_Datasheet.pdf), [AXP2101](https://files.waveshare.com/wiki/common/X-power-AXP2101_SWcharge_V1.0.pdf), [ES8311](https://files.waveshare.com/wiki/common/ES8311.DS.pdf), [ES8311 guide](https://files.waveshare.com/wiki/common/ES8311.user.Guide.pdf), [QMI8658](https://files.waveshare.com/wiki/common/QMI8658C.pdf), [PCF85063](https://files.waveshare.com/wiki/common/PCF85063A.pdf)
- Tools: [Flash_download_tool](https://dl.espressif.com/public/flash_download_tool.zip), [Image2Lcd](https://files.waveshare.com/wiki/common/Image2Lcd2.9.zip)

## Open questions

- Board revision V1 vs V2 unknown. Per Waveshare, both share the same programs, so demo pins are valid either way. V2 differences are hardware only: TF card detect, 4-layer PCB, battery reverse protection + warning LED, RF/ESD changes, PWR button pull-up. Waveshare says revision is identified by the back label. Our label photo shows no V1/V2 mark. If TF-detect pin matters, check V2 schematic.

## Rules

- Never push to a remote without explicit permission.
