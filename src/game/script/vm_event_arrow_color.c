#include "m2c/m2c_prelude.h"
#include "game/gxcolor.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_arrows.h"
extern const GXColor lbl_8037AA00;

static inline void set_color(EventArrow *ARROW, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  GXColor COLOR = lbl_8037AA00;
  COLOR.r = RED;
  COLOR.g = GREEN;
  COLOR.b = BLUE;
  COLOR.a = ALPHA;
  EventArrowSetColor(&ARROW->COLOR, COLOR);
}

// script call EventArrowColor
s32 vm_EventArrowColor(void *ARROW, u8 r, u8 g, u8 b, u8 a) {
  set_color(EventArrowGet((sptr)ARROW), r, g, b, a);
  return 1;
}
