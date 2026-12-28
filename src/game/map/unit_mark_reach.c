#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/map/map_grids.h"
#include "game/map/map_objects_list.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *MAP, s32 GRID);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void MapSetClassCosts(Map802D49F8 *MAP, Unit802BB9C4Class *JOB);
void MapSetBlockingArmies(Map802D49F8 *MAP, Unit802BB9C4Group *ARMY);
void MapMeasureSteps(Map802D49F8 *MAP, s32 START_X, s32 START_Y, s32 LIMIT, s32 FLIES_THROUGH, s32 WALKS_THROUGH);

ItemRec *ItemGetByIndex(s32 INDEX);
void MapMarkWeaponRange(Map802D49F8 *MAP, u8 X, u8 Y, u8 MIN_RANGE, u8 MAX_RANGE);
u8 ItemGetMaxRange(ItemRec *ITEM);
void MapCutShooterRange(Map802D49F8 *MAP, s32 SHOOTER_X, s32 SHOOTER_Y, s32 FACING);

PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);

// what the unit could hit with the shooters it can get to, which only fire to one side
static inline void mark_shooters(EvList80335B58 *EVENTS) {
  EvEntry80335B58 *EVENT;
  s32 i;
  ItemRec *ITEM;
  u32 X;
  u32 Y;
  u8 MIN_RANGE;
  EVENT = EVENTS->entries;
  for (i = 0; i < MapObjectsCount(EVENTS); EVENT++, i++) {
    if (EVENT->type == MAP_EVENT_SHOOTER && lbl_802D49F8.MOVE_STEPS[EVENT->x + EVENT->y * 64] >= 0 && EVENT->SHOTS != 0) {
      ITEM = ItemGetByIndex(EVENT->ITEM);
      MIN_RANGE = ITEM->COMBAT[ITEM_MIN_RANGE];
      Y = ((const u8 *)EVENT)[1];
      X = ((const u8 *)EVENT)[0];
      MapMarkWeaponRange(&lbl_802D49F8, X, Y, MIN_RANGE, ItemGetMaxRange(ITEM));
      MapCutShooterRange(&lbl_802D49F8, (u8)EVENT->x, (u8)EVENT->y, EVENT->arg);
    }
  }
}

static inline void search_moves(Unit802BB9C4 *UNIT) {
  u8 X;
  u8 Y;

  Y = UNIT->UY;
  X = UNIT->UX;
  MapMeasureSteps(&lbl_802D49F8, X, Y, UnitGetMove(UNIT), 0, 0);
}

// works out where a unit can go this turn and what it can strike from there, for the coloured tiles
void UnitMarkReach(Unit802BB9C4 *UNIT) {
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
  MapSetClassCosts(&lbl_802D49F8, UNIT->CLASS);
  MapSetBlockingArmies(&lbl_802D49F8, UNIT->GROUP);
  search_moves(UNIT);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
  if (UnitTstSkill(UNIT->SKILLS, SID_SHOOT)) {
    mark_shooters(&MAP_OBJECTS);
  }
  UnitMarkStrikes(UNIT);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
}
