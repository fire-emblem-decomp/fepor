#include "m2c/m2c_prelude.h"
#include "game/map/game_state.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions_apart.h"
#ifdef __MWERKS__
typedef struct { u8 BITS; } Flags;
typedef struct { void *ITEM; u32 x; } Ent;
typedef struct { u8 pad[0x1BC]; u8 SKILLS[0x30]; Ent KEYS[4]; } Obj;

// the same as UnitFindKeyFor for a mask given by address
s32 UnitFindKey(Obj *UNIT, Flags *WANTED) {
  s32 i;
  Flags OPENS;
  if (UnitTstSkill(UNIT->SKILLS, SID_KEY0)) {
    return -2;
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_KEY50) && lbl_8033A708.GOLD >= 50) {
    return -2;
  }
  for (i = 0; i < 4; i++) {
    if (UNIT->KEYS[i].ITEM == NULL) break;
    KeyGetKind((u8 *)&OPENS, (uptr)UNIT->KEYS[i].ITEM);
    if ((u8)(OPENS.BITS & WANTED->BITS)) {
      return i;
    }
  }
  return -1;
}
#else
s32 UnitFindKey(Unit802BB9C4 *UNIT, const u8 *WANTED) {
  if (UnitTstSkill(UNIT->SKILLS, SID_KEY0) ||
      (UnitTstSkill(UNIT->SKILLS, SID_KEY50) && lbl_8033A708.GOLD >= 50)) {
    return -2;
  }
  for (s32 i = 0; i < 4 && UNIT->ITEMS[i + 4].ITEM != NULL; i++) {
    u8 KIND;
    KeyGetKind(&KIND, (uptr)UNIT->ITEMS[i + 4].ITEM);
    if (KIND & *WANTED) return i;
  }
  return -1;
}
#endif
