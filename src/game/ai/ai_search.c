#include "game/byte_pointer_vtbl.h"
#include "game/ai/ai_event_probe_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/steal_target_filters.h"
#include "game/map/visitor_obj.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/window_and_item_vtbl.h"
#include "game/proto/map_functions.h"
#include "game/proto/army.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/event_runner.h"
#include "game/proto/ai_phase.h"
#include "game/proto/ai_search.h"
#include "game/proto/ai_update_hurt.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"
#include "game/map/map_objects_list.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
extern s16 lbl_8027C560[][2];
static void tu_pool_lbl_8027C5C4(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "IID_TREASUREKEY";
  P[29] = "IID_DOORKEY";
  P[30] = "IID_ROBBERSKEY";
  P[31] = "IID_SILENCE";
  P[32] = "IID_SLEEP";
  P[33] = "IID_BERSERK";
}

/* tu file AiFindBreakable */
#pragma push
// tu gap rodata
#pragma use_lmw_stmw on

#include "game/map/map_grids.h"

// the tiles up to three steps from one, lbl_8027C560 ends with 0x7FFF
typedef struct Off { s16 X; s16 Y; } Off;

// what the searches of this file leave out, the FLAGS of AiFindLock and its neighbours
#define SKIP_ENEMY_TILES 0x1
#define SKIP_NEAR_ENEMIES 0x2
#define SKIP_CHESTS 0x4
#define SKIP_DOORS 0x8
// closed doors are no obstacle on the way
#define THROUGH_DOORS 0x100

typedef struct Unit800FE858 Unit800FE858;
void AiMeasureThroughWeakDoors(Unit800FE858 *ARG0, s32 ARG1, s32 ARG2);

static inline u8 outside_map(int X, int Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) {
    RESULT = 1;
  }
  return RESULT;
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

static inline int coordinate_sum(int BASE, int OFFSET) { return BASE + OFFSET; }

static inline s32 coordinate_sum_short(s32 BASE, s16 DELTA) { return BASE + DELTA; }

// the enemies within three tiles of a place
static inline int enemies_near(int X, int Y) {
  int COUNT;
  Off *TILE;
  int NEAR_X;
  int NEAR_Y;
  u8 ID;
  COUNT = 0;
  for (TILE = (Off *)lbl_8027C560; TILE->X != 0x7FFF; TILE++) {
    NEAR_X = TILE->X;
    NEAR_X = coordinate_sum(X, NEAR_X);
    NEAR_Y = coordinate_sum_short(Y, TILE->Y);
    if (!outside_map(NEAR_X, NEAR_Y)) {
      ID = lbl_802D49F8.units[(s8)NEAR_X + ((s8)NEAR_Y * 64)];
      if (ID != 0) {
        if ((u8)AiTargetIsEnemy(unit_by_id(ID))) {
          COUNT++;
        }
      }
    }
  }
  return COUNT;
}

static inline void find_breakable(EvList80335B58 *EVENTS, u32 *SKIP_NEAR, int *BEST_X, int *BEST_Y, int *X, int *Y, int *INDEX, s16 *BEST_OUT, s16 **CELL, EvEntry80335B58 **ENTRY) {
  (*ENTRY) = EVENTS->entries;
  (*BEST_OUT) = 0x7FFF;
  for ((*INDEX) = 0; (*INDEX) < MapObjectsCount(EVENTS); (*ENTRY)++, (*INDEX)++) {
    if ((*ENTRY)->type == MAP_EVENT_FRAGILE && (*ENTRY)->HP != 0) {
      (*Y) = (*ENTRY)->y;
      (*X) = (*ENTRY)->x;
      (*CELL) = &lbl_802D49F8.PATH_STEPS[(*X) + ((*Y) * 64)];
      if (*(*CELL) >= 0) {
        if (*SKIP_NEAR != 0) {
          if (enemies_near((*X), (*Y)) != 0) continue;
        }
        if (*(*CELL) < (*BEST_OUT)) {
          (*BEST_OUT) = *(*CELL);
          *BEST_X = (*X);
          *BEST_Y = (*Y);
        }
      }
    }
  }
}

#pragma opt_dead_assignments off
#pragma force_active on
// finds the nearest thing on the map that breaks, counted in steps for the unit. 0 when there is none it can get to
s32 AiFindBreakable(void *UNIT, s32 FLAGS, s16 *OUT_X, s16 *OUT_Y) {
  u32 SKIP_NEAR;
  s16 *CELL;
  struct { EvEntry80335B58 *ENTRY; } SCAN;
  s16 BEST;
  int BEST_X;
  int BEST_Y;
  int INDEX;
  int X;
  int Y;

  AiMeasureThroughWeakDoors((Unit800FE858 *)UNIT, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  SKIP_NEAR = FLAGS & SKIP_NEAR_ENEMIES;
  find_breakable(&MAP_OBJECTS, &SKIP_NEAR, &BEST_X, &BEST_Y, &X, &Y, &INDEX, &BEST, &CELL, &SCAN.ENTRY);
  if (BEST != 0x7FFF) {
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
  }
  return BEST != 0x7FFF;
}
#pragma pop

/* tu file AiFindVillage */
#pragma push
#pragma force_active on
// finds the nearest village an enemy can destroy
s32 AiFindVillage(void *UNIT, s32 FLAGS, s16 *OUT_X, s16 *OUT_Y) {

  return AiFindEventTile(UNIT, FLAGS, MIND_DESTROY_VILLAGE, (s16 *)OUT_X, (s16 *)OUT_Y);
}
#pragma pop

/* tu file AiFindChest */
#pragma push
#pragma force_active on
// finds the nearest tile to open a chest from
s32 AiFindChest(void *UNIT, s32 FLAGS, s16 *OUT_X, s16 *OUT_Y) {
  extern s32 AiFindLock(Unit802BB9C4 *UNIT, u8 OPENS, s32 FLAGS, s16 *OUT_X, s16 *OUT_Y);
    s32 FOUND;

    MapRoofOpen(0, 3);
    FOUND = AiFindLock((Unit802BB9C4 *)UNIT, OPENS_CHESTS, FLAGS, (s16 *)OUT_X, (s16 *)OUT_Y);
    MapRoofClose();
    return FOUND;
}
#pragma pop

/* tu file AiFindDoor */
#pragma push
#pragma force_active on
// finds the nearest tile to open a door from
s32 AiFindDoor(void *UNIT, s32 FLAGS, s16 *OUT_X, s16 *OUT_Y) {
  extern s32 AiFindLock(Unit802BB9C4 *UNIT, u8 OPENS, s32 FLAGS, s16 *OUT_X, s16 *OUT_Y);
  return AiFindLock((Unit802BB9C4 *)UNIT, OPENS_DOORS, FLAGS, (s16 *)OUT_X, (s16 *)OUT_Y);
}
#pragma pop

/* tu file AiGetKeyKind */
#pragma push
#pragma force_active on
// what a key opens, 0 for any other item
s32 AiGetKeyKind(uptr ITEM) {
  s32 OPENS = 0;
  if (ITEM == (uptr)ItemGetByIID("IID_TREASUREKEY")) {
    OPENS = OPENS_CHESTS;
  } else if (ITEM == (uptr)ItemGetByIID("IID_DOORKEY")) {
    OPENS = OPENS_DOORS;
  } else if (ITEM == (uptr)ItemGetByIID("IID_ROBBERSKEY")) {
    OPENS = OPENS_ALL;
  }
  return OPENS;
}
#pragma pop

/* tu file AiFindLock */
#pragma push
#pragma use_lmw_stmw on

// a visitor for the tiles around one, it lists the doors and chests among them in lbl_802F99C0
typedef struct {
  void *VT;
  Unit802BB9C4 *UNIT;
  u8 OPENS;
} Probe;

void AiMeasureMoves(Unit802BB9C4 *arg0, s32 arg1, s32 arg2);
void AiMeasureThroughDoors(Unit802BB9C4 *arg0, s32 arg1, s32 arg2);
void AiMeasureThroughUnits(Unit802BB9C4 *arg0, s32 arg1, s32 arg2);
u8 AiMustKeepOffTile(s8 arg0, s8 arg1);

void MapVisitTilesAround(Probe *arg0, s8 arg1, s8 arg2);
#ifdef __MWERKS__
extern u8 lbl_80298A48[];
#endif

static inline s32 units_near(s16 X, s16 Y, StealTargetPredicate FILTER) {
  s32 COUNT;
  Off *TILE;
  s32 NEAR_Y;
  s32 NEAR_X;
  u8 ID;
  u8 OUTSIDE;

  COUNT = 0;
  for (TILE = (Off *)lbl_8027C560; TILE->X != 0x7FFF; TILE++) {
    NEAR_Y = Y + TILE->Y;
    NEAR_X = X + TILE->X;
    OUTSIDE = 0;
    if (NEAR_X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < NEAR_X || NEAR_Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < NEAR_Y) {
      OUTSIDE = 1;
    }
    if (!OUTSIDE) {
      ID = lbl_802D49F8.units[(s8)NEAR_X + ((s8)NEAR_Y * 64)];
      if (ID != 0 && (u8)FILTER(unit_by_id(ID))) {
        COUNT++;
      }
    }
  }
  return COUNT;
}

static inline void list_openings(Unit802BB9C4 *UNIT, u8 OPENS, s8 X, s8 Y) {
  Probe VISITOR;
  VISITOR.VT = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  VISITOR.VT = STATIC_VISITOR_TABLE(lbl_80298A48);
  VISITOR.UNIT = UNIT;
  VISITOR.OPENS = OPENS;
  KouhoListClear(&lbl_802F99C0);
  MapVisitTilesAround(&VISITOR, X, Y);
}

#pragma force_active on
// finds the nearest tile with a door or a chest beside it that the unit can open, and lists those in lbl_802F99C0. a tile
// it can end this move on goes before a nearer one it can only pass or not reach yet
s32 AiFindLock(Unit802BB9C4 *UNIT, u8 OPENS, s32 FLAGS, s16 *OUT_X, s16 *OUT_Y) {
  Map802D49F8 *MAP;
  s16 BEST;
  s16 BEST_MOVE;
  u32 SKIP_HELD;
  u32 SKIP_NEAR;
  s32 Y;
  s32 X;
  u8 ID;
  s16 STEPS;
  s16 MOVE;
  s32 BEST_X;
  s32 BEST_Y;

  MAP = &lbl_802D49F8;
  BEST = 0x7FFF;
  BEST_MOVE = -1;
  AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  if (FLAGS & THROUGH_DOORS) {
    AiMeasureThroughDoors(UNIT, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  } else {
    AiMeasureThroughUnits(UNIT, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  }
  if (FLAGS & SKIP_CHESTS) {
    OPENS &= 0xFF & ~OPENS_CHESTS;
  }
  if (FLAGS & SKIP_DOORS) {
    OPENS &= ~OPENS_DOORS;
  }
  SKIP_HELD = FLAGS & SKIP_ENEMY_TILES;
  SKIP_NEAR = FLAGS & SKIP_NEAR_ENEMIES;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y * 64)] < 0) continue;
      if (lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y * 64)] != 0) continue;
      if (AiMustKeepOffTile(X, Y)) continue;
      if (SKIP_HELD && (ID = MAP->units[(s8)X + ((s8)Y * 64)]) != 0) {
        Unit802BB9C4 *OTHER = unit_by_id(ID);
        if (ForceGetRelation(UNIT->GROUP, OTHER->GROUP) == RELATION_HOSTILE) continue;
      }
      if (SKIP_NEAR && units_near(X, Y, AiTargetIsEnemy) != 0) continue;
      list_openings(UNIT, OPENS, X, Y);
      if (lbl_802F99C0.count == 0) continue;
      STEPS = MAP->PATH_STEPS[(s8)X + ((s8)Y * 64)];
      MOVE = MAP->MOVE_STEPS[(s8)X + ((s8)Y * 64)];
      if (MAP->units[(s8)X + ((s8)Y * 64)] != 0) {
        MOVE = -1;
      }
      if (STEPS < BEST) {
        if (MOVE >= 0 || BEST_MOVE < 0) {
          BEST_X = X;
          BEST = STEPS;
          BEST_MOVE = MOVE;
          BEST_Y = Y;
        }
      } else if (MOVE >= 0 && BEST_MOVE < 0) {
        BEST_X = X;
        BEST = STEPS;
        BEST_MOVE = MOVE;
        BEST_Y = Y;
      }
    }
  }
  if (BEST != 0x7FFF) {
    list_openings(UNIT, OPENS, BEST_X, BEST_Y);
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
    return 1;
  }
  KouhoListClear(&lbl_802F99C0);
  return 0;
}
#pragma pop

/* tu file AiCountUnitsNear */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// how many of the units within three tiles of a place pass the filter
s32 AiCountUnitsNear(s16 X, s16 Y, StealTargetPredicate FILTER) {
    s32 COUNT;
    Off *TILE;
    s32 NEAR_X;
    s32 NEAR_Y;
    u8 ID;

    COUNT = 0;
    for (TILE = (Off *)lbl_8027C560; TILE->X != 0x7FFF; TILE++) {
        NEAR_Y = Y + TILE->Y;
        NEAR_X = X + TILE->X;
        if (!outside_map(NEAR_X, NEAR_Y)) {
            ID = lbl_802D49F8.units[(s8)NEAR_X + ((s8)NEAR_Y * 64)];
            if (ID != 0 && (u8)FILTER(unit_by_id(ID))) {
                COUNT++;
            }
        }
    }
    return COUNT;
}
#pragma pop

/* tu file AiNoteUnitItems */
#pragma push
static inline u8 use_of(ItemRec *ITEM) {
  return ITEM ? ITEM->USE : 0xC;
}

static inline u8 min_range(ItemRec *ITEM) {
  return ITEM ? ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 max_range(ItemRec *ITEM, Unit802BB9C4 *UNIT) {
  return ITEM ? ItemGetMaxRangeFor(ITEM, UNIT) : 0;
}

#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma force_active on
// looks through the four weapon slots of a unit and notes in FLAGS2 what it can do with them, and whether one of its states
// keeps it on its tile
void AiNoteUnitItems(Unit802BB9C4 *UNIT) {
  s32 i;
  s32 j;
  ItemSlot *SLOT;
  ItemRec *SILENCE;
  ItemRec *SLEEP;
  ItemRec *BERSERK;
  ItemSlot *WEAPON;

  UNIT->FLAGS2 &= ~(UNIT_AI_BAG | UNIT_AI_HELD);
  AiUpdateHurt(UNIT);
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (UnitCanCast(UNIT, SLOT->ITEM)) {
      if (use_of(SLOT->ITEM) == ITEM_USE_HEAL || use_of(SLOT->ITEM) == 0x82) {
        UNIT->FLAGS2 |= UNIT_AI_HEALS;
      }
    }
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (UnitCanCast(UNIT, SLOT->ITEM)) {
      if (use_of(SLOT->ITEM) == ITEM_USE_REPAIR) {
        UNIT->FLAGS2 |= UNIT_AI_REPAIRS;
      }
    }
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (UnitCanWield(UNIT, SLOT->ITEM) && (*ItemGetFlags(SLOT) & ITEM_MAGIC)) {
      UNIT->FLAGS2 |= UNIT_AI_MAGIC;
      break;
    }
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (UnitCanCast(UNIT, SLOT->ITEM)) {
      UNIT->FLAGS2 |= UNIT_AI_STAFF;
      if ((SILENCE = SLOT->ITEM, ItemGetByIID("IID_SILENCE") == SILENCE)) {
        UNIT->FLAGS2 |= UNIT_AI_SILENCE;
      } else if ((SLEEP = SLOT->ITEM, ItemGetByIID("IID_SLEEP") == SLEEP)) {
        UNIT->FLAGS2 |= UNIT_AI_SLEEP;
      } else if ((BERSERK = SLOT->ITEM, ItemGetByIID("IID_BERSERK") == BERSERK)) {
        UNIT->FLAGS2 |= UNIT_AI_BERSERK;
      }
    }
  }
  for (j = 0; j < 4; j++) {
    WEAPON = UnitGetItem(UNIT, j);
    if (WEAPON->ITEM == NULL) {
      break;
    }
    if (UnitCanWield(UNIT, WEAPON->ITEM)) {
      if (min_range(WEAPON->ITEM) == 1) {
        UNIT->FLAGS2 |= UNIT_AI_MELEE;
      }
      if (max_range(WEAPON->ITEM, UNIT) > 1) {
        UNIT->FLAGS2 |= UNIT_AI_RANGED;
      }
    }
  }
  if (UNIT->ST.SLEEP || UNIT->ST.SHOCK || UNIT->ST.PARALYSE) {
    UNIT->FLAGS2 |= UNIT_AI_HELD;
  }
}
#pragma pop

/* tu file AiNoteAllItems */
#pragma push
#pragma force_active on
// looks at the bags of all units on the map
void AiNoteAllItems(void) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_ON_MAP, FACTIONS);
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->KEY != 0 && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      AiNoteUnitItems(UNIT);
    }
  }
}
#pragma pop

/* tu file AiSideIsOpen */
#pragma push
static inline s32 absolute(s32 VALUE) { if (VALUE < 0) VALUE = -(s32)VALUE; return VALUE; }

#pragma force_active on
// 1 when the side between two neighbouring tiles is open. a tile has no open side to itself
u8 AiSideIsOpen(s16 x1, s16 y1, s16 x2, s16 y2) {
  s32 DISTANCE_Y = absolute(y1 - y2);
  s32 DISTANCE_X = absolute(x1 - x2);
  if (DISTANCE_X + DISTANCE_Y > 1) return 0;
  if (y2 == y1 - 1) return (lbl_802D49F8.SIDES[(s8)x1 + (s8)y1 * 64] >> 3) & 1;
  if (y2 == y1 + 1) return (lbl_802D49F8.SIDES[(s8)x1 + (s8)y1 * 64] >> 2) & 1;
  if (x2 == x1 - 1) return lbl_802D49F8.SIDES[(s8)x1 + (s8)y1 * 64] & 1;
  if (x2 == x1 + 1) return (lbl_802D49F8.SIDES[(s8)x1 + (s8)y1 * 64] >> 1) & 1;
  return 0;
}
#pragma pop

/* tu file AiPersonIsOnMap */
#pragma push
#pragma force_active on
// 1 when a person is on the map, on foot or carried
s32 AiPersonIsOnMap(const char *PID) {
    Unit802BB9C4 *UNIT = UnitGetByPID(PID);
    if (UNIT == NULL) {
        return 0;
    }
    if (UNIT->FLAGS & UNIT_CARRIED) {
        return 1;
    }
    return (UNIT->FLAGS & UNIT_OFF_MAP) == 0;
}
#pragma pop

/* tu file AiMarkItemReach */
#pragma push
#pragma use_lmw_stmw on

typedef struct {
  u8 pad0[0x1D];
  u8 MIN_RANGE;
} Item__11;

PORT_C_ENTRY void MapUseDistanceGrid(struct Map802D49F8 *MAP, s16 *DISTANCE);

void MapMarkWeaponRange(Map802D49F8 *arg0, s8 arg1, s8 arg2, u8 arg3, u8 arg4);
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *, s32, s16);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif

static inline u8 min_range__11(Item__11 *ITEM) {
  return ITEM != NULL ? ITEM->MIN_RANGE : 0;
}

static inline u8 max_range__11(Item__11 *ITEM, Unit802BB9C4 *UNIT) {
  return ITEM != NULL ? ItemGetMaxRangeFor(ITEM, UNIT) : 0;
}

#pragma force_active on
#ifdef __MWERKS__
// marks every tile the unit can hit with an item after moving, from the tiles the move grid has for it. the rest of the
// reach grid gets VALUE
void AiMarkItemReach(Unit802BB9C4 *UNIT, Item__11 **SLOT, s32 VALUE) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  Item__11 *ITEM = *SLOT;
  s8 MIN_RANGE = min_range__11(ITEM);
  s8 MAX_RANGE = max_range__11(ITEM, UNIT);
#else
PORT_C_ENTRY void AiMarkItemReach(Unit802BB9C4 *UNIT, ItemSlot *SLOT, s32 VALUE) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  ItemRec *ITEM = SLOT->ITEM;
  s8 MIN_RANGE = ITEM != NULL ? ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
  s8 MAX_RANGE = ITEM != NULL ? ItemGetMaxRangeFor(ITEM, UNIT) : 0;
#endif
  s32 UNIT_X;
  s32 UNIT_Y;
  s32 MOVE;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 X;

  MapUseDistanceGrid(MAP, AiGetDistanceGrid());
  MapFillGrid(MAP, MAP_GRID_REACH, VALUE);
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  MOVE = UnitGetMove(UNIT);
  X0 = UNIT_X - MOVE;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UNIT_Y - MOVE;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UNIT_X + MOVE;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UNIT_Y + MOVE;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y << 6)] >= 0 && lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y << 6)] == 0 && !AiMustKeepOffTile(X, Y) &&
          lbl_802D49F8.units[(s8)X + ((s8)Y << 6)] == 0) {
        MapMarkWeaponRange(MAP, X, Y, MIN_RANGE, MAX_RANGE);
      }
    }
  }
  MapUseOwnGrid(MAP, MAP_GRID_MOVE);
}
#pragma pop

/* tu file AiUnitsCanMeet */
#pragma push
#pragma use_lmw_stmw on
#ifdef PORT_GAME_SDK
s32 abs(s32);
#endif

#pragma force_active on
// 1 when two units could meet this turn and the next: the way between them is no longer than both moves and the range of
// the item in the second one's hands
s32 AiUnitsCanMeet(register Unit802BB9C4 *UNIT, register Unit802BB9C4 *OTHER, void **SLOT) {
  register u8 OTHER_X;
  register u8 UNIT_X;
  s32 DISTANCE;
  u8 RANGE;
  s32 OTHER_REACH;
  s32 UNIT_MOVE;

  // asm loads give the x webs a low vreg while keeping OTHER first in the schedule
  OTHER_X = OTHER->UX;
  UNIT_X = UNIT->UX;
  DISTANCE = (abs)((s8)UNIT_X - (s8)OTHER_X) + (abs)((s8)UNIT->Y - (s8)OTHER->Y);
  if (*SLOT != NULL) {
    RANGE = (s32)ItemGetMaxRangeFor(*SLOT, OTHER);
  } else {
    RANGE = 0;
  }
  OTHER_REACH = (s8)UnitGetMove(OTHER);
  UNIT_MOVE = (s8)UnitGetMove(UNIT);
  OTHER_REACH += RANGE;
  return DISTANCE <= UNIT_MOVE + OTHER_REACH;
}
#pragma pop

/* tu file AiPlaceIsInRange */
#pragma push
#define ABS(x) ((x) < 0 ? -(x) : (x))
#pragma force_active on
// 1 when two places are no more than RANGE tiles apart
s32 AiPlaceIsInRange(s16 X0, s16 Y0, s16 X1, s16 Y1, s16 RANGE) {
  return ABS(X0 - X1) + ABS(Y0 - Y1) <= RANGE;
}
#pragma pop

/* tu file AiMoveTowardFrom */
#pragma push
#pragma use_lmw_stmw on

void AiSetDecision(u8 arg0, s8 arg1, s8 arg2, void *arg3, s8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg8);
void AiMeasureFromThroughUnits(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4);
void AiMeasureFrom(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4);
u16 AiDangerAt(s8 x, s8 y);

#pragma force_active on
// takes a unit as near to a goal as it gets this turn and lets it do MIND there. it keeps off tiles more dangerous than
// DANGER_LIMIT and only moves when that brings it nearer, unless ANY_TILE is set. THROUGH_UNITS counts the way as if no
// enemy stood in it, a MOVE below 0 is the unit's own
void AiMoveTowardFrom(s16 START_X, s16 START_Y, Unit802BB9C4 *UNIT, s16 GOAL_X, s16 GOAL_Y, u8 MIND, u16 DANGER_LIMIT, u8 THROUGH_UNITS, u8 ANY_TILE, s32 MOVE) {
  s16 CLOSEST;
  s16 BEST_X;
  u16 LEAST_DANGER;
  s16 BEST_Y;
  s16 SAFE_X;
  s16 SAFE_Y;
  s16 NEXT_CLOSEST;
  s16 NEXT_X;
  s16 NEXT_Y;
  s32 UNIT_X;
  s32 UNIT_Y;
  s32 REACH;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 X;
  u8 ID;
  s16 STEPS;

  if (START_X == GOAL_X && START_Y == GOAL_Y) {
    AiSetDecision(MIND, GOAL_X, GOAL_Y, 0, GOAL_X, GOAL_Y, -1, 0, 0);
    return;
  }
  // the steps from every tile to the goal
  if (THROUGH_UNITS) {
    AiMeasureFromThroughUnits(GOAL_X, GOAL_Y, UNIT, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  } else {
    AiMeasureFrom(GOAL_X, GOAL_Y, UNIT, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  }
  UNIT_X = START_X;
  UNIT_Y = START_Y;
  AiMeasureFrom(UNIT_X, UNIT_Y, UNIT, MAP_GRID_MOVE, MOVE);
  // when the unit can get to the goal this turn, a tile must not be further from it than the start
  CLOSEST = lbl_802D49F8.MOVE_STEPS[(s8)GOAL_X + ((s8)GOAL_Y * 64)] < 0 ? 0x7FFF : lbl_802D49F8.PATH_STEPS[(s8)START_X + ((s8)START_Y * 64)];
  BEST_X = -1;
  LEAST_DANGER = 0xFFFF;
  NEXT_CLOSEST = 0x7FFF;
  if (MOVE < 0) {
    REACH = UnitGetMove(UNIT);
  } else {
    REACH = MOVE;
  }
  X0 = UNIT_X - REACH;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UNIT_Y - REACH;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UNIT_X + REACH;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UNIT_Y + REACH;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y * 64)] >= 0 && lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y * 64)] == 0 && !AiMustKeepOffTile(X, Y)) {
        ID = lbl_802D49F8.units[(s8)X + ((s8)Y * 64)];
        if ((ID == 0 || ID == UNIT->ID) && lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y * 64)] >= 0) {
          // too dangerous, only the safest of these is kept
          if (DANGER_LIMIT < AiDangerAt(X, Y)) {
            if (LEAST_DANGER > AiDangerAt(X, Y)) {
              LEAST_DANGER = AiDangerAt(X, Y);
              SAFE_X = X;
              SAFE_Y = Y;
            }
          } else {
            STEPS = lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y * 64)];
            // further away than the best so far or than the start
            if (CLOSEST < STEPS) {
              if (NEXT_CLOSEST > STEPS) {
                NEXT_CLOSEST = STEPS;
                NEXT_X = X;
                NEXT_Y = Y;
              }
            } else {
              CLOSEST = STEPS;
              BEST_Y = Y;
              BEST_X = X;
            }
          }
        }
      }
    }
  }
  if (BEST_X != -1) {
    AiSetDecision(MIND, BEST_X, BEST_Y, 0, BEST_X, BEST_Y, -1, 0, 0);
    return;
  }
  if (ANY_TILE && NEXT_CLOSEST != 0x7FFF) {
    AiSetDecision(MIND, NEXT_X, NEXT_Y, 0, NEXT_X, NEXT_Y, -1, 0, 0);
    return;
  }
  if (ANY_TILE && LEAST_DANGER != 0xFFFF) {
    AiSetDecision(MIND, SAFE_X, SAFE_Y, 0, SAFE_X, SAFE_Y, -1, 0, 0);
  }
}
#pragma pop

/* tu file AiFlyToward */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// AiMoveTowardFrom from the tile the unit stands on, with the way to the goal as a flier would take it
void AiFlyToward(void *UNIT, s32 GOAL_X, s32 GOAL_Y, s32 MIND, s32 DANGER_LIMIT, s32 THROUGH_UNITS, s32 ANY_TILE, s32 MOVE) {
  extern void AiChooseTileByAir(Unit802BB9C4 *UNIT, s16 GOAL_X, s16 GOAL_Y, u8 MIND, u16 DANGER_LIMIT, u8 THROUGH_UNITS, u8 ANY_TILE, s32 MOVE);
  AiMeasureMoves(UNIT, MAP_GRID_MOVE, MOVE);
  (*(void (*)(void *, s32, s32, s32, s32, s32, s32, s32))&AiChooseTileByAir)(UNIT, GOAL_X, GOAL_Y, MIND, DANGER_LIMIT, THROUGH_UNITS, ANY_TILE, MOVE);
}
#pragma pop

/* tu file AiMoveToward */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// AiMoveTowardFrom from the tile the unit stands on
void AiMoveToward(void *UNIT, s32 GOAL_X, s32 GOAL_Y, s32 MIND, s32 DANGER_LIMIT, s32 THROUGH_UNITS, s32 ANY_TILE, s32 MOVE) {

  AiMeasureMoves(UNIT, MAP_GRID_MOVE, MOVE);
  (*(void (*)(void *, s32, s32, s32, s32, s32, s32, s32))&AiChooseTileToward)(UNIT, GOAL_X, GOAL_Y, MIND, DANGER_LIMIT, THROUGH_UNITS, ANY_TILE, MOVE);
}
#pragma pop

/* tu file AiChooseTileByAir */
#pragma push
#pragma use_lmw_stmw on

void AiMeasureClassThroughUnits(s32 arg0, s32 arg1, Unit802BB9C4Class *arg2, s32 arg3, s32 arg4);
void AiMeasureClassFrom(s32 arg0, s32 arg1, Unit802BB9C4Class *arg2, Unit802BB9C4Group *arg3, s32 arg4, s32 arg5);

#pragma force_active on
// the choice of AiFlyToward, the move grid has to be filled
void AiChooseTileByAir(Unit802BB9C4 *UNIT, s16 GOAL_X, s16 GOAL_Y, u8 MIND, u16 DANGER_LIMIT, u8 THROUGH_UNITS, u8 ANY_TILE, s32 MOVE) {
  s16 CLOSEST;
  s16 BEST_X;
  u16 LEAST_DANGER;
  s16 BEST_Y;
  s16 SAFE_X;
  s16 SAFE_Y;
  s16 NEXT_CLOSEST;
  s16 NEXT_X;
  s16 NEXT_Y;
  s32 UNIT_X;
  s32 UNIT_Y;
  s32 REACH;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 X;
  u8 ID;
  s16 STEPS;

  if (GOAL_X == UNIT->X && GOAL_Y == UNIT->Y) {
    AiSetDecision(MIND, GOAL_X, GOAL_Y, 0, GOAL_X, GOAL_Y, -1, 0, 0);
    return;
  }
  if (THROUGH_UNITS) {
    AiMeasureClassThroughUnits(GOAL_X, GOAL_Y, NULL, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  } else {
    AiMeasureClassFrom(GOAL_X, GOAL_Y, NULL, UNIT->GROUP, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  }
  CLOSEST = lbl_802D49F8.MOVE_STEPS[(s8)GOAL_X + ((s8)GOAL_Y * 64)] < 0 ? 0x7FFF : lbl_802D49F8.PATH_STEPS[UNIT->X + (UNIT->Y * 64)];
  UNIT_X = UNIT->X;
  LEAST_DANGER = 0xFFFF;
  UNIT_Y = UNIT->Y;
  BEST_X = -1;
  NEXT_CLOSEST = 0x7FFF;
  if (MOVE < 0) {
    REACH = UnitGetMove(UNIT);
  } else {
    REACH = MOVE;
  }
  X0 = UNIT_X - REACH;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UNIT_Y - REACH;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UNIT_X + REACH;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UNIT_Y + REACH;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y * 64)] >= 0 && lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y * 64)] == 0 && !AiMustKeepOffTile(X, Y)) {
        ID = lbl_802D49F8.units[(s8)X + ((s8)Y * 64)];
        if ((ID == 0 || ID == UNIT->ID) && lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y * 64)] >= 0) {
          if (DANGER_LIMIT < AiDangerAt(X, Y)) {
            if (LEAST_DANGER > AiDangerAt(X, Y)) {
              LEAST_DANGER = AiDangerAt(X, Y);
              SAFE_X = X;
              SAFE_Y = Y;
            }
          } else {
            STEPS = lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y * 64)];
            if (CLOSEST < STEPS) {
              if (NEXT_CLOSEST > STEPS) {
                NEXT_CLOSEST = STEPS;
                NEXT_X = X;
                NEXT_Y = Y;
              }
            } else {
              CLOSEST = STEPS;
              BEST_Y = Y;
              BEST_X = X;
            }
          }
        }
      }
    }
  }
  if (BEST_X != -1) {
    AiSetDecision(MIND, BEST_X, BEST_Y, 0, BEST_X, BEST_Y, -1, 0, 0);
    return;
  }
  if (ANY_TILE && NEXT_CLOSEST != 0x7FFF) {
    AiSetDecision(MIND, NEXT_X, NEXT_Y, 0, NEXT_X, NEXT_Y, -1, 0, 0);
    return;
  }
  if (ANY_TILE && LEAST_DANGER != 0xFFFF) {
    AiSetDecision(MIND, SAFE_X, SAFE_Y, 0, SAFE_X, SAFE_Y, -1, 0, 0);
  }
}
#pragma pop

/* tu file AiChooseTileToward */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// the choice of AiMoveToward, the move grid has to be filled
void AiChooseTileToward(Unit802BB9C4 *UNIT, s16 GOAL_X, s16 GOAL_Y, u8 MIND, u16 DANGER_LIMIT, u8 THROUGH_UNITS, u8 ANY_TILE, s32 MOVE) {
  s16 CLOSEST;
  s16 BEST_X;
  u16 LEAST_DANGER;
  s16 BEST_Y;
  s16 SAFE_X;
  s16 SAFE_Y;
  s16 NEXT_CLOSEST;
  s16 NEXT_X;
  s16 NEXT_Y;
  s32 UNIT_X;
  s32 UNIT_Y;
  s32 REACH;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 X;
  u8 ID;
  s16 STEPS;

  if (GOAL_X == UNIT->X && GOAL_Y == UNIT->Y) {
    AiSetDecision(MIND, GOAL_X, GOAL_Y, 0, GOAL_X, GOAL_Y, -1, 0, 0);
    return;
  }
  if (THROUGH_UNITS) {
    AiMeasureFromThroughUnits(GOAL_X, GOAL_Y, UNIT, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  } else {
    AiMeasureFrom(GOAL_X, GOAL_Y, UNIT, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  }
  CLOSEST = lbl_802D49F8.MOVE_STEPS[(s8)GOAL_X + ((s8)GOAL_Y * 64)] < 0 ? 0x7FFF : lbl_802D49F8.PATH_STEPS[UNIT->X + (UNIT->Y * 64)];
  UNIT_X = UNIT->X;
  LEAST_DANGER = 0xFFFF;
  UNIT_Y = UNIT->Y;
  BEST_X = -1;
  NEXT_CLOSEST = 0x7FFF;
  if (MOVE < 0) {
    REACH = UnitGetMove(UNIT);
  } else {
    REACH = MOVE;
  }
  X0 = UNIT_X - REACH;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UNIT_Y - REACH;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UNIT_X + REACH;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UNIT_Y + REACH;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y * 64)] >= 0 && lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y * 64)] == 0 && !AiMustKeepOffTile(X, Y)) {
        ID = lbl_802D49F8.units[(s8)X + ((s8)Y * 64)];
        if ((ID == 0 || ID == UNIT->ID) && lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y * 64)] >= 0) {
          if (DANGER_LIMIT < AiDangerAt(X, Y)) {
            if (LEAST_DANGER > AiDangerAt(X, Y)) {
              LEAST_DANGER = AiDangerAt(X, Y);
              SAFE_X = X;
              SAFE_Y = Y;
            }
          } else {
            STEPS = lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y * 64)];
            if (CLOSEST < STEPS) {
              if (NEXT_CLOSEST > STEPS) {
                NEXT_CLOSEST = STEPS;
                NEXT_X = X;
                NEXT_Y = Y;
              }
            } else {
              CLOSEST = STEPS;
              BEST_Y = Y;
              BEST_X = X;
            }
          }
        }
      }
    }
  }
  if (BEST_X != -1) {
    AiSetDecision(MIND, BEST_X, BEST_Y, 0, BEST_X, BEST_Y, -1, 0, 0);
    return;
  }
  if (ANY_TILE && NEXT_CLOSEST != 0x7FFF) {
    AiSetDecision(MIND, NEXT_X, NEXT_Y, 0, NEXT_X, NEXT_Y, -1, 0, 0);
    return;
  }
  if (ANY_TILE && LEAST_DANGER != 0xFFFF) {
    AiSetDecision(MIND, SAFE_X, SAFE_Y, 0, SAFE_X, SAFE_Y, -1, 0, 0);
  }
}
#pragma pop

/* tu file AiFindNearestByAir */
#pragma push
#pragma use_lmw_stmw on

static inline s16 *steps_to(s8 X, s8 Y) { return &lbl_802D49F8.MOVE_STEPS[X + (Y << 6)]; }
#pragma force_active on
// finds the nearest unit that passes the filter, as a flier would go to it
u8 AiFindNearestByAir(StealTargetPredicate FILTER, Unit802BB9C4 *UNIT, s16 *OUT_X, s16 *OUT_Y) {
  s32 ROW;
  Map802D49F8 *MAP_ROW;
  s16 *STEPS;
  s16 BEST;
  s16 BEST_X;
  s16 BEST_Y;
  s32 Y;
  s32 X;

  BEST = 0x7FFF;
  AiMeasureClassThroughUnits(UNIT->X, UNIT->Y, NULL, MAP_GRID_MOVE, lbl_802D49F8.W * lbl_802D49F8.H);
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    ROW = (s8)Y << 6;
    for (X = lbl_802D49F8.MIN_X, MAP_ROW = (Map802D49F8 *)((u8 *)&lbl_802D49F8 + ROW); X <= lbl_802D49F8.MAX_X - 1; X++) {
      STEPS = &lbl_802D49F8.MOVE_STEPS[(s8)X + ROW];
      if (*STEPS < 0) continue;
      if (MAP_ROW->NO_STOP[(s8)X] != 0) continue;
      if (AiMustKeepOffTile(X, Y)) continue;
      if (MAP_ROW->units[(s8)X] == 0) continue;
      if (!(u8)FILTER(unit_by_id(MAP_ROW->units[(s8)X]))) continue;
      if (*STEPS < BEST) {
        BEST = *STEPS;
        BEST_X = X;
        BEST_Y = Y;
      }
    }
  }
  if (BEST != 0x7FFF) {
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file AiFindNearestUnit */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// finds the nearest unit that passes the filter, in the unit's own steps
u8 AiFindNearestUnit(StealTargetPredicate FILTER, void *UNIT, s16 *OUT_X, s16 *OUT_Y) {
  s16 *STEPS;
  s16 BEST;
  s16 BEST_X;
  u8 ID;
  s16 BEST_Y;
  s32 Y;
  s32 X;
  BEST = 0x7FFF;

  AiMeasureThroughUnits(UNIT, MAP_GRID_MOVE, lbl_802D49F8.W * lbl_802D49F8.H);
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      STEPS = &lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y << 6)];
      if (*STEPS >= 0) {
        if (lbl_802D49F8.NO_STOP[((s8)Y << 6) + (s8)X] == 0 && !AiMustKeepOffTile(X, Y)) {
          ID = lbl_802D49F8.units[((s8)Y << 6) + (s8)X];
          if (ID && (u8)FILTER(unit_by_id(ID)) && *STEPS < BEST) {
            BEST = *STEPS;
            BEST_X = X;
            BEST_Y = Y;
          }
        }
      }
    }
  }
  if (BEST != 0x7FFF) {
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file AiFindClass */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// finds the nearest unit of a class
s32 AiFindClass(void *JID, s16 *OUT_X, s16 *OUT_Y) {
  Map802D49F8 *MAP;
  uptr JOB;
  s16 *CELL;
  s16 BEST;
  s32 Y;
  s32 X;
  u8 ID;
  Unit802BB9C4 *OTHER;

  BEST = 0x7FFF;
  AiMeasureThroughUnits(lbl_802F99A8.UNIT, MAP_GRID_COST, lbl_802D49F8.W * lbl_802D49F8.H);
  JOB = (uptr)JobGetByJID((const char *)JID);
  MAP = &lbl_802D49F8;
  for (Y = MAP->MIN_Y; Y <= MAP->MAX_Y - 1; Y++) {
    for (X = MAP->MIN_X; X <= MAP->MAX_X - 1; X++) {
      CELL = &lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y << 6)];
      if (*CELL < 0) {
        continue;
      }
      if (MAP->NO_STOP[(s8)X + ((s8)Y << 6)] != 0) {
        continue;
      }
      if (AiMustKeepOffTile(X, Y)) {
        continue;
      }
      ID = MAP->units[(s8)X + ((s8)Y << 6)];
      if (ID == 0) {
        continue;
      }
      OTHER = unit_by_id(ID);
      if (OTHER->FLAGS & UNIT_CARRIED) {
        continue;
      }
      if (JOB != (uptr)OTHER->CLASS) {
        continue;
      }
      {
      s16 STEPS = *CELL;
      if (BEST >= STEPS) {
        *OUT_X = X;
        BEST = STEPS;
        *OUT_Y = Y;
      }
      }
    }
  }
  return BEST != 0x7FFF;
}
#pragma pop

/* tu file AiFindPerson */
#pragma push
static inline void set_result(s32 RESULT) {
  lbl_803353C0.state[0] = RESULT;
  lbl_803353C0.state[1] = RESULT;
}

#pragma force_active on
// where a person stands. the result words tell why there is no way to it, or what is special about it
u8 AiFindPerson(const char *PID, s16 *OUT_X, s16 *OUT_Y) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)UnitGetByPID(PID);
  u8 FOUND = 1;
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    set_result(AI_RESULT_FAILED);
    return 0;
  }
  if (UNIT->FLAGS & (UNIT_DEAD | 0x10)) {
    set_result(AI_RESULT_DEAD);
    FOUND = 0;
  } else if (UNIT->FLAGS & UNIT_CARRIED) {
    set_result(AI_RESULT_CARRIED);
    FOUND = 1;
  } else if (UNIT->FLAGS & 0x20) {
    set_result(AI_RESULT_FLAG_20);
    FOUND = 1;
  } else if (UNIT->FLAGS & UNIT_IN_FOG) {
    set_result(AI_RESULT_IN_FOG);
    FOUND = 1;
  } else if (UNIT->FLAGS & 0x80) {
    set_result(AI_RESULT_FLAG_80);
    FOUND = 0;
  }
  if (FOUND) {
    *OUT_X = UNIT->X;
    *OUT_Y = UNIT->Y;
  }
  return FOUND;
}
#pragma pop

/* tu file AiFindMapExit */
#pragma push
#pragma force_active on
// finds the nearest tile where an enemy can leave the map
s32 AiFindMapExit(void *UNIT, s32 FLAGS, sptr OUT_X, sptr OUT_Y) {

  return AiFindEventTile(UNIT, FLAGS, MIND_LEAVE, (s16 *)OUT_X, (s16 *)OUT_Y);
}
#pragma pop

/* tu file AiFindSafeTileWithMove */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// finds the tile to go to with the rest of a move: the least danger, and the fewest steps on top of that
s32 AiFindSafeTileWithMove(Unit802BB9C4 *UNIT, s16 *OUT_X, s16 *OUT_Y, s32 MOVE_LEFT) {
  Map802D49F8 *MAP;
  u16 BEST;
  s16 BEST_X;
  s16 BEST_Y;
  s32 UNIT_X;
  s32 UNIT_Y;
  s8 MOVE;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 X;
  u8 ID;
  u16 COST;

  MAP = &lbl_802D49F8;
  BEST = 0xFFFF;
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, MOVE_LEFT);
  }
  // its own tile counts as one step more than any other
  MAP->TAIL.DIST[UNIT->X + (UNIT->Y << 6)] = MOVE_LEFT + 1;
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  MOVE = UnitGetMove(UNIT);
  X0 = UNIT_X - MOVE;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UNIT_Y - MOVE;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UNIT_X + MOVE;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UNIT_Y + MOVE;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y << 6)] >= 0 && lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y << 6)] == 0 && !AiMustKeepOffTile(X, Y)) {
        ID = MAP->units[(s8)X + ((s8)Y << 6)];
        if (ID == 0 || ID == UNIT->ID) {
          COST = (AiDangerAt(X, Y) >> 4 & 0xFFF);
          COST += MAP->MOVE_STEPS[(s8)X + ((s8)Y << 6)];
          if (BEST > COST) {
            BEST = COST;
            BEST_X = X;
            BEST_Y = Y;
          }
        }
      }
    }
  }
  if (BEST != 0xFFFF) {
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file AiFindSafeTile */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// finds the least dangerous tile the unit can move to
u8 AiFindSafeTile(void *UNIT, s16 *OUT_X, s16 *OUT_Y) {
  Map802D49F8 *MAP;
  u16 BEST;
  s16 BEST_X;
  s16 BEST_Y;
  s32 UNIT_X;
  s32 UNIT_Y;
  s8 MOVE;
  s32 X0;
  s32 Y0;
  s32 X1;
  s32 Y1;
  s32 Y;
  s32 X;
  u8 ID;

  MAP = &lbl_802D49F8;
  BEST = 0xFFFF;
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (((Unit802BB9C4 *)UNIT)->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[((Unit802BB9C4 *)UNIT)->X + (((Unit802BB9C4 *)UNIT)->Y * 64)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  UNIT_X = ((Unit802BB9C4 *)UNIT)->X;
  UNIT_Y = ((Unit802BB9C4 *)UNIT)->Y;
  MOVE = UnitGetMove(UNIT);
  X0 = UNIT_X - MOVE;
  if (X0 < lbl_802D49F8.MIN_X) {
    X0 = lbl_802D49F8.MIN_X;
  }
  Y0 = UNIT_Y - MOVE;
  if (Y0 < lbl_802D49F8.MIN_Y) {
    Y0 = lbl_802D49F8.MIN_Y;
  }
  X1 = UNIT_X + MOVE;
  if (X1 > lbl_802D49F8.MAX_X - 1) {
    X1 = lbl_802D49F8.MAX_X - 1;
  }
  Y1 = UNIT_Y + MOVE;
  if (Y1 > lbl_802D49F8.MAX_Y - 1) {
    Y1 = lbl_802D49F8.MAX_Y - 1;
  }
  for (Y = Y0; Y <= Y1; Y++) {
    for (X = X0; X <= X1; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ((s8)Y * 64)] >= 0 && lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y * 64)] == 0 && !AiMustKeepOffTile(X, Y)) {
        ID = MAP->units[(s8)X + ((s8)Y * 64)];
        if (ID == 0 || ID == ((Unit802BB9C4 *)UNIT)->ID) {
          if (BEST > AiDangerAt(X, Y)) {
            BEST_X = X;
            BEST_Y = Y;
            BEST = AiDangerAt(X, Y);
          }
        }
      }
    }
  }
  if (BEST != 0xFFFF) {
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file AiFindEventTile */
#pragma push
#pragma use_lmw_stmw on

static inline u8 relation(Unit802BB9C4 *UNIT, Unit802BB9C4 *OTHER) {
  return ForceGetRelation(UNIT->GROUP, OTHER->GROUP);
}

#pragma force_active on
// finds the nearest tile with an event of the chapter script, EVENT is a mind
s32 AiFindEventTile(Unit802BB9C4 *UNIT, u32 FLAGS, s32 EVENT, s16 *OUT_X, s16 *OUT_Y) {
  Map802D49F8 *MAP;
  s16 BEST;
  s16 BEST_X;
  s16 BEST_Y;
  s32 Y;
  s32 X;
  u8 ID;

  MAP = &lbl_802D49F8;
  AiMeasureThroughUnits(UNIT, MAP_GRID_COST, MAP->W * MAP->H);
  BEST = 0x7FFF;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y << 6)] >= 0 && lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y << 6)] == 0 && !AiMustKeepOffTile(X, Y)) {
        if (FLAGS & SKIP_ENEMY_TILES) {
          ID = MAP->units[(s8)X + ((s8)Y << 6)];
          if (ID != 0 && relation(UNIT, unit_by_id(ID)) == RELATION_HOSTILE) {
            continue;
          }
        }
        if ((FLAGS & SKIP_NEAR_ENEMIES) && units_near(X, Y, AiTargetIsEnemy) != 0) {
          continue;
        }
        if (EventHasPoke(EVENT, X, Y)) {
          if (lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y << 6)] < BEST) {
            BEST = lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y << 6)];
            BEST_X = X;
            BEST_Y = Y;
          }
        }
      }
    }
  }
  if (BEST != 0x7FFF) {
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
  }
  return BEST != 0x7FFF;
}
#pragma pop

/* tu file AiFindTileBesideEvent */
#pragma push
#pragma use_lmw_stmw on

#include "game/ai/ai_event_probe.h"

static inline Unit802BB9C4 *unit_by_id__27(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : NULL;
}

static inline s32 enemies_near__27(s16 X, s16 Y) {
  s32 COUNT = 0;
  Off *TILE;
  for (TILE = (Off *)lbl_8027C560; TILE->X != 0x7FFF; TILE++) {
    u8 ID;
    if (outside_map(X + TILE->X, Y + TILE->Y)) continue;
    ID = lbl_802D49F8.units[(s8)(X + TILE->X) + ((s8)(Y + TILE->Y) << 6)];
    if (ID != 0 && (u8)AiTargetIsEnemy(unit_by_id__27(ID))) {
      COUNT++;
    }
  }
  return COUNT;
}

static inline void list_events_beside(s8 X, s8 Y, s32 EVENT) {
#ifdef __MWERKS__
  Msg801035D4 VISITOR;
  VISITOR.vt = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  VISITOR.vt = VTABLE_ADDRESS_8028E1BC(lbl_80298A38);
  KouhoListClear(&lbl_802F99C0);
  VISITOR.MIND = EVENT;
  MapVisitTilesAround((Probe *)&VISITOR, X, Y);
#else
  port_probe_80298A38(X, Y, EVENT);
#endif
}

#pragma opt_propagation off
#pragma force_active on
// finds the nearest tile beside an event of the chapter script and lists the events around it in lbl_802F99C0
u8 AiFindTileBesideEvent(Unit802BB9C4 *UNIT, u32 FLAGS, s32 EVENT, s16 *OUT_X, s16 *OUT_Y) {
  Map802D49F8 *MAP;
  s16 BEST;
  s16 BEST_X;
  s16 BEST_Y;
  s32 Y;
  s32 X;

  MAP = &lbl_802D49F8;
  AiMeasureThroughUnits(UNIT, MAP_GRID_COST, MAP->W * MAP->H);
  BEST = 0x7FFF;
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      if (lbl_802D49F8.PATH_STEPS[(s8)X + ((s8)Y << 6)] < 0) continue;
      if (lbl_802D49F8.NO_STOP[(s8)X + ((s8)Y << 6)] != 0) continue;
      if (AiMustKeepOffTile(X, Y)) continue;
      if ((FLAGS & SKIP_ENEMY_TILES) && MAP->units[(s8)X + ((s8)Y << 6)] != 0 &&
          ForceGetRelation(UNIT->GROUP, unit_by_id__27(MAP->units[(s8)X + ((s8)Y << 6)])->GROUP) == RELATION_HOSTILE) continue;
      if ((FLAGS & SKIP_NEAR_ENEMIES) && enemies_near__27(X, Y) != 0) continue;
      list_events_beside(X, Y, EVENT);
      if (lbl_802F99C0.count != 0 && MAP->PATH_STEPS[(s8)X + ((s8)Y << 6)] < BEST) {
        BEST = MAP->PATH_STEPS[(s8)X + ((s8)Y << 6)];
        BEST_X = X;
        BEST_Y = Y;
      }
    }
  }
  if (BEST != 0x7FFF) {
    list_events_beside(BEST_X, BEST_Y, EVENT);
    *OUT_X = BEST_X;
    *OUT_Y = BEST_Y;
    return 1;
  }
  KouhoListClear(&lbl_802F99C0);
  return 0;
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".rodata") s16 lbl_8027C560[25][2] = {{0, -3}, {-1, -2}, {0, -2}, {1, -2}, {-2, -1}, {-1, -1}, {0, -1}, {1, -1}, {2, -1}, {-3, 0}, {-2, 0}, {-1, 0}, {1, 0}, {2, 0}, {3, 0}, {-2, 1}, {-1, 1}, {0, 1}, {1, 1}, {2, 1}, {-1, 2}, {0, 2}, {1, 2}, {0, 3}, {0x7FFF, 0x7FFF}};
#pragma pop
