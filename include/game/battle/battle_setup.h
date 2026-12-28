// the setup the battle entries (BattleSetUpUnits, BattleSetUpSides) run before a strike exchange: two targets, the map distance and the item choice
#ifndef GAME_BATTLE_SETUP_H
#define GAME_BATTLE_SETUP_H

#include "game/battle/battle_reset.h"
#include "game/battle/battle_target.h"
#include "game/map/map_grids.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/proto/battle_functions.h"

PORT_C_BEGIN
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
void MapMarkWeaponRange(Map802D49F8 *M, u8 X, u8 Y, u8 ARG3, u8 ARG4);
PORT_C_END

static inline void battle_setup(Battle8033AEAC *BATTLE, const Tgt801A9EB0 *ATTACKER, const Tgt801A9EB0 *DEFENDER) {
  void *ITEM;

  battle_reset(BATTLE);
  BattleSideSetUnit(&BATTLE->sides[0], ATTACKER->UNIT);
  BattleSideSetUnit(&BATTLE->sides[1], DEFENDER->UNIT);
  UnitSetPosition(&BATTLE->sides[0].unit, (s8)ATTACKER->X, (s8)ATTACKER->Y);
  UnitSetPosition(&BATTLE->sides[1].unit, (s8)DEFENDER->X, (s8)DEFENDER->Y);
  MapUseOwnGrid(&lbl_802D49F8, 6);
  MapMarkWeaponRange(&lbl_802D49F8, BATTLE->sides[0].unit.UX, BATTLE->sides[0].unit.UY, 0x64, 0xF);
  ITEM = ATTACKER->ITEM;
  BATTLE->dist = lbl_802D49F8.TAIL.DIST[BATTLE->sides[1].unit.X + (BATTLE->sides[1].unit.Y << 6)];
  if (ITEM == NULL) {
    if (ATTACKER->ANY_SLOT == 0) {
      BattleSideTakeWeapon(&BATTLE->sides[0], BATTLE->dist, (s8)ATTACKER->WEAPON_SLOT);
    } else {
      BattleSideTakeItem(&BATTLE->sides[0], (s8)ATTACKER->WEAPON_SLOT);
    }
  } else {
    BattleSideArmWithItem(&BATTLE->sides[0], ITEM);
    if (*ItemGetFlags(ITEM) & ITEM_SHOOTER) {
      if (*ItemGetFlags(BattleSideGetWeapon(&BATTLE->sides[0])) & (ITEM_WEAPON | ITEM_MAGIC | ITEM_STAFF | ITEM_TOOL | ITEM_MAGSW)) {
        BATTLE->flags |= BATTLE_SHOOTER;
        ItemSlotClear(BattleSideGetWeapon(&BATTLE->sides[1]));
      }
    }
  }
  if (DEFENDER->ITEM == NULL) {
    if (DEFENDER->ANY_SLOT == 0) {
      BattleSideTakeWeapon(&BATTLE->sides[1], BATTLE->dist, (s8)DEFENDER->WEAPON_SLOT);
    } else {
      BattleSideTakeItem(&BATTLE->sides[1], (s8)DEFENDER->WEAPON_SLOT);
    }
  } else {
    BattleSideArmWithItem(&BATTLE->sides[1], DEFENDER->ITEM);
  }
  BattleSideDisarmAtLongRange(&BATTLE->sides[1], &BATTLE->sides[0]);
  if (ATTACKER->ON_TILE != 0) {
    BattleSideSetTerrain(&BATTLE->sides[0]);
  }
  if (DEFENDER->ON_TILE != 0) {
    BattleSideSetTerrain(&BATTLE->sides[1]);
  }
}

#endif
