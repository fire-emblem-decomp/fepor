#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row.h"
#include "game/proto/system_functions.h"
#include "game/ai/ai_row_record.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/unit/unit_record.h"

s8 UnitFindItemSlot(Unit802BB9C4 *arg0, void *arg1);
u8 UnitCanUseItem(Unit802BB9C4 *arg0, void *arg1);
void AiSetDecision(s32 arg0, u8 arg1, u8 arg2, Unit802BB9C4 *arg3, u8 arg4, u8 arg5, s8 arg6, s32 arg7, s32 arg8);

// row 502: uses an item on the tile the unit stands on, or after a move an earlier row has chosen
void AiRowUseItem(Unit802BB9C4 *UNIT) {
  void *ITEM;
  s8 SLOT;
  u8 X;
  u8 Y;

  ITEM = ItemGetByIID(PORT_BPTR(char, lbl_80375BA0->x14.name));
  if (UnitFindItemSlot(UNIT, ITEM) < 0 || !UnitCanUseItem(UNIT, ITEM)) {
    lbl_803353C0.done = 0;
  } else {
    SLOT = UnitFindItemSlot(UNIT, ITEM);
    X = UNIT->UX;
    Y = UNIT->UY;
    if (lbl_803353C0.done != 0) {
      lbl_802F99A8.MODE = MIND_USE;
      lbl_802F99A8.SSLOT = SLOT;
    } else {
      AiSetDecision(MIND_USE, X, Y, UNIT, X, Y, SLOT, 0, 0);
    }
  }
  next_row(UNIT);
}
