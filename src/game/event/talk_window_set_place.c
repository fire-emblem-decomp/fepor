#include "m2c/m2c_prelude.h"
#include "game/event/rect_record.h"
#include "game/proto/event_functions_apart.h"
#include "game/proto/ident_base.h"

// how wide an end of the frame is
#define END_WIDTH 50

// puts the frame of a talk window (RID_TW_U, D, L and R) to a place and gives it a WIDTH: the coloured area in it, its two ends, and the middle that is
// stretched between them. RectSpriteDraw works the lower and right edges out again when they are the same as the upper and left ones
void TalkWindowSetPlace(void *NAME, s32 X, s32 Y, s32 WIDTH) {
  RectTable80109490 *TABLE = IdentFind2(NAME);
  RectColor80109490 *FILL = (RectColor80109490 *)PORT_BPTR(RectShape80109490, TABLE->ITEMS[0]);
  RectSprite80109490 *SPRITE;

  PORT_WR16(s16, FILL->X, X + 2);
  PORT_WR16(s16, FILL->Y, Y + 2);
  PORT_WR16(s16, FILL->W, X + WIDTH - 4);
  PORT_WR16(s16, FILL->H, Y + 0x72);

  SPRITE = (RectSprite80109490 *)PORT_BPTR(RectShape80109490, TABLE->ITEMS[1]);
  PORT_WR16(s16, SPRITE->X1, X);
  PORT_WR16(s16, SPRITE->X0, X);
  PORT_WR16(s16, SPRITE->Y1, Y);
  PORT_WR16(s16, SPRITE->Y0, Y);

  SPRITE = (RectSprite80109490 *)PORT_BPTR(RectShape80109490, TABLE->ITEMS[2]);
  PORT_WR16(s16, SPRITE->X1, X + WIDTH - END_WIDTH);
  PORT_WR16(s16, SPRITE->X0, X + WIDTH - END_WIDTH);
  PORT_WR16(s16, SPRITE->Y1, Y);
  PORT_WR16(s16, SPRITE->Y0, Y);

  SPRITE = (RectSprite80109490 *)PORT_BPTR(RectShape80109490, TABLE->ITEMS[3]);
  PORT_WR16(s16, SPRITE->X0, X + END_WIDTH);
  PORT_WR16(s16, SPRITE->X1, X + WIDTH - END_WIDTH);
  PORT_WR16(s16, SPRITE->Y1, Y);
  PORT_WR16(s16, SPRITE->Y0, Y);
}
