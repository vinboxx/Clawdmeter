#include "../../hal/touch_hal.h"
#include "board.h"
#include <Arduino.h>
#include <Wire.h>

// Minimal CST816 reader, same register layout as the LCD-2.1's CST820:
//   reg 0x02: low nibble = finger count; 0x03/0x04 = X hi/lo; 0x05/0x06 = Y hi/lo
// Read only when TP_INT has fired. TP_RST is expander EXIO1, pulsed in
// board_init().
//
// Waveshare documents touch on its own bus (SDA 1, SCL 3: Wire1), and that
// is where it answered on the tested board. Some 1.85-family boards put it on
// the main bus (SDA 11, SCL 10) instead, so if Wire1 gets no ACK the driver
// probes the main bus, which board_init() already started.

static TwoWire* bus = &Wire1;
static volatile bool touch_data_ready = false;
static bool     touch_pressed = false;
static uint16_t touch_x = 0;
static uint16_t touch_y = 0;

static void IRAM_ATTR touch_isr(void) { touch_data_ready = true; }

static bool read_chip_id(TwoWire* w, uint8_t* id) {
    w->beginTransmission(CST816_ADDR);
    w->write(0xA7);
    if (w->endTransmission(false) != 0 ||
        w->requestFrom((uint8_t)CST816_ADDR, (uint8_t)1) != 1) return false;
    *id = w->read();
    return true;
}

static void touch_poll(void) {
    bus->beginTransmission(CST816_ADDR);
    bus->write(0x02);
    if (bus->endTransmission(false) != 0 ||
        bus->requestFrom((uint8_t)CST816_ADDR, (uint8_t)5) != 5) {
        touch_pressed = false;
        return;
    }
    uint8_t fingers = bus->read() & 0x0F;
    uint8_t xH = bus->read(), xL = bus->read();
    uint8_t yH = bus->read(), yL = bus->read();
    if (fingers == 0 || fingers > 5) { touch_pressed = false; return; }

    uint16_t px = ((uint16_t)(xH & 0x0F) << 8) | xL;
    uint16_t py = ((uint16_t)(yH & 0x0F) << 8) | yL;
    touch_x = px >= LCD_WIDTH  ? LCD_WIDTH - 1  : px;
    touch_y = py >= LCD_HEIGHT ? LCD_HEIGHT - 1 : py;
    touch_pressed = true;
}

void touch_hal_init(void) {
    Wire1.begin(TP_SDA, TP_SCL, 400000);
    uint8_t id = 0;
    if (read_chip_id(&Wire1, &id)) {
        Serial.printf("Touch CST816 ID=0x%02X on its own bus\n", id);
    } else if (read_chip_id(&Wire, &id)) {
        bus = &Wire;
        Wire1.end();
        Serial.printf("Touch CST816 ID=0x%02X on the main bus\n", id);
    } else {
        Serial.println("Touch init failed (no ACK @ 0x15 on either bus)");
    }

    // Disable auto-sleep: asleep, the CST816 stops raising INT and the first
    // tap after idle would be swallowed (as on the LCD-1.54). 0xFE nonzero =
    // stay on.
    bus->beginTransmission(CST816_ADDR);
    bus->write(0xFE);
    bus->write(0x01);
    bus->endTransmission();

    pinMode(TP_INT, INPUT_PULLUP);
    attachInterrupt(TP_INT, touch_isr, FALLING);
}

void touch_hal_read(uint16_t* x, uint16_t* y, bool* pressed) {
    // CST8xx pulses INT while a finger is down and stops on lift, so poll once
    // more after the last pulse to observe the release.
    if (touch_data_ready || touch_pressed) {
        touch_data_ready = false;
        touch_poll();
    }
    *x = touch_x;
    *y = touch_y;
    *pressed = touch_pressed;
}
