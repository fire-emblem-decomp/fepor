#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/army.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#pragma use_lmw_stmw on

void AiFillArmyDanger(Unit802BB9C4Group *arg0);

u16 AiDangerAt(s8 x, s8 y);
u8 AiFillUnitDanger(void *u, u8 n);

#if defined(__MWERKS__) || !defined(__cplusplus)
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);
#endif

#define ABS(x) ((x) < 0 ? -(x) : (x))
static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

static inline u8 is_hostile(Unit802BB9C4 *UNIT, Unit802BB9C4 *OTHER) {
  u8 HOSTILE = ForceGetRelation(UNIT->GROUP, OTHER->GROUP) == RELATION_HOSTILE;
  return HOSTILE;
}

static inline u8 outside_map(s8 X, s8 Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) {
    RESULT = 1;
  }
  return RESULT;
}

// finds the place a warped unit goes to: the least dangerous tile in range of the staff from which it can get at the enemy
// nearest to an ally in danger. leaves the danger grid as the caster had it
u8 AiFindWarpTile(void *CASTER, Unit802BB9C4 *PASSENGER, s16 *OUT_X, s16 *OUT_Y) {
  u8 FACTIONS[8];
  Unit802BB9C4 *ENDANGERED;
  s32 i;
  Unit802BB9C4 *UNIT;
  u8 NEAREST;
  Unit802BB9C4 *ENEMY;
  s32 Y;
  s32 X;
  u16 LEAST_DANGER;
  u8 RANGE;
  s32 PLACE_Y;
  s32 PLACE_X;
  u8 ID;
  u16 DANGER;
  Map802D49F8 *MAP;

  MAP = &lbl_802D49F8;
  DANGER = 0;
  AiFillArmyDanger(PASSENGER->GROUP);
  ENDANGERED = NULL;
  FactionMaskForQuery(FACTIONS_OF_PHASE, FACTIONS);
  // DANGER stays 0 here, so this takes the last ally in any danger
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      if (!outside_map(UNIT->X, UNIT->Y) && !(UNIT->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED)) && AiDangerAt(UNIT->X, UNIT->Y) > DANGER) {
        ENDANGERED = UNIT;
      }
    }
  }
  if (ENDANGERED == NULL) {
    AiListThreats(CASTER);
    AiFillUnitDanger(CASTER, 0x9F);
    return 0;
  }
  // the enemy nearest to it
  AiMeasureMoves(ENDANGERED, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  NEAREST = 0xFF;
  ENEMY = NULL;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y << 6)] < 0) {
        continue;
      }
      if (lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y << 6)] != 0) {
        continue;
      }
      if (AiMustKeepOffTile(X, Y)) {
        continue;
      }
      ID = lbl_802D49F8.units[(s8)X + ((s8)Y << 6)];
      if (ID == 0) {
        continue;
      }
      UNIT = unit_by_id(ID);
      if (is_hostile(ENDANGERED, UNIT)) {
        if (MAP->PATH_STEPS[(s8)X + ((s8)Y << 6)] < NEAREST) {
          NEAREST = MAP->PATH_STEPS[(s8)X + ((s8)Y << 6)];
          ENEMY = UNIT;
        }
      }
    }
  }
  if (ENEMY == NULL) {
    AiListThreats(CASTER);
    AiFillUnitDanger(CASTER, 0x9F);
    return 0;
  }
  // the tiles the warped unit can get to it from in one move
  AiMeasureFrom(ENEMY->X, ENEMY->Y, PASSENGER, MAP_GRID_COST, -1);
  LEAST_DANGER = 0xFFFF;
  RANGE = UnitGetMagicRange(CASTER);
  for (PLACE_Y = lbl_802D49F8.MIN_Y; PLACE_Y <= lbl_802D49F8.MAX_Y - 1; PLACE_Y++) {
    for (PLACE_X = lbl_802D49F8.MIN_X; PLACE_X <= lbl_802D49F8.MAX_X - 1; PLACE_X++) {
      if (lbl_802D49F8.PATH_STEPS[(s8)PLACE_X + ((s8)PLACE_Y << 6)] < 0) {
        continue;
      }
      if (lbl_802D49F8.NO_STOP[(s8)PLACE_X + ((s8)PLACE_Y << 6)] != 0) {
        continue;
      }
      if (AiMustKeepOffTile(PLACE_X, PLACE_Y)) {
        continue;
      }
      if (lbl_802D49F8.units[(s8)PLACE_X + ((s8)PLACE_Y << 6)] != 0) {
        continue;
      }
      DANGER = AiDangerAt(PLACE_X, PLACE_Y);
      if (RANGE >= (s16)(ABS(PASSENGER->X - PLACE_X) + ABS(PASSENGER->Y - PLACE_Y)) && DANGER < LEAST_DANGER) {
        *OUT_X = PLACE_X;
        LEAST_DANGER = DANGER;
        *OUT_Y = PLACE_Y;
      }
    }
  }
  AiListThreats(CASTER);
  AiFillUnitDanger(CASTER, 0x9F);
  return LEAST_DANGER != 0xFFFF;
}
