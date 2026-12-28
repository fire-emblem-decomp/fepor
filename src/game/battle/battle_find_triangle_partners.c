#include "m2c/m2c_prelude.h"
#include "game/unit/unit_lists.h"
#include "game/battle/battle_record.h"
#include "game/item/item_ids.h"
#include "game/item/item_slot.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_ids.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_stats.h"
#pragma use_lmw_stmw on

u8 MapCanStepTo(Map802D49F8 *MAP, s32 FROM_X, s32 FROM_Y, s32 TO_X, s32 TO_Y);
PORT_C_ENTRY void MapUseOwnGrid(Map802D49F8 *MAP, s32 GRID);
PORT_C_ENTRY void MapFillGrid(Map802D49F8 *MAP, u32 GRID, u16 VALUE);
void MapMarkWeaponRange(Map802D49F8 *MAP, s32 X, s32 Y, u8 NEAREST, s32 FURTHEST);

#define PARTNERS 3

static inline u8 y_of(Unit802BB9C4 *UNIT) {
  return UNIT->UY;
}

static inline u8 min_range(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 item_kind(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->TYPE : ITEM_KIND_NONE;
}

static inline u8 max_range(ItemSlot *SLOT, Unit802BB9C4 *UNIT) {
  return SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

// on which side of the line from FROM to TO the target is
static inline s32 side_of(Unit802BB9C4 *FROM, Unit802BB9C4 *TO, Battle8033AEAC *BATTLE) {
  s8 TARGET_DX;
  s8 TARGET_DY;
  s8 EDGE_X;
  s8 EDGE_Y;
  TARGET_DX = BATTLE->sides[1].unit.UX - FROM->UX;
  TARGET_DY = BATTLE->sides[1].unit.UY - FROM->UY;
  EDGE_X = TO->UX - FROM->UX;
  EDGE_Y = TO->UY - FROM->UY;
  return EDGE_X * TARGET_DY - EDGE_Y * TARGET_DX;
}

static inline u8 is_inside(Unit802BB9C4 **UNITS, Battle8033AEAC *BATTLE) {
  s32 SIDES[3];
  s32 i;
  for (i = 0; i < 3; i++) {
    SIDES[i] = side_of(UNITS[i], UNITS[(i + 1) % 3], BATTLE);
  }
  if (SIDES[0] == 0 && SIDES[1] == 0) return 0;
  if (SIDES[0] <= 0 && SIDES[1] <= 0 && SIDES[2] <= 0) return 1;
  if (SIDES[0] >= 0 && SIDES[1] >= 0 && SIDES[2] >= 0) return 1;
  return 0;
}

// checks for a triangle attack of the player's units. with SID_TRI_A three promoted partners with melee weapons stand next
// to the target, with SID_TRI_B three archers have it in range and inside the triangle they form. each of the three must be
// free to act. the attacker's two partners go into the battle
PORT_C_ENTRY s32 BattleFindTrianglePartners(Battle8033AEAC *BATTLE) {
  Unit802BB9C4 *NEXT;
  s32 COUNT;
  Unit802BB9C4 *NEXT_ARCHER;
  Unit802BB9C4 *UNIT;
  s32 i;
  ItemSlot *WEAPON;
  s32 PARTNER;
  s32 ARCHERS;
  Unit802BB9C4 *UNITS[PARTNERS];
  Unit802BB9C4 *ARCHER;
  s32 j;

  if (BATTLE->sides[0].unit.GROUP->FACTION != FACTION_PLAYER) {
    return 0;
  }
  if (UnitTstSkill(BATTLE->sides[0].unit.SKILLS, SID_TRI_A)) {
    UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first;
    COUNT = 0;
    while (UNIT != NULL) {
      NEXT = UNIT->NEXT;
      if (UnitTstSkill(UNIT->SKILLS, SID_TRI_A) && COUNT < PARTNERS) {
        UNITS[COUNT++] = UNIT;
      }
      UNIT = NEXT;
    }
    if (COUNT < PARTNERS) {
      return 0;
    }
    for (i = 0; i < PARTNERS; i++) {
      if (UNITS[i]->FLAGS & UNIT_NOT_SHOWN) return 0;
      if (UNITS[i]->ST.SLEEP) return 0;
      if (UNITS[i]->ST.PARALYSE) return 0;
      if (!UnitTstSkill(UNITS[i]->SKILLS, SID_HIGHER)) return 0;
      if (UnitGetDistance(UNITS[i], &BATTLE->sides[1].unit) != 1) return 0;
      if (!MapCanStepTo(&lbl_802D49F8, UNITS[i]->UX, y_of(UNITS[i]), BATTLE->sides[1].unit.UX, BATTLE->sides[1].unit.UY)) return 0;
      WEAPON = UnitGetWeapon(UNITS[i]);
      if (WEAPON == NULL || WEAPON->ITEM == NULL) return 0;
      if (min_range(WEAPON) > 1) return 0;
    }
  } else if (UnitTstSkill(BATTLE->sides[0].unit.SKILLS, SID_TRI_B)) {
    ARCHER = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first;
    ARCHERS = 0;
    while (ARCHER != NULL) {
      NEXT_ARCHER = ARCHER->NEXT;
      if (UnitTstSkill(ARCHER->SKILLS, SID_TRI_B) && ARCHERS < PARTNERS) {
        UNITS[ARCHERS++] = ARCHER;
      }
      ARCHER = NEXT_ARCHER;
    }
    if (ARCHERS < PARTNERS) {
      return 0;
    }
    for (j = 0; j < PARTNERS; j++) {
      if (UNITS[j]->FLAGS & UNIT_NOT_SHOWN) return 0;
      if (UNITS[j]->ST.SLEEP) return 0;
      if (UNITS[j]->ST.PARALYSE) return 0;
      WEAPON = UnitGetWeapon(UNITS[j]);
      if (WEAPON == NULL || WEAPON->ITEM == NULL) return 0;
      if (item_kind(WEAPON) != ITEM_KIND_BOW) return 0;
      MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
      MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
      MapMarkWeaponRange(&lbl_802D49F8, UNITS[j]->UX, y_of(UNITS[j]), min_range(WEAPON), max_range(WEAPON, UNITS[j]));
      if (lbl_802D49F8.REACH[(s8)BATTLE->sides[1].unit.UX + ((s8)BATTLE->sides[1].unit.UY << 6)] == 0) return 0;
    }
    if (!is_inside(UNITS, BATTLE)) {
      return 0;
    }
  } else {
    return 0;
  }
#ifndef __MWERKS__
  // an attacker that is none of the three would write behind the two
  if (BATTLE->sides[0].original != UNITS[0] && BATTLE->sides[0].original != UNITS[1] && BATTLE->sides[0].original != UNITS[2]) {
    return 0;
  }
#endif
  PARTNER = 0;
  for (i = 0; i < PARTNERS; i++) {
    if (UNITS[i] != BATTLE->sides[0].original) {
      BATTLE->TRIANGLE_PARTNERS[PARTNER++] = UNITS[i];
    }
  }
  return 1;
}
