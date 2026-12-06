#include "../../hal/imu_hal.h"

// A QMI8658 is populated on the main I2C bus, but the panel has no rotation
// path in this port. Orientation is fixed; rotation stays at 0.

void    imu_hal_init(void) {}
void    imu_hal_tick(void) {}
uint8_t imu_hal_rotation_quadrant(void) { return 0; }
