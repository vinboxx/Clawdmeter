# LCD-1.85 — `waveshare_lcd_185`

Hardware notes for this board. Shared firmware rules are in `firmware/CLAUDE.md`.

Waveshare ESP32-S3-Touch-LCD-1.85 (ST77916 QSPI TFT, 360×360 **round** IPS, CST816 touch). Module is ESP32-S3R8 (8 MB OPI PSRAM) with 16 MB flash. Pins are from Waveshare's docs page. Tested on one board; Waveshare says V1, V2 and V2.1 share firmware, which is why touch probes both buses.

## Hardware (critical pins)

- Display: **ST77916** over QSPI (CS 21, SCK 40, D0-D3 46/45/42/41; TE 18 unused). Backlight GPIO 5, LEDC PWM 5 kHz/8-bit. Reset is expander EXIO2, so the driver gets `GFX_NOT_DEFINED` and sends a software reset after `board_init()`'s hardware pulse.
- **Init table**: `st77916_init.h`, Waveshare's vendor sequence (the esp_lcd_st77916 table from their demos), generated into Arduino_GFX batch format. None of Arduino_GFX's own ST77916 tables (150 / 180 / hd18004c18) matches this panel. The tail adds COLMOD 0x55 (esp_lcd sets the pixel format itself, Arduino_GFX doesn't) and leaves INVON to `tftInit()` via `ips = true`. Multi-byte parameters (the E0/E1 gamma) must use `WRITE_C8_BYTES`: over QSPI `WRITE_COMMAND_8` + `WRITE_BYTES` is two frames, the second a pixel write, and the panel silently keeps its default gamma. No column offset, no MADCTL change: rotation 0 is upright with correct colours.
- Main I2C (SDA 11, SCL 10): TCA9554 @ 0x20, QMI8658, PCF85063 RTC.
- **TCA9554 @ 0x20**: EXIO1 TP_RST, EXIO2 LCD_RST, EXIO3 SD CS, EXIO4/5 RTC and IMU interrupts, EXIO6-8 to the header. Only EXIO1-3 are outputs. The driver is the LCD-2.1's (bus recovery before `Wire.begin()`, latch written before config).
- Touch: **CST816 @ 0x15 on its own bus** (`Wire1`, SDA 1, SCL 3), INT GPIO 4 (falling), reset EXIO1. No swap or mirror. If `Wire1` gets no ACK, `touch.cpp` falls back to the main bus, where some 1.85-family boards wire it. Auto-sleep is off (reg 0xFE = 1) so the first tap after idle isn't lost.
- Battery: BAT_ADC on GPIO 8 behind a 3:1 divider, scaled by Waveshare's 0.966667 calibration. Charging is unknowable; VBUS is reported present, as on the LCD-2.1.
- Buttons: BOOT (GPIO 0) only. The other key is the battery power switch and RESET is EN, so there is no PWR role: pair with the 5 s touch hold or from the app.
- Audio: PCM5101 I2S DAC + amp (DIN 47, LRCK 38, BCK 48) and an I2S mic, not wired up (sound is a no-op).
- Clock: app-fed like every board. The PCF85063 is populated but unused, so the clock is blank until the app connects after a reboot.

## Hardware status

Seen working on one ESP32-S3-Touch-LCD-1.85: boot (`info` answers `waveshare_lcd_185`), the panel upright with correct colours on the first flash, the meters and clock drawn inside the circle (framebuffer screenshot matched the glass), BLE pairing with the v2.7.2 macOS app (bonded, encrypted) and live usage with the clock, taps reaching Clawd. Not tested: the touch hold-to-pair gesture, touch coordinates at the edges, battery with a cell fitted.
