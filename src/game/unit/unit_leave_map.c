#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_map_model.h"
#include "game/unit/unit_record_names.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on
void ForceRemoveUnit(Unit802BB9C4Group *, Unit802BB9C4 *);
void ForceAddUnitFirst(UnitList802D4744 *, Unit802BB9C4 *);
void ForceAddUnit(UnitList802D4744 *, Unit802BB9C4 *);
void UnitSetPosition(Unit802BB9C4 *, u8, u8);

void UnitClear(Unit802BB9C4 *, s32);
UnitList802D4744 *ForceGet(s32);
u8 GroupGetFaction(Unit802BB9C4Group *);
Unit802BB9C4Group *UnitGetGroup(Unit802BB9C4 *);
u32 FlagsTest(s32 *FLAGS, s32 BITS);
void FlagsSet(s32 *FLAGS, s32 BITS);
void UnitSetLink(Unit802BB9C4 *UNIT, Unit802BB9C4 *LINKED);
void FlagsClear(s32 *FLAGS, s32 BITS);
Unit802BB9C4 *UnitGetLink(Unit802BB9C4 *);
u8 UnitGetX(Unit802BB9C4 *);
u8 UnitGetY(Unit802BB9C4 *);
u32 *UnitGetFlags(Unit802BB9C4 *);
void UnitTransferToForceFirst(Unit802BB9C4 *, s32);
#include "game/proto/unit_breakup.h"
void UnitLeaveMap(Unit802BB9C4 *);

static inline UnitList802D4744 *unit_list(s32 INDEX) { return &lbl_802D4744[INDEX]; }
static inline u8 faction_of(Unit802BB9C4Group *GROUP) { return GROUP->FACTION; }
static inline Unit802BB9C4Group *group_of(Unit802BB9C4 *UNIT) { return UNIT->GROUP; }
static inline u32 has_flag(u32 *FLAGS, u32 BITS) { return *FLAGS & BITS; }
static inline void set_flag(u32 *FLAGS, u32 BITS) { *FLAGS |= BITS; }
static inline void set_link(Unit802BB9C4 *UNIT, Unit802BB9C4 *LINKED) { UNIT->LINK = LINKED; }
static inline void clear_flag(u32 *FLAGS, u32 BITS) { *FLAGS &= ~BITS; }
static inline Unit802BB9C4 *link_of(Unit802BB9C4 *UNIT) { return UNIT->LINK; }
static inline u8 x_of(Unit802BB9C4 *UNIT) { return UNIT->UX; }
static inline u8 y_of(Unit802BB9C4 *UNIT) { return UNIT->UY; }
static inline u32 *flags_of(Unit802BB9C4 *UNIT) { return &UNIT->FLAGS; }

static inline void put_down(Unit802BB9C4 *UNIT, u8 X, u8 Y) {
  Unit802BB9C4 *PASSENGER;

  PASSENGER = link_of(UNIT);
  clear_flag(flags_of(UNIT), UNIT_CARRIES);
  clear_flag(flags_of(PASSENGER), UNIT_CARRIED);
  set_link(UNIT, NULL);
  set_link(PASSENGER, NULL);
  UnitSetPosition(PASSENGER, X, Y);
  set_flag(flags_of(PASSENGER), UNIT_ACTED);
}

// puts a unit at the front of a list. what it drops stays marked only while it is an enemy
static inline void move_to_list(Unit802BB9C4 *UNIT, s32 FACTION) {
  switch (FACTION) {
  case FACTION_PLAYER:
  case FACTION_THIRD:
  case FACTION_BROTHER:
    UnitClearDrops(UNIT);
    break;
  }
  ForceRemoveUnit(group_of(UNIT), UNIT);
  ForceAddUnitFirst(unit_list(FACTION), UNIT);
}

// put_down and move_to_list once more, as they are inside each other: with the small functions of the unit record as calls
static inline void put_down_1(Unit802BB9C4 *UNIT, u8 X, u8 Y) {
  Unit802BB9C4 *PASSENGER;

  PASSENGER = UnitGetLink(UNIT);
  FlagsClear((s32 *)UnitGetFlags(UNIT), UNIT_CARRIES);
  FlagsClear((s32 *)UnitGetFlags(PASSENGER), UNIT_CARRIED);
  UnitSetLink(UNIT, NULL);
  UnitSetLink(PASSENGER, NULL);
  UnitSetPosition(PASSENGER, X, Y);
  FlagsSet((s32 *)UnitGetFlags(PASSENGER), UNIT_ACTED);
}

static inline void move_to_list_1(Unit802BB9C4 *UNIT, s32 FACTION) {
  switch (FACTION) {
  case FACTION_PLAYER:
  case FACTION_THIRD:
  case FACTION_BROTHER:
    UnitClearDrops(UNIT);
    break;
  }
  ForceRemoveUnit(UnitGetGroup(UNIT), UNIT);
  ForceAddUnitFirst(ForceGet(FACTION), UNIT);
}

static inline void leave_map_2(Unit802BB9C4 *UNIT) {
  Unit802BB9C4 *LINKED;

  if (UnitGetLink(UNIT) != NULL) {
    if (FlagsTest((s32 *)UnitGetFlags(UNIT), UNIT_CARRIES)) {
      LINKED = UnitGetLink(UNIT);
      UnitBreakup(UNIT, UnitGetX(UNIT), UnitGetY(UNIT));
      UnitLeaveMap(LINKED);
    } else if (FlagsTest((s32 *)UnitGetFlags(UNIT), UNIT_CARRIED)) {
      LINKED = UnitGetLink(UNIT);
      UnitBreakup(LINKED, UnitGetX(UNIT), UnitGetY(UNIT));
      UnitLeaveMap(LINKED);
    }
  }
  UnitFreeModel((Anim_8004B3D8 *)UNIT, 1);
  if (GroupGetFaction(UnitGetGroup(UNIT)) == FACTION_PLAYER) {
    UnitTransferToForceFirst(UNIT, FACTION_ABSENT);
    FlagsSet((s32 *)UnitGetFlags(UNIT), UNIT_LEFT);
  } else {
    ForceRemoveUnit(UnitGetGroup(UNIT), UNIT);
    UnitClear(UNIT, -1);
    ForceAddUnit(ForceGet(FACTION_FREE), UNIT);
  }
}

static inline void leave_map_1(Unit802BB9C4 *UNIT) {
  Unit802BB9C4 *LINKED;

  if (link_of(UNIT) != NULL) {
    if (has_flag(UnitGetFlags(UNIT), UNIT_CARRIES)) {
      LINKED = link_of(UNIT);
      put_down_1(UNIT, UnitGetX(UNIT), UnitGetY(UNIT));
      leave_map_2(LINKED);
    } else if (has_flag(UnitGetFlags(UNIT), UNIT_CARRIED)) {
      LINKED = link_of(UNIT);
      put_down_1(LINKED, UnitGetX(UNIT), UnitGetY(UNIT));
      leave_map_2(LINKED);
    }
  }
  UnitFreeModel((Anim_8004B3D8 *)UNIT, 1);
  if (faction_of(group_of(UNIT)) == FACTION_PLAYER) {
    move_to_list_1(UNIT, FACTION_ABSENT);
    set_flag(UnitGetFlags(UNIT), UNIT_LEFT);
  } else {
    ForceRemoveUnit(group_of(UNIT), UNIT);
    UnitClear(UNIT, -1);
    ForceAddUnit(unit_list(FACTION_FREE), UNIT);
  }
}

// takes a unit off the map. a unit it carries, or that carries it, is put down on its tile and leaves too. units of the
// player wait in the absent list, the record of any other unit becomes free
void UnitLeaveMap(Unit802BB9C4 *UNIT) {
  Unit802BB9C4 *LINKED;

  if (link_of(UNIT) != NULL) {
    if (has_flag(flags_of(UNIT), UNIT_CARRIES)) {
      LINKED = link_of(UNIT);
      put_down(UNIT, x_of(UNIT), y_of(UNIT));
      leave_map_1(LINKED);
    } else if (has_flag(flags_of(UNIT), UNIT_CARRIED)) {
      LINKED = link_of(UNIT);
      put_down(LINKED, x_of(UNIT), y_of(UNIT));
      leave_map_1(LINKED);
    }
  }
  UnitFreeModel((Anim_8004B3D8 *)UNIT, 1);
  if (faction_of(group_of(UNIT)) == FACTION_PLAYER) {
    move_to_list(UNIT, FACTION_ABSENT);
    set_flag(flags_of(UNIT), UNIT_LEFT);
  } else {
    ForceRemoveUnit(group_of(UNIT), UNIT);
    UnitClear(UNIT, -1);
    ForceAddUnit(unit_list(FACTION_FREE), UNIT);
  }
}
