#include "m2c/m2c_prelude.h"

void DrawMenuGlow(s32 X, s32 Y, s32 WIDTH, s32 COLOR, s32 DARK, s32 BRIGHT, s32 PULSE);

// the bright bar behind the item the hand is on, X and Y are the corner of its row. it pulses while the bag has the input
void BagDrawRowPanel(void *BAG, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 HAS_INPUT) {
  DrawMenuGlow(X + (WIDTH >> 1), Y + (HEIGHT >> 1), WIDTH, 0x18, 0x19, 0x4C, HAS_INPUT);
}
