#pragma once

// Waveshare ESP32-S3-Touch-LCD-1.85 — 1.85" round QSPI TFT kit.
// 360x360 ST77916 (QSPI) + CST816 touch (own I2C bus) + TCA9554 IO expander
// at 0x20 (LCD and touch resets). QMI8658 IMU and PCF85063 RTC sit on the
// main I2C bus, unused here. PCM5101 I2S DAC + amp and an I2S mic, unused.
// Module is ESP32-S3R8 (8 MB OPI PSRAM) with 16 MB flash.
//
// Pins are from Waveshare's docs page (docs.waveshare.com/ESP32-S3-Touch-LCD-1.85)
// and its demos. V1, V2 and V2.1 boards run the same firmware.

#define BOARD_NAME           "Waveshare LCD 1.85"
#define BOARD_LOG_TAG        "LCD-1.85"

// ---- Display geometry (square framebuffer; the glass is a 360 round cut) ----
#define LCD_WIDTH            360
#define LCD_HEIGHT           360

// ---- QSPI display pins (ST77916) ----
#define LCD_CS               21
#define LCD_SCLK             40
#define LCD_SDIO0            46
#define LCD_SDIO1            45
#define LCD_SDIO2            42
#define LCD_SDIO3            41
#define LCD_TE               18    // unused: no tear-sync in this port
// LCD reset is expander EXIO2.

// ---- Backlight: GPIO high = on, LEDC PWM ----
#define LCD_BL                5

// ---- Main I2C bus (TCA9554, QMI8658, PCF85063) ----
#define IIC_SDA              11
#define IIC_SCL              10

// ---- Touch: CST816 on its own I2C bus (Wire1) ----
#define TP_SDA                1
#define TP_SCL                3
#define TP_INT                4
#define CST816_ADDR          0x15
// TP_RST is expander EXIO1.

// ---- IO expander (TCA9554, A0-A2 tied low) ----
// Bits are the schematic's 1-based EXIO numbers minus one.
#define IO_EXPANDER_ADDR     0x20
#define IOX_BIT_TP_RST       0     // EXIO1
#define IOX_BIT_LCD_RST      1     // EXIO2
#define IOX_BIT_SD_CS        2     // EXIO3 (SD D3 / CS)
// EXIO4 = RTC INT, EXIO5 = IMU INT2 (EXIO4 also carries IMU INT1 per the
// docs page): left as inputs. EXIO6-8 go to the header.

// ---- Battery: BAT_ADC on GPIO 8 (ADC1 CH7) behind a 3:1 divider ----
#define BAT_ADC_PIN           8
// Waveshare's demos compute mV * 3 / 0.966667 (their calibration offset).
#define BAT_VOLT_DIVIDER     (3.0f / 0.966667f)

// ---- Buttons ----
#define BTN_BACK_GPIO        0     // BOOT — primary, Space (PTT)
// The other key is the battery power switch and RESET is EN: no secondary or
// PWR-role button reaches the firmware.

// ---- Capability flags ----
#define BOARD_HAS_SECONDARY_BUTTON 0
#define BOARD_HAS_ROTATION         0
#define BOARD_HAS_IMU              0
#define BOARD_HAS_BATTERY          1
#define BOARD_HAS_IO_EXPANDER      1
