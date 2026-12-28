#include "m2c/m2c_prelude.h"
#include "game/ai/ai_siege_target.h"
#include "game/proto/ai_functions.h"
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/army.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_attack_functions.h"
#pragma use_lmw_stmw on
#pragma cplusplus on

// an item that exists only while the function runs
struct Ref {
  ItemSlot SLOT;
  Ref() { ItemSlotConstruct(&SLOT); }
  ~Ref() { ItemSlotDestroy(&SLOT, -1); }
};
extern "C" {

#ifdef PORT_GAME_SDK
s32 abs(s32 v);
#endif

}

static inline u8 max_range(Ref *ITEM, Unit802BB9C4 *UNIT) {
  return ITEM->SLOT.ITEM ? ItemGetMaxRangeFor(ITEM->SLOT.ITEM, UNIT) : 0;
}

static inline u8 min_range(Ref *ITEM) {
  return ITEM->SLOT.ITEM ? ITEM->SLOT.ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline s32 distance(s8 AX, s8 AY, s8 BX, s8 BY) {
  return (abs)(AX - BX) + (abs)(AY - BY);
}

static inline u8 outside_map(s8 X, s8 Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) {
    RESULT = 1;
  }
  return RESULT;
}

// finds the best attack with a weapon the unit doesn't carry, named by its item id. it uses the reach that is already
// marked on the map
extern "C" u8 AiFindNewWeaponAttack(StealTargetPredicate FILTER, char *NAME, AiSiegeTarget *BEST, s32 MODE) {
  AiSiegeTarget ATTACK;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *TARGET;
  s32 ID;
  s32 DISTANCE;
  lbl_802F99A8.MODE = MODE;
  UNIT = lbl_802F99A8.UNIT;
  BEST->SCORE = 0x80000000;
  BEST->UNIT = 0;
  Ref WEAPON;
  u8 FACTIONS[8];
  ItemSlotSetByIID(&WEAPON.SLOT, NAME);
  ATTACK.WEAPON = WEAPON.SLOT.ITEM->uidx;
  FactionMaskForQuery(FACTIONS_HOSTILE, FACTIONS);
  for (ID = 1; ID <= 0x9F; ID++) {
    if ((u8)ID != 0) {
      TARGET = &lbl_802BB9C4[(u8)ID - 1];
    } else {
      TARGET = 0;
    }
    if (TARGET->PERSON == NULL) {
      continue;
    }
    if (!FACTIONS[TARGET->GROUP->FACTION]) {
      continue;
    }
    if (!(u8)FILTER(TARGET)) {
      continue;
    }
    DISTANCE = distance(UNIT->X, UNIT->Y, TARGET->X, TARGET->Y);
    if (DISTANCE > UnitGetMove(UNIT) + max_range(&WEAPON, UNIT)) {
      continue;
    }
    if (TARGET->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED)) {
      continue;
    }
    if (outside_map(TARGET->X, TARGET->Y)) {
      continue;
    }
    // the tiles the target can be hit from
    AiMarkStrikeTiles(TARGET->X, TARGET->Y, min_range(&WEAPON), max_range(&WEAPON, UNIT), MAP_GRID_COST);
    ATTACK.UNIT = TARGET;
    if ((u8)AiFindNewWeaponTile(UNIT, &ATTACK) && ATTACK.SCORE > BEST->SCORE) {
      BEST->X = ATTACK.X;
      BEST->Y = ATTACK.Y;
      BEST->WEAPON = ATTACK.WEAPON;
      BEST->UNIT = ATTACK.UNIT;
      BEST->SCORE = ATTACK.SCORE;
    }
  }
  return BEST->UNIT != NULL;
}
