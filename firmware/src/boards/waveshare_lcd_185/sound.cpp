#include "../../hal/sound_hal.h"

// LCD-1.85: a PCM5101 I2S DAC and amplifier drive the speaker (DIN 47,
// LRCK 38, BCK 48), but the audio path isn't wired up in this port, so every
// sound HAL call is a no-op.

void sound_hal_init(void) {}
void sound_hal_tick(void) {}
void sound_hal_chime(void) {}
void sound_hal_tune(float, int) {}
