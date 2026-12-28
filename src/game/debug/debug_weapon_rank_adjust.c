#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/item/item_ids.h"
#include "game/proto/unit_functions.h"
#include "game/proto/map_functions.h"
#include "game/system/pad_record.h"

struct Item8029447C;
// left and right change the weapon experience of the unit, in steps of 8 with x held
s32 DebugWeaponRankAdjust(struct Item8029447C *SELF, MenuProc *MENU, MenuItemProc *ITEM) {
  Unit802BB9C4 *UNIT = UnitAtCursor();
  u8 KIND = ITEM->W.SOURCE_INDEX;
  s32 RANK = UnitGetWeaponRank(UNIT, KIND);
  s32 STEP = 1;
  u32 KEYS;
  if (PLAYER_PAD->held & PAD_KEY_X) STEP = 8;
  KEYS = PLAYER_PAD->rep;
  if (KEYS & PAD_ANY_LEFT) RANK -= STEP;
  if (KEYS & PAD_ANY_RIGHT) RANK += STEP;
  if (RANK < 0) RANK = 0;
  if (RANK > WEAPON_RANK_S) RANK = WEAPON_RANK_S;
  UNIT->RANK[KIND] = RANK;
  return 0;
}
