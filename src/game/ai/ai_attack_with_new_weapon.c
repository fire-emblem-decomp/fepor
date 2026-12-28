#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/ai/ai_siege_target.h"
#include "game/ai/ai_attack_functions.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/army.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
s32 abs(s32 v);
#endif

#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *, s32, s32);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *, s32);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

static inline u8 max_range(ItemSlot *SLOT, Unit802BB9C4 *UNIT) {
  return SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

static inline u32 max_range_word(ItemSlot *SLOT, Unit802BB9C4 *UNIT) {
  return SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

static inline u8 min_range(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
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

#pragma push
#pragma opt_propagation off
// sends a unit to attack with a weapon it doesn't carry, named by its item id
u8 AiAttackWithNewWeapon(StealTargetPredicate FILTER, void *NAME, s32 MODE, void *ARG3) {
  G802F99A8 *MIND = &lbl_802F99A8;
  Map802D49F8 *MAP = &lbl_802D49F8;
  AiSiegeTarget ATTACK;
  ItemSlot WEAPON;
  u8 FACTIONS[8];
  u8 DONE;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *TARGET;
  s32 DISTANCE;
  s32 BEST;
  Unit802BB9C4 *BEST_TARGET;
  u8 BEST_X;
  u8 BEST_Y;
  u16 BEST_WEAPON;
  s32 ID;

  MIND->MODE = MODE;
  BEST = 0x80000000;
  BEST_TARGET = NULL;
  UNIT = MIND->UNIT;
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y << 6)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  ItemSlotConstruct(&WEAPON);
  ItemSlotSetByIID(&WEAPON, NAME);
  ATTACK.WEAPON = WEAPON.ITEM->uidx;
  FactionMaskForQuery(FACTIONS_HOSTILE, FACTIONS);
  for (ID = 1; ID <= 0x9F; ID++) {
    TARGET = unit_by_id(ID);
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
    if (DISTANCE > UnitGetMove(UNIT) + (u8)max_range_word(&WEAPON, UNIT)) {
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
    if ((u8)AiFindNewWeaponTile(UNIT, &ATTACK) && ATTACK.SCORE > BEST) {
      BEST_X = ATTACK.X;
      BEST = ATTACK.SCORE;
      BEST_Y = ATTACK.Y;
      BEST_WEAPON = ATTACK.WEAPON;
      BEST_TARGET = ATTACK.UNIT;
    }
  }
  if (BEST_TARGET != NULL) {
    AiSetDecision(*(const u8 *)&MIND->MODE, BEST_X, BEST_Y, BEST_TARGET, BEST_TARGET->X, BEST_TARGET->Y, BEST_WEAPON, 0, 0);
  }
  DONE = *(const u8 *)&lbl_803353C0.done;
  ItemSlotDestroy(&WEAPON, -1);
  return DONE;
}
#pragma pop
