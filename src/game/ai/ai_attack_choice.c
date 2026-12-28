#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ai_attack_choice.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/item.h"
#include "game/proto/item_functions.h"
#include "game/proto/map_cut_shooter_range.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/army.h"
#include "game/proto/kouho_selector.h"
#include "game/item/item_record.h"
#include "game/map/game_state.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"
#include "game/map/map_objects_list.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_stats.h"
#include "game/ai/ai_siege_target.h"
#include "game/ai/ai_attack_functions.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027C070(const char **P) {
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
  P[28] = "IID_ONAGER";
  P[29] = "IID_FLUTTER";
}

/* tu file AiAttackWithOnager */
#pragma push
#pragma cplusplus on
#include "game/proto/map_functions.h"
#pragma use_lmw_stmw on

extern "C" {
#ifdef __MWERKS__
struct V8028ED40 {
  virtual void VISIT(Unit802BB9C4 *U);
  virtual void VISIT_CELL(s8 X, s8 Y);
};
#else
void VisitorSkipUnit(void);
void VisitorSkipTile(void);

typedef Visitor V8028ED40;
#endif
// collects the tiles an onager can be aimed at, with the number of targets each would hit
struct V80298688 : V8028ED40 {
#ifdef __MWERKS__
  virtual void VISIT(Unit802BB9C4 *U);
  virtual void VISIT_CELL(s8 X, s8 Y);
  StealTargetPredicate FILTER;
  s32 PAD;
#else
  void visit(void *UNIT) override;
  void v1(s8 X, s8 Y) override;
  StealTargetPredicate FILTER;
  u8 X;
  u8 Y;
#endif
};
// adds up what one shot is worth
struct V80298678 : V8028ED40 {
#ifdef __MWERKS__
  virtual void VISIT(Unit802BB9C4 *U);
#else
  void visit(void *UNIT) override;
#endif
  EvEntry80335B58 *SHOOTER;
  Unit802BB9C4 *UNIT;
  AiSiegeTarget *SHOT;
};

#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *ARG0, s32 ARG1, s32 ARG2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *ARG0, s32 ARG1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
void AiMeasureMoves(Unit802BB9C4 *ARG0, s32 ARG1, s32 ARG2);

u8 AiMustKeepOffTile(s8 ARG0, s8 ARG1);
EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 TYPE);

typedef s32 (*ItemRangeWord)(void *);
void AiMarkStrikeTiles(s32 X, s32 Y, s32 A, s32 REQUEST, s32 M);
#ifdef __MWERKS__
typedef void (*MapProjectByte)(s8, s8, u8, u8, s32);
#else
// the function reads whole words, and x64 doesn't define the rest of a narrower argument
typedef void (*MapProjectByte)(s32, s32, s32, s32, s32);
#endif

typedef void (*CellFilterWord)(Map802D49F8 *, s32, s32, u32);
void AiSetDecision(u8 arg0, s8 arg1, s8 arg2, void *arg3, s8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg8);
#ifdef __MWERKS__
typedef void (*SelectionWord)(s32, s32, s32, s32, s32, s32, s32, s32, s32);
#else
typedef void (*SelectionWord)(u8, s8, s8, void *, s8, s8, s8, u8, u8);
#endif

static inline u16 number_of(ItemRec *ITEM) {
  return ITEM->uidx;
}

static inline EvEntry80335B58 *shooter_at(s16 X, s16 Y) {
  return MapObjectFind(&MAP_OBJECTS, X, Y, MAP_EVENT_SHOOTER);
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) { return ID ? &lbl_802BB9C4[ID - 1] : 0; }

static inline void visit_blast(V80298678 *VISITOR, s32 AIM_X, s32 AIM_Y) {
  s8 X = AIM_X;
  s8 Y = AIM_Y;
  u8 ID = lbl_802D49F8.units[X + (Y * 64)];
  if (ID) {
#ifdef __MWERKS__
    VISITOR->VISIT(unit_by_id(ID));
#else
    VISITOR->visit(unit_by_id(ID));
#endif
  }
#ifdef __MWERKS__
  MapVisitUnitsAround((Visitor *)VISITOR, X, Y);
#else
  MapVisitUnitsAround(VISITOR, X, Y);
#endif
}

// what a shot at a tile is worth: it hits the unit there and those on the four tiles around it
static inline void score_shot(EvEntry80335B58 *SHOOTER, Unit802BB9C4 *UNIT, AiSiegeTarget *SHOT) {
  V80298678 ADDER;
  ADDER.SHOOTER = SHOOTER;
  ADDER.UNIT = UNIT;
  ADDER.SHOT = SHOT;
  SHOT->SCORE = 0;
  visit_blast(&ADDER, (u8)SHOT->X, (u8)SHOT->Y);
}
}

#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern "C" {
#pragma push
#pragma force_active on
// picks an onager to walk to and the tile to aim it at, by the score of everyone the shot hits. a unit without the skill to
// shoot leaves the shooters alone
u8 AiAttackWithOnager(StealTargetPredicate FILTER, u8 MODE) {
  G802F99A8 *MIND = &lbl_802F99A8;
  Map802D49F8 *MAP = &lbl_802D49F8;
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)MIND->UNIT;
  s32 BEST;
  u8 BEST_X;
  u8 BEST_Y;
  u16 BEST_WEAPON;
  s16 SHOOTER_X;
  s16 SHOOTER_Y;
  int Y;
  int X;
  int UNIT_X;
  int UNIT_Y;
  s32 ROW_OFFSET;
  u8 *ROW;
  int MIN_X;
  int MAX_X;
  int MAX_Y;
  s32 MOVE;
  int MIN_Y;

  MIND->MODE = MODE;
  if ((u8)UnitTstSkill((u32 *)UNIT->SKILLS, SID_SHOOT) == 0) {
    return 0;
  }
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y * 64)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  BEST = 0x80000000;
  MOVE = UnitGetMove(UNIT);
  MIN_X = UNIT_X - MOVE;
  if (MIN_X < lbl_802D49F8.MIN_X) MIN_X = lbl_802D49F8.MIN_X;
  MIN_Y = UNIT_Y - MOVE;
  if (MIN_Y < lbl_802D49F8.MIN_Y) MIN_Y = lbl_802D49F8.MIN_Y;
  MAX_X = UNIT_X + MOVE;
  if (MAX_X > lbl_802D49F8.MAX_X - 1) MAX_X = lbl_802D49F8.MAX_X - 1;
  MAX_Y = UNIT_Y + MOVE;
  if (MAX_Y > lbl_802D49F8.MAX_Y - 1) MAX_Y = lbl_802D49F8.MAX_Y - 1;
  for (Y = MIN_Y; Y <= MAX_Y; Y++) {
    ROW_OFFSET = (s8)Y * 64;
    ROW = (u8 *)&lbl_802D49F8 + ROW_OFFSET;
    for (X = MIN_X; X <= MAX_X; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ROW_OFFSET] >= 0) {
        Map802D49F8 *CELL = (Map802D49F8 *)(ROW + (s8)X);
        if (CELL->NO_STOP[0] == 0 && AiMustKeepOffTile(X, Y) == 0 && CELL->units[0] == 0) {
          EvEntry80335B58 *EVENT = MapObjectFind(&MAP_OBJECTS, X, Y, MAP_EVENT_SHOOTER);
          if (EVENT != NULL && EVENT->SHOTS != 0 && EVENT->ITEM == number_of((ItemRec *)ItemGetByIID("IID_ONAGER"))) {
            // the tiles in range and on the side the onager faces that have a target on or next to them
            EvEntry80335B58 *SHOOTER = shooter_at(X, Y);
            AiSiegeTarget SHOT;
            V80298688 COLLECTOR;
            ItemRec *ITEM;
            COLLECTOR.FILTER = FILTER;
            KouhoListClear(&lbl_802F99C0);
            MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
            ITEM = (ItemRec *)ItemGetByIndex(SHOOTER->ITEM);
            {
              u8 MIN_RANGE = ITEM->COMBAT[ITEM_MIN_RANGE];
              u8 AT_Y = SHOOTER->uy;
              u8 AT_X = SHOOTER->ux;
              ((MapProjectByte)AiMarkStrikeTiles)(AT_X, AT_Y, MIN_RANGE, ((ItemRangeWord)ItemGetMaxRange)(ITEM), MAP_GRID_COST);
            }
            ((CellFilterWord)MapCutShooterRange)(&lbl_802D49F8, SHOOTER->ux, SHOOTER->uy, SHOOTER->arg);
            MapVisitReachedTiles((Visitor *)&COLLECTOR, (s8)ITEM->COMBAT[ITEM_MIN_RANGE]);
            if (lbl_802F99C0.count != 0) {
              s32 i;
              SHOT.WEAPON = EVENT->ITEM;
              for (i = 0; i < lbl_802F99C0.count; i++) {
                Pos802F99C0 *AIM = KouhoListGet(&lbl_802F99C0, i);
                SHOT.X = AIM->x;
                SHOT.Y = AIM->y;
                score_shot(EVENT, UNIT, &SHOT);
                if (SHOT.SCORE > BEST) {
                  BEST_X = SHOT.X;
                  BEST = SHOT.SCORE;
                  BEST_Y = SHOT.Y;
                  BEST_WEAPON = SHOT.WEAPON;
                  SHOOTER_X = X;
                  SHOOTER_Y = Y;
                }
              }
            }
          }
        }
      }
    }
  }
  if (BEST != 0x80000000) {
    ((SelectionWord)AiSetDecision)(MIND->MODE, (s8)SHOOTER_X, (s8)SHOOTER_Y, 0, (s8)BEST_X, (s8)BEST_Y, (s8)BEST_WEAPON, 0, 0);
  }
  return lbl_803353C0.done;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file AiShotVisitUnit */
#pragma push
#ifdef __MWERKS__
typedef struct {
  void *VT;
  EvEntry80335B58 *SHOOTER;
  Unit802BB9C4 *UNIT;
  AiSiegeTarget *SHOT;
} ShotAdder;

#pragma push
#pragma force_active on
// adds the score of a hit on an enemy to the shot and takes the score of a hit on a friend off
void AiShotVisitUnit(ShotAdder *ADDER, Unit802BB9C4 *UNIT) {
  AiSiegeTarget HIT;
  s32 HOSTILE;

  HOSTILE = (u8)ForceGetRelation(ADDER->UNIT->GROUP, UNIT->GROUP) == RELATION_HOSTILE;
  HIT.X = ADDER->SHOOTER->ux;
  HIT.Y = ADDER->SHOOTER->uy;
  HIT.UNIT = UNIT;
  HIT.WEAPON = ADDER->SHOT->WEAPON;
  if ((u8)AiSiegeTry(ADDER->UNIT, &HIT)) {
    if ((u8)HOSTILE) {
      ADDER->SHOT->SCORE += HIT.SCORE;
    } else {
      ADDER->SHOT->SCORE -= HIT.SCORE;
    }
  }
}
#else
#pragma push
void Visitor::visit(void *UNIT) {
  VisitorSkipUnit();
}

void Visitor::v1(s8 X, s8 Y) {
  VisitorSkipTile();
}

extern "C" void AiShotVisitUnit(V80298678 *ADDER, Unit802BB9C4 *UNIT) {
  AiSiegeTarget HIT;
  HIT.SCORE = 0;
  const bool HOSTILE = ForceGetRelation(ADDER->UNIT->GROUP, UNIT->GROUP) == RELATION_HOSTILE;
  HIT.X = ADDER->SHOOTER->ux;
  HIT.Y = ADDER->SHOOTER->uy;
  HIT.WEAPON = ADDER->SHOT->WEAPON;
  HIT.UNIT = UNIT;
  if ((u8)AiSiegeTry(ADDER->UNIT, &HIT)) {
    ADDER->SHOT->SCORE += HOSTILE ? HIT.SCORE : -HIT.SCORE;
  }
}

void V80298678::visit(void *UNIT) {
  AiShotVisitUnit(this, static_cast<Unit802BB9C4 *>(UNIT));
}

extern "C" void AiBlastVisitUnit(V80298688 *VISITOR, Unit802BB9C4 *UNIT) {
  if ((u8)VISITOR->FILTER(UNIT)) {
    Pos802F99C0 *ENTRY = KouhoListFind(&lbl_802F99C0, VISITOR->X, VISITOR->Y);
    if (ENTRY == NULL) {
      KouhoListAdd(&lbl_802F99C0, VISITOR->X, VISITOR->Y, 0, 1);
    } else {
      ENTRY->x = VISITOR->X;
      ENTRY->y = VISITOR->Y;
      ENTRY->unit = 0;
      ENTRY->VALUE++;
    }
  }
}

void V80298688::visit(void *UNIT) {
  AiBlastVisitUnit(this, static_cast<Unit802BB9C4 *>(UNIT));
}

extern "C" void AiBlastVisitTile(V80298688 *VISITOR, s8 X, s8 Y) {
  VISITOR->X = X;
  VISITOR->Y = Y;
  u8 ID = lbl_802D49F8.units[X + Y * 64];
  if (ID != 0) {
    VISITOR->visit(unit_by_id(ID));
  }
  MapVisitUnitsAround(VISITOR, X, Y);
}

void V80298688::v1(s8 X, s8 Y) {
  AiBlastVisitTile(this, X, Y);
}
#endif
#pragma pop
#pragma pop

/* tu file AiAttackWithShooter */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
// collects the targets a shooter can hit
struct V80298668 : V8028ED40 {
#ifdef __MWERKS__
  virtual void VISIT(Unit802BB9C4 *U);
#else
  void visit(void *UNIT) override;
#endif
  StealTargetPredicate FILTER;
};
}

#ifndef __MWERKS__
extern "C" void AiShooterVisitUnit(V80298668 *VISITOR, Unit802BB9C4 *UNIT) {
  if ((u8)VISITOR->FILTER(UNIT)) {
    KouhoListAdd(&lbl_802F99C0, UNIT->UX, UNIT->UY, UNIT->ID, 0);
  }
}

void V80298668::visit(void *UNIT) {
  AiShooterVisitUnit(this, static_cast<Unit802BB9C4 *>(UNIT));
}
#endif
extern "C" {
typedef void (*SelectionTarget)(s32, s8, s8, Unit802BB9C4 *, s8, s8, s8, s32, s32);
}

#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern "C" {
#pragma push
#pragma force_active on
// the same for the shooters that fire at one unit: picks the shooter to walk to and its target
u8 AiAttackWithShooter(StealTargetPredicate FILTER, u8 MODE) {
  G802F99A8 *MIND = &lbl_802F99A8;
  Map802D49F8 *MAP = &lbl_802D49F8;
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)MIND->UNIT;
  u8 MIN_RANGE;
  u8 AT_Y;
  u8 AT_X;
  s32 BEST;
  Unit802BB9C4 *BEST_UNIT;
  u8 BEST_X;
  u8 BEST_Y;
  u16 BEST_WEAPON;
  s32 ROW_OFFSET;
  u8 *ROW;
  int Y;
  int X;
  int UNIT_X;
  int UNIT_Y;
  int MIN_X;
  int MAX_X;
  int MAX_Y;
  s32 MOVE;
  int MIN_Y;

  MIND->MODE = MODE;
  if ((u8)UnitTstSkill((u32 *)UNIT->SKILLS, SID_SHOOT) == 0) {
    return 0;
  }
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y * 64)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  UNIT_X = UNIT->X;
  UNIT_Y = UNIT->Y;
  BEST = 0x80000000;
  BEST_UNIT = 0;
  MOVE = UnitGetMove(UNIT);
  MIN_X = UNIT_X - MOVE;
  if (MIN_X < lbl_802D49F8.MIN_X) MIN_X = lbl_802D49F8.MIN_X;
  MIN_Y = UNIT_Y - MOVE;
  if (MIN_Y < lbl_802D49F8.MIN_Y) MIN_Y = lbl_802D49F8.MIN_Y;
  MAX_X = UNIT_X + MOVE;
  if (MAX_X > lbl_802D49F8.MAX_X - 1) MAX_X = lbl_802D49F8.MAX_X - 1;
  MAX_Y = UNIT_Y + MOVE;
  if (MAX_Y > lbl_802D49F8.MAX_Y - 1) MAX_Y = lbl_802D49F8.MAX_Y - 1;
  for (Y = MIN_Y; Y <= MAX_Y; Y++) {
    ROW_OFFSET = (s8)Y * 64;
    ROW = (u8 *)&lbl_802D49F8 + ROW_OFFSET;
    for (X = MIN_X; X <= MAX_X; X++) {
      if (lbl_802D49F8.MOVE_STEPS[(s8)X + ROW_OFFSET] >= 0) {
        Map802D49F8 *CELL = (Map802D49F8 *)(ROW + (s8)X);
        if (CELL->NO_STOP[0] == 0 && AiMustKeepOffTile(X, Y) == 0 && CELL->units[0] == 0) {
          EvEntry80335B58 *EVENT = MapObjectFind(&MAP_OBJECTS, X, Y, MAP_EVENT_SHOOTER);
          if (EVENT != NULL && EVENT->SHOTS != 0 && EVENT->ITEM != number_of((ItemRec *)ItemGetByIID("IID_ONAGER"))) {
            // the targets in range and on the side the shooter faces
            EvEntry80335B58 *SHOOTER = shooter_at(X, Y);
            AiSiegeTarget SHOT;
            V80298668 COLLECTOR;
            ItemRec *ITEM;
            COLLECTOR.FILTER = FILTER;
            KouhoListClear(&lbl_802F99C0);
            MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
            ITEM = (ItemRec *)ItemGetByIndex(SHOOTER->ITEM);
            {
              MIN_RANGE = ITEM->COMBAT[ITEM_MIN_RANGE];
              AT_Y = SHOOTER->uy;
              AT_X = SHOOTER->ux;
              ((MapProjectByte)AiMarkStrikeTiles)(AT_X, AT_Y, MIN_RANGE, ((ItemRangeWord)ItemGetMaxRange)(ITEM), MAP_GRID_COST);
            }
            ((CellFilterWord)MapCutShooterRange)(&lbl_802D49F8, SHOOTER->ux, SHOOTER->uy, SHOOTER->arg);
            MapVisitReachedUnits((Visitor *)&COLLECTOR, (s8)ITEM->COMBAT[ITEM_MIN_RANGE]);
            if (lbl_802F99C0.count != 0) {
              s32 i;
              SHOT.X = X;
              SHOT.Y = Y;
              SHOT.WEAPON = EVENT->ITEM;
              for (i = 0; i < lbl_802F99C0.count; i++) {
                u8 ID = KouhoListGet(&lbl_802F99C0, i)->unit;
                SHOT.UNIT = unit_by_id(ID);
                if ((u8)AiSiegeTry(UNIT, &SHOT) && SHOT.SCORE > BEST) {
                  BEST_X = SHOT.X;
                  BEST = SHOT.SCORE;
                  BEST_Y = SHOT.Y;
                  BEST_WEAPON = SHOT.WEAPON;
                  BEST_UNIT = SHOT.UNIT;
                }
              }
            }
          }
        }
      }
    }
  }
  if (BEST_UNIT != 0) {
    ((SelectionTarget)AiSetDecision)(MIND->MODE, (s8)BEST_X, (s8)BEST_Y, BEST_UNIT, BEST_UNIT->X, BEST_UNIT->Y, (s8)BEST_WEAPON, 0, 0);
  }
  return lbl_803353C0.done;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file AiTargetIsInReach */
#pragma push
#ifdef PORT_GAME_SDK
int abs(int);
#endif

#pragma force_active on
// 1 when a target is no further away than the unit can walk and its weapon reach. what lies between them doesn't count
s32 AiTargetIsInReach(Unit802BB9C4 *UNIT, Unit802BB9C4 *TARGET, ItemSlot *SLOT) {
  s8 TARGET_X = TARGET->X;
  s8 UNIT_X = UNIT->X;
  s32 DISTANCE;
  u8 RANGE;

  DISTANCE = (abs)(UNIT_X - TARGET_X) + (abs)(UNIT->Y - TARGET->Y);
  if (SLOT->ITEM != 0) {
    RANGE = (s32)ItemGetMaxRangeFor(SLOT->ITEM, UNIT);
  } else {
    RANGE = 0;
  }
  { s32 MOVE = UnitGetMove(UNIT); return DISTANCE <= MOVE + RANGE; }
}
#pragma pop

/* tu file AiAttackRanged */
#pragma push
// ID is declared last, which fixes its register
#pragma use_lmw_stmw on

#ifdef __MWERKS__
s32 AiFindRangedTile(Unit802BB9C4 *UNIT, AiSiegeTarget *ATTACK);
#endif

static inline void find_unit(u8 ID, Unit802BB9C4 **OUT) {
  if (ID != 0) {
    *OUT = &lbl_802BB9C4[ID - 1];
    return;
  }
  *OUT = NULL;
}

static inline u8 max_range(ItemSlot *SLOT, Unit802BB9C4 *UNIT) {
  return SLOT->ITEM ? ItemGetMaxRangeFor(SLOT->ITEM, UNIT) : 0;
}

static inline u8 min_range(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline s32 distance(s8 AX, s8 AY, s8 BX, s8 BY) {
  s32 DY = (abs)(AY - BY);
  s32 DX = (abs)(AX - BX);
  DX += DY;
  return DX;
}

static inline u8 outside_map(s8 X, s8 Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) {
    RESULT = 1;
  }
  return RESULT;
}

#pragma force_active on
// picks the weapon, the target and the tile for an attack from at least two tiles away
u8 AiAttackRanged(StealTargetPredicate FILTER, s32 MODE) {
  int DISTANCE;
  Map802D49F8 *MAP;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *TARGET;
  s32 BEST;
  G802F99A8 *MIND;
  Unit802BB9C4 *BEST_TARGET;
  u8 BEST_X;
  ItemSlot *SLOT;
  u8 BEST_Y;
  u16 BEST_SLOT;
  s32 i;
  s8 TARGET_X;
  s8 TARGET_Y;
  s8 SELF_X;
  s8 SELF_Y;
  s32 ID;

  AiSiegeTarget ATTACK;
  u8 FACTIONS[8];

  MIND = &lbl_802F99A8;
  MAP = &lbl_802D49F8;
  MIND->MODE = MODE;
  BEST = 0x80000000;
  BEST_TARGET = NULL;
  UNIT = (Unit802BB9C4 *)MIND->UNIT;
  if ((lbl_803353C0.flagsS & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y << 6)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (!(u8)UnitCanWield(UNIT, SLOT->ITEM)) {
      continue;
    }
    ATTACK.WEAPON = i;
    FactionMaskForQuery(FACTIONS_HOSTILE, FACTIONS);
    for (ID = 1; ID <= 0x9F; ID++) {
      find_unit(ID, &TARGET);
      if (TARGET->PERSON == NULL) {
        continue;
      }
      if (!FACTIONS[TARGET->GROUP->FACTION]) {
        continue;
      }
      if (!(u8)FILTER(TARGET)) {
        continue;
      }
      TARGET_Y = TARGET->Y;
      SELF_Y = UNIT->Y;
      TARGET_X = TARGET->X;
      SELF_X = UNIT->X;
      DISTANCE = distance(SELF_X, SELF_Y, TARGET_X, TARGET_Y);
      if (DISTANCE > UnitGetMove(UNIT) + max_range(SLOT, UNIT)) {
        continue;
      }
      if (TARGET->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED)) {
        continue;
      }
      if (outside_map(TARGET->X, TARGET->Y)) {
        continue;
      }
      // the tiles it can be hit from
      AiMarkStrikeTiles(TARGET->X, TARGET->Y, min_range(SLOT), max_range(SLOT, UNIT), MAP_GRID_COST);
      ATTACK.UNIT = TARGET;
      if ((u8)AiFindRangedTile(UNIT, &ATTACK) && ATTACK.SCORE > BEST) {
        BEST_X = ATTACK.X;
        BEST = ATTACK.SCORE;
        BEST_Y = ATTACK.Y;
        BEST_SLOT = ATTACK.WEAPON;
        BEST_TARGET = ATTACK.UNIT;
      }
    }
  }
  if (BEST_TARGET != NULL) {
    if (BEST_SLOT < 4) {
      UnitEquipWeapon(UNIT, BEST_SLOT);
    }
    AiSetDecision((s8)MIND->MODE, BEST_X, BEST_Y, BEST_TARGET, BEST_TARGET->X, BEST_TARGET->Y, BEST_SLOT, 0, 0);
  }
  return (u8)lbl_803353C0.doneS;
}
#pragma pop

/* tu file AiAttackMelee */
#pragma push
// ID is declared last, which fixes its register
#pragma use_lmw_stmw on
#ifdef __MWERKS__
s32 AiFindMeleeTile(Unit802BB9C4 *UNIT, AiSiegeTarget *ATTACK);
#endif

#pragma force_active on
// the same for an attack from the tile next to the target
u8 AiAttackMelee(StealTargetPredicate FILTER, s32 MODE) {
  int DISTANCE;
  Map802D49F8 *MAP;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *TARGET;
  s32 BEST;
  G802F99A8 *MIND;
  Unit802BB9C4 *BEST_TARGET;
  u8 BEST_X;
  ItemSlot *SLOT;
  u8 BEST_Y;
  u16 BEST_SLOT;
  s32 i;
  s8 TARGET_X;
  s8 TARGET_Y;
  s8 SELF_X;
  s8 SELF_Y;
  s32 ID;

  AiSiegeTarget ATTACK;
  u8 FACTIONS[8];

  MIND = &lbl_802F99A8;
  MAP = &lbl_802D49F8;
  MIND->MODE = MODE;
  BEST = 0x80000000;
  BEST_TARGET = NULL;
  UNIT = (Unit802BB9C4 *)MIND->UNIT;
  if ((lbl_803353C0.flagsS & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y << 6)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (!(u8)UnitCanWield(UNIT, SLOT->ITEM)) {
      continue;
    }
    ATTACK.WEAPON = i;
    FactionMaskForQuery(FACTIONS_HOSTILE, FACTIONS);
    for (ID = 1; ID <= 0x9F; ID++) {
      find_unit(ID, &TARGET);
      if (TARGET->PERSON == NULL) {
        continue;
      }
      if (!FACTIONS[TARGET->GROUP->FACTION]) {
        continue;
      }
      if (!(u8)FILTER(TARGET)) {
        continue;
      }
      TARGET_Y = TARGET->Y;
      SELF_Y = UNIT->Y;
      TARGET_X = TARGET->X;
      SELF_X = UNIT->X;
      DISTANCE = distance(SELF_X, SELF_Y, TARGET_X, TARGET_Y);
      if (DISTANCE > UnitGetMove(UNIT) + max_range(SLOT, UNIT)) {
        continue;
      }
      if (TARGET->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED)) {
        continue;
      }
      if (outside_map(TARGET->X, TARGET->Y)) {
        continue;
      }
      // the tiles it can be hit from
      AiMarkStrikeTiles(TARGET->X, TARGET->Y, min_range(SLOT), max_range(SLOT, UNIT), MAP_GRID_COST);
      ATTACK.UNIT = TARGET;
      if ((u8)AiFindMeleeTile(UNIT, &ATTACK) && ATTACK.SCORE > BEST) {
        BEST_X = ATTACK.X;
        BEST = ATTACK.SCORE;
        BEST_Y = ATTACK.Y;
        BEST_SLOT = ATTACK.WEAPON;
        BEST_TARGET = ATTACK.UNIT;
      }
    }
  }
  if (BEST_TARGET != NULL) {
    if (BEST_SLOT < 4) {
      UnitEquipWeapon(UNIT, BEST_SLOT);
    }
    AiSetDecision((s8)MIND->MODE, BEST_X, BEST_Y, BEST_TARGET, BEST_TARGET->X, BEST_TARGET->Y, BEST_SLOT, 0, 0);
  }
  return (u8)lbl_803353C0.doneS;
}
#pragma pop

/* tu file AiAttackBest */
#pragma push
#pragma use_lmw_stmw on

#ifdef __MWERKS__
u8 AiFindNewWeaponAttack(StealTargetPredicate FILTER, char *NAME, AiSiegeTarget *BEST, s32 FLAG);
#endif

static inline Unit802BB9C4 *unit_by_id__6(u8 ID) {
  return ID ? &lbl_802BB9C4[ID - 1] : NULL;
}

static inline u8 outside_map__6(s8 X, s8 Y) {
  u8 RESULT = 0;
  if (X < lbl_802D49F8.MIN_X || lbl_802D49F8.MAX_X - 1 < X || Y < lbl_802D49F8.MIN_Y || lbl_802D49F8.MAX_Y - 1 < Y) {
    RESULT = 1;
  }
  return RESULT;
}

static inline u8 max_range__6(ItemRec **ITEM, Unit802BB9C4 *UNIT) {
  return *ITEM ? ItemGetMaxRangeFor(*ITEM, UNIT) : 0;
}

static inline u8 min_range__6(ItemRec **ITEM) {
  return *ITEM ? (*ITEM)->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline void equip(Unit802BB9C4 *UNIT, u16 SLOT) {
  if (SLOT < 4) {
    UnitEquipWeapon(UNIT, SLOT);
  }
}

static inline s8 x_of(Unit802BB9C4 *UNIT) { return UNIT->X; }
static inline s8 y_of(Unit802BB9C4 *UNIT) { return UNIT->Y; }

#pragma force_active on
// picks an attack for a unit: of all its weapons and all targets in reach the one with the best score, and vortex if that
// is better still. the choice goes to lbl_802F99A8
u8 AiAttackBest(StealTargetPredicate FILTER, s32 MODE) {
  Map802D49F8 *MAP;
  Unit802BB9C4 *UNIT;
  s32 BEST;
  Unit802BB9C4 *BEST_TARGET;
  u8 BEST_X;
  u8 BEST_Y;
  s32 BEST_SLOT;
  G802F99A8 *MIND;
  ItemRec **ITEM;
  s32 SLOT;
  s32 i;
  Unit802BB9C4 *TARGET;
  s32 DISTANCE;
  u8 SAVED_MODE;
  AiSiegeTarget ATTACK;
  u8 FACTIONS[8];

  MIND = &lbl_802F99A8;
  MAP = &lbl_802D49F8;
  BEST = 0x80000000;
  BEST_TARGET = NULL;
  MIND->MODE = MODE;
  UNIT = (Unit802BB9C4 *)MIND->UNIT;
  if ((lbl_803353C0.flagsS & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + (UNIT->Y * 64)] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  for (SLOT = 0; SLOT < 4; SLOT++) {
    ITEM = (ItemRec **)UnitGetItem(UNIT, SLOT);
    if (*ITEM == NULL) {
      break;
    }
    if (!UnitCanWield(UNIT, (ItemRec *)*ITEM)) {
      continue;
    }
    ATTACK.WEAPON = SLOT;
    FactionMaskForQuery(FACTIONS_HOSTILE, FACTIONS);
    for (i = 1; i <= 0x9F; i++) {
      TARGET = unit_by_id__6(i);
      if (TARGET->PERSON == NULL || FACTIONS[TARGET->GROUP->FACTION] == 0 || !(u8)FILTER(TARGET)) {
        continue;
      }
      DISTANCE = distance(x_of(UNIT), y_of(UNIT), x_of(TARGET), y_of(TARGET));
      if (DISTANCE > UnitGetMove(UNIT) + max_range__6(ITEM, UNIT)) {
        continue;
      }
      if (TARGET->FLAGS & (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED)) {
        continue;
      }
      if (outside_map__6(TARGET->X, TARGET->Y)) {
        continue;
      }
      // the tiles it can be hit from
      AiMarkStrikeTiles(TARGET->X, TARGET->Y, min_range__6(ITEM), max_range__6(ITEM, UNIT), MAP_GRID_COST);
      ATTACK.UNIT = TARGET;
      if ((u8)AiFindAttackTile(UNIT, &ATTACK) && ATTACK.SCORE > BEST) {
        BEST_X = ATTACK.X;
        BEST = ATTACK.SCORE;
        BEST_Y = ATTACK.Y;
        BEST_SLOT = ATTACK.WEAPON;
        BEST_TARGET = ATTACK.UNIT;
      }
    }
  }
  if (UnitTstSkill(UNIT->SKILLS, SID_FLUTTER)) {
    SAVED_MODE = MIND->MODE;
    if (AiFindNewWeaponAttack(FILTER, "IID_FLUTTER", &ATTACK, MIND_VORTEX)) {
      if (ATTACK.SCORE > BEST) {
        BEST_X = ATTACK.X;
        BEST_Y = ATTACK.Y;
        ATTACK.WEAPON = 0xFFFF;
        BEST_SLOT = ATTACK.WEAPON;
        BEST_TARGET = ATTACK.UNIT;
      } else {
        MIND->MODE = SAVED_MODE;
      }
    } else {
      MIND->MODE = SAVED_MODE;
    }
  }
  if (BEST_TARGET != NULL) {
    equip(UNIT, BEST_SLOT);
    AiSetDecision(MIND->MODE, BEST_X, BEST_Y, BEST_TARGET, BEST_TARGET->X, BEST_TARGET->Y, BEST_SLOT, 0, 0);
  }
  return (u8)lbl_803353C0.doneS;
}
#pragma pop
