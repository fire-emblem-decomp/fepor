#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item_functions.h"
#include "game/map/game_state.h"

static inline s32 is_set(void *x) {
  return x ? 1 : 0;
}

static inline s32 find_key(u8 *CURSOR, s32 WANTED) {
  u8 MASK = WANTED;
  s32 I;
  u8 BUF[4];

  if (UnitTstSkill(CURSOR + PORT_OFFSET(Unit802BB9C4, SKILLS), SID_KEY0)) {
    return -2;
  }
  if (UnitTstSkill(CURSOR + PORT_OFFSET(Unit802BB9C4, SKILLS), SID_KEY50) && lbl_8033A708.GOLD >= 50) {
    return -2;
  }
  for (I = 0; I < 4; I++, CURSOR += sizeof(ItemSlot)) {
    ItemSlot *SLOT = (ItemSlot *)(CURSOR + PORT_OFFSET_IDX(Unit802BB9C4, ITEMS, 4));
    if (!is_set(SLOT->ITEM)) {
      break;
    }
    KeyGetKind(BUF, (uptr)SLOT->ITEM);
    if ((u8)(BUF[0] & MASK)) {
      return I;
    }
  }
  return -1;
}

// the item slot of a key that opens what WANTED names, -1 without one, -2 when the unit needs none. SID_KEY50 opens for 50
// gold
s32 UnitFindKeyFor(Unit802BB9C4 *UNIT, s32 WANTED) {
  return find_key((u8 *)UNIT, WANTED);
}
