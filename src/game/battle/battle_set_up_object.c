#include "m2c/m2c_prelude.h"
#include "game/battle/battle_reset.h"
#include "game/unit/unit_record.h"
#include "game/map/map_objects_list.h"
#include "game/battle/battle_record.h"
#include "game/map/map_grids.h"
#include "game/proto/battle_functions.h"
void UnitSetHP(void *UNIT, s32 HP);
void UnitSetPosition(void *UNIT, s32 X, s32 Y);
void MapMarkWeaponRange(void *MAP, s32 X, s32 Y, s32 NEAREST, s32 FURTHEST);
void MapUseOwnGrid(void *MAP, s32 GRID);

// sets up an attack on a map object, which stands in as a unit with the object's hp
void BattleSetUpObject(Battle8033AEAC *BATTLE, sptr UNIT, EvEntry80335B58 *TARGET) {
  battle_reset(BATTLE);
  BattleSideSetUnit(&BATTLE->sides[0], (void *)UNIT);
  BattleMakeObjectUnit(&BATTLE->sides[1].unit);
  BATTLE->sides[1].original = 0;
  // how far everything in reach of any weapon is
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  MapMarkWeaponRange(&lbl_802D49F8, BATTLE->sides[0].unit.UX, BATTLE->sides[0].unit.UY, 100, 15);
  BATTLE->dist = lbl_802D49F8.TAIL.DIST[TARGET->x + (TARGET->y << 6)];
  BATTLE->sides[1].unit.GAINS[STAT_HP] = TARGET->MAX_HP;
  UnitSetHP(&BATTLE->sides[1].unit, TARGET->HP);
  BATTLE->sides[1].unit.LINK = 0;
  UnitSetPosition(&BATTLE->sides[1].unit, (u8)TARGET->x, (u8)TARGET->y);
  BATTLE->flags |= BATTLE_MAP_OBJECT | BATTLE_ONE_SIDE;
  BattleSideTakeWeapon(&BATTLE->sides[0], BATTLE->dist, -1);
  BattleSideSetTerrain(&BATTLE->sides[0]);
}
