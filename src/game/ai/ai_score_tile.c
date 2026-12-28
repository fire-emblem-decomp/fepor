#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/ai/ai_attack_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ai_danger.h"
#include "game/system/database_tables.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on
#include "game/ai/ai_tile_offsets.h"

#ifdef PORT_GAME_SDK
s32 labs(s32);
#endif

static inline Unit802BB9C4 *unit_by_id(u8 id) {
  if (id) return &lbl_802BB9C4[id - 1];
  return NULL;
}

static inline u8 outside(s16 x, s16 y) {
  u8 r = 0;
  if (x < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < x || y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < y) r = 1;
  return r;
}

static inline u8 is_hostile(Unit802BB9C4 *a, Unit802BB9C4 *b) {
  return ForceGetRelation(a->GROUP, b->GROUP) == 1;
}

static inline s32 units_around(Unit802BB9C4 *UNIT, s32 X, s32 Y, s16 *NEIGHBOR_Y, s16 *NEIGHBOR_X) {
  s32 SCORE;
  Off8027C158 *PLACE;
  u8 id;

  PLACE = lbl_8027C158;
  SCORE = 0;
  for (; PLACE->dx != 0x7F; PLACE++) {
    *NEIGHBOR_X = X + PLACE->dx;
    *NEIGHBOR_Y = Y + PLACE->dy;
    if (outside(*NEIGHBOR_X, *NEIGHBOR_Y)) continue;
    id = lbl_802D49F8.units[(s8)*NEIGHBOR_X + ((s8)*NEIGHBOR_Y * 64)];
    if (id == 0) continue;
    if (is_hostile(UNIT, unit_by_id(id)) == 1) {
      SCORE -= PLACE->w;
    } else {
      SCORE += PLACE->w;
    }
  }
  return SCORE;
}

static inline s32 terrain_score(Unit802BB9C4 *UNIT, s8 X, s8 Y) {
  Tbl8037548C *TERRAIN = TerrainGet(lbl_802D49F8.terrain[X + Y * 64]);
  s32 SCORE;

  if (UnitTstSkill(UNIT->SKILLS, SID_FLY)) {
    SCORE = PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->d + PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->e;
    SCORE += PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->f;
    SCORE += PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->g;
  } else {
    SCORE = PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->a + PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->b;
    SCORE += PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->c;
    SCORE += PORT_BPTR(Tbl8037548CStats, TERRAIN->STATS)->g;
  }
  return SCORE >> 1;
}

static inline u8 min_range(ItemRec *ITEM) {
  return ITEM ? ITEM->COMBAT[5] : 0;
}

static inline u8 max_range(ItemRec *ITEM, Unit802BB9C4 *TARGET) {
  return ITEM ? ItemGetMaxRangeFor(ITEM, TARGET) : 0;
}

static inline s32 unanswered_bonus(Unit802BB9C4 *TARGET, s32 X, s32 Y) {
  s32 DISTANCE;
  ItemSlot *WEAPON;

  DISTANCE = (labs)(TARGET->X - X) + (labs)(TARGET->Y - Y);
  WEAPON = UnitGetWeapon(TARGET);
  if (WEAPON == NULL || DISTANCE < min_range(WEAPON->ITEM) || max_range(WEAPON->ITEM, TARGET) < DISTANCE) {
    return 8;
  }
  return 0;
}

// how good a tile is to attack from: 8 when the target can't strike back there, the terrain, the units around, less half the
// steps to it and less the danger on it
s32 AiScoreTile(Unit802BB9C4 *UNIT, s32 X, s32 Y, AiSiegeTarget *TARGET) {
  s32 SCORE;
  s16 NEIGHBOR_Y;
  s16 NEIGHBOR_X;

  SCORE = unanswered_bonus(TARGET->UNIT, X, Y);
  SCORE += terrain_score(UNIT, X, Y);
  SCORE += units_around(UNIT, X, Y, &NEIGHBOR_Y, &NEIGHBOR_X);
  SCORE += -(lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y * 64)] >> 1);
  SCORE -= ((u16)AiDangerAt(X, Y) >> 4) & 0xFFF;
  return SCORE;
}
