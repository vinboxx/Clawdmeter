#include "../../hal/display_hal.h"
#include "board.h"
#include "st77916_init.h"
#include <Arduino.h>
#include <Arduino_GFX_Library.h>

// ST77916 360x360 IPS TFT over QSPI. Reset is expander EXIO2, pulsed in
// board_init(), so the driver gets GFX_NOT_DEFINED and sends a software reset
// before the init table. The panel needs Waveshare's own init sequence
// (st77916_init.h), not one of Arduino_GFX's ST77916 tables. ips = true makes
// tftInit() end with INVON, as the vendor table does.
//
// No in-panel brightness: the backlight is LEDC PWM on GPIO 5, which keeps
// the idle fade smooth.

static Arduino_DataBus*  bus = nullptr;
static Arduino_ST77916*  gfx = nullptr;

void display_hal_init(void) {
    bus = new Arduino_ESP32QSPI(
        LCD_CS, LCD_SCLK, LCD_SDIO0, LCD_SDIO1, LCD_SDIO2, LCD_SDIO3);
    gfx = new Arduino_ST77916(
        bus, GFX_NOT_DEFINED, 0 /* rotation */, true /* ips */,
        LCD_WIDTH, LCD_HEIGHT, 0, 0, 0, 0,
        st77916_lcd185_init_operations, sizeof(st77916_lcd185_init_operations));
}

void display_hal_begin(void) {
    if (!gfx->begin()) Serial.println(BOARD_LOG_TAG " display begin failed");
    gfx->fillScreen(0x0000);
    ledcAttach(LCD_BL, 5000 /* Hz */, 8 /* bits */);
    ledcWrite(LCD_BL, 200);
}

void display_hal_set_brightness(uint8_t level) {
    if (gfx) ledcWrite(LCD_BL, level);
}

void display_hal_draw_bitmap(int32_t x, int32_t y, int32_t w, int32_t h,
                             const uint16_t* pixels) {
    if (gfx) gfx->draw16bitRGBBitmap(x, y, (uint16_t*)pixels, w, h);
}

void display_hal_tick(void) {
    // No rotation on this board.
}

void display_hal_round_area(int32_t* x1, int32_t* y1, int32_t* x2, int32_t* y2) {
    // A TFT takes any window; no alignment needed.
    (void)x1; (void)y1; (void)x2; (void)y2;
}
