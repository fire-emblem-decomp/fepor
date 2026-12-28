#pragma force_active off
// opt_propagation off as in AiAttackWithNewWeapon, locals declared as the allocator needs (T first, BX before BY)
#include "m2c/m2c_prelude.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/item_functions.h"
#include "game/proto/army.h"
#include "game/proto/ai_attack_choice.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_ids.h"
#include "game/map/map_grids.h"
#include "game/proto/unit_stats.h"
#include "game/ai/ai_attack_functions.h"
#include "game/ai/ai_siege_target.h"
#pragma use_lmw_stmw on
#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *arg0, s32 arg1, s32 arg2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif

#ifdef __MWERKS__
u8 AiPlaceIsInRange(s32 x0, s32 y0, s32 x1, s32 y1, u8 range);
#else
s32 AiPlaceIsInRange(s16 x0, s16 y0, s16 x1, s16 y1, s16 range);
#endif

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

static inline u8 outside_map(s8 X, s8 Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) RESULT = 1;
  return RESULT;
}

static inline u8 min_range(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 max_range(ItemSlot *SLOT, Unit802BB9C4 *UNIT) {
  return SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

#pragma push
#pragma opt_propagation off
// attacks from one given tile, with the weapon and the target that score best
u8 AiAttackFromTile(Unit802BB9C4 *UNIT, s32 X, s32 Y) {
  AiSiegeTarget ATTACK;
  u8 FACTIONS[8];
  Unit802BB9C4 *TARGET;
  s32 BEST;
  Unit802BB9C4 *BEST_TARGET;
  Map802D49F8 *MAP;
  u8 BEST_X;
  u8 BEST_Y;
  u16 BEST_SLOT;
  s32 i;
  ItemSlot *SLOT;
  s32 j;

  BEST = 0x80000000;
  BEST_TARGET = NULL;
  MapFillGrid(&lbl_802D49F8, MAP_GRID_MOVE, -1);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
  MAP = &lbl_802D49F8;
  MAP->TAIL.DIST[(s8)X + ((s8)Y << 6)] = 0;
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (!UnitCanWield(UNIT, SLOT->ITEM)) {
      continue;
    }
    ATTACK.WEAPON = i;
    FactionMaskForQuery(FACTIONS_HOSTILE, FACTIONS);
    for (j = 1; j <= 0x9F; j++) {
      TARGET = unit_by_id(j);
      if (TARGET->PERSON == 0 || FACTIONS[TARGET->GROUP->FACTION] == 0) continue;
      if (!(u8)AiTargetIsInReach(UNIT, TARGET, SLOT)) continue;
      if (TARGET->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED)) continue;
      if (outside_map(TARGET->X, TARGET->Y)) continue;
      if (!AiPlaceIsInRange(X, Y, TARGET->X, TARGET->Y, max_range(SLOT, UNIT))) continue;
      AiMarkStrikeTiles(TARGET->X, TARGET->Y, min_range(SLOT), max_range(SLOT, UNIT), MAP_GRID_COST);
      ATTACK.UNIT = TARGET;
      if (!(u8)AiTryFromTile(UNIT, X, Y, &ATTACK)) continue;
      if (ATTACK.SCORE > BEST) {
        BEST = ATTACK.SCORE;
        BEST_X = ATTACK.X;
        BEST_Y = ATTACK.Y;
        BEST_SLOT = ATTACK.WEAPON;
        BEST_TARGET = ATTACK.UNIT;
      }
    }
  }
  if (BEST_TARGET != NULL) {
    UnitEquipWeapon(UNIT, BEST_SLOT);
    AiSetDecision(MIND_ATTACK, (s8)BEST_X, (s8)BEST_Y, BEST_TARGET, BEST_TARGET->X, BEST_TARGET->Y, BEST_SLOT, 0, 0);
    return 1;
  }
  return 0;
}
#pragma pop
