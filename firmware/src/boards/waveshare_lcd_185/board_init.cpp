#include "board.h"
#include "io_expander.h"
#include <Arduino.h>
#include <Wire.h>

// Clear the main I2C bus, start it, set up the expander, then pulse the LCD
// and touch resets (both are expander pins). This MUST happen before
// display_hal_begin() and touch_hal_init(), or the ST77916 and CST816 stay in
// reset. The display driver gets no reset pin (GFX_NOT_DEFINED) and sends a
// software reset after this hardware one.
extern "C" void board_init(void) {
    // The expander keeps its latch through an ESP32 reset and may be stuck
    // mid-transaction (io_expander_recover_bus()).
    if (!io_expander_recover_bus()) Serial.println(BOARD_LOG_TAG " I2C: SDA/SCL held low after bus recovery");
    Wire.begin(IIC_SDA, IIC_SCL);
    io_expander_init();

    io_expander_set(IOX_BIT_LCD_RST, false);
    io_expander_set(IOX_BIT_TP_RST, false);
    delay(10);
    io_expander_set(IOX_BIT_LCD_RST, true);
    io_expander_set(IOX_BIT_TP_RST, true);
    delay(50);   // CST816 needs ~50 ms after reset before I2C
}
