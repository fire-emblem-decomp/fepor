#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_lists.h"

#include "game/battle/breakable_unit.h"

extern s8 lbl_803764C8;
extern s8 lbl_803764C9;

// makes the stand-in unit for a map object: an empty person and an empty class with 100 hp as its limit
void BattleMakeObjectUnit(Unit802BB9C4 *UNIT) {
  if (lbl_803764C8 == 0) {
    PersonInit(&lbl_8033BB70);
    lbl_803764C8 = 1;
  }
  if (lbl_803764C9 == 0) {
    ClassInit((u8 *)(&lbl_8033BBD4));
    lbl_803764C9 = 1;
  }
  {
    u16 WEAKNESS = lbl_8033BBD4.KINDS;
    lbl_8033BBD4.UCAPS[STAT_HP] = 100;
    lbl_8033BBD4.KINDS = WEAKNESS | 0x1000;
    UnitTracesClear(WEAKNESS);
  }
  UNIT->PERSON = &lbl_8033BB70;
  UNIT->CLASS = &lbl_8033BBD4;
  UNIT->GROUP = (Unit802BB9C4Group *)lbl_802D4744;
}
