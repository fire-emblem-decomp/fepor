#include "m2c/m2c_prelude.h"
#include "game/gxcolor.h"
#include "game/text/text_colors.h"
#include "game/proto/text_color_get.h"
#pragma force_active off
#ifdef PORT_AURORA
#define PALETTE_MS() OSTicksToMilliseconds((u32)OSGetTick())
#else
#define PALETTE_MS() (OSGetTick() / ((*(u32 *)0x800000F8 / 4) / 1000))
#endif
#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
double sin(double);
#endif
extern GXColor TEXT_COLORS[];

// goes from 0 to 1 and back in 1.5 seconds
static inline f32 pulse(void) {
  f32 PHASE = PALETTE_MS() % 1500 / 1500.0f;
  f32 WAVE = sin(6.28318548f * PHASE);
  return 0.5f * WAVE + 0.5f;
}

#pragma push
#pragma force_active on
// a colour of the table by its number (TextColor)
GXColor *TextColorGet(u8 INDEX) {
  GXColor *COLOR = &TEXT_COLORS[INDEX];
  f32 BRIGHTNESS;

  switch (INDEX) {
  case TEXT_GREEN_PULSING:
  case TEXT_DARK_GREEN_PULSING:
    BRIGHTNESS = pulse();
    COLOR->r = 32.0f + 92.0f * BRIGHTNESS;
    COLOR->g = 160.0f + 92.0f * BRIGHTNESS;
    COLOR->b = 32.0f + 92.0f * BRIGHTNESS;
    break;
  case TEXT_DEEP_GREEN_PULSING:
    BRIGHTNESS = pulse();
    COLOR->r = 32.0f + 132.0f * BRIGHTNESS;
    COLOR->g = 120.0f + 132.0f * BRIGHTNESS;
    COLOR->b = 32.0f + 132.0f * BRIGHTNESS;
    break;
  }
  return COLOR;
}
#pragma pop
