#include "game/byte_pointer_vtbl.h"
#include "m2c/m2c_prelude.h"
#include "game/visitor_and_preview_vtbl.h"
#include "game/proto/ai_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/unit_stats.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"
#include "game/ai/steal_target_visitor.h"
#include "game/proto/ai_functions_apart.h"
#ifndef __MWERKS__
#include "game/item/item_record.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_802833E0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "TBL_STEALITEMS";
}

/* tu file AiStealFromReached */
#pragma push
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void MapVisitReachedTiles(void *v, s8 min);
#endif

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

static inline const char *name_of(ItemSlot *SLOT) {
  if (SLOT->ITEM) {
    return SLOT->ITEM->name;
  }
  return NULL;
}

// the place of an item in a list of names, -1 when it isn't in it or the thief can't take it
static inline s32 steal_rank(Unit802BB9C4 *UNIT, ItemSlot *SLOT, PORT_BP32(char) *NAMES) {
  s32 RANK;
  if (!(u8)UnitCanSteal(UNIT, SLOT)) {
    return -1;
  }
  RANK = 0;
  while (PORT_BPTR(char, *NAMES)) {
    if (strcmp(name_of(SLOT), PORT_BPTR(char, *NAMES)) == 0) {
      return RANK;
    }
    NAMES++;
    RANK++;
  }
  return -1;
}

#pragma opt_loop_invariants off
#pragma force_active on
// steals from a target the thief can walk up to. the names in TBL_STEALITEMS are in the order the computer wants them, the
// first one that anyone has is taken
u8 AiStealFromReached(Unit802BB9C4 *THIEF, StealTargetPredicate FILTER) {
#ifdef __MWERKS__
  StealTargetVisitor COLLECTOR;
#endif
  ItemSlot *SLOT;
  s8 j;
  s8 TARGET_SLOT;
  s8 BEST_SLOT;
  s32 BEST;
  s32 TARGET_RANK;
  Unit802BB9C4 *BEST_TARGET;
  s32 i;
  Unit802BB9C4 *TARGET;
  s32 RANK;
  s16 FROM_X;
  s16 FROM_Y;
  s32 X;
  s32 Y;

  BEST = 0x7FFFFFFF;
  if (!UnitTstSkill(THIEF->SKILLS, SID_STEAL)) {
    return 0;
  }
#ifdef __MWERKS__
  COLLECTOR.VT = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.UNIT = THIEF;
  COLLECTOR.VT = STATIC_VTABLE(lbl_802A01A0);
  COLLECTOR.PREDICATE = FILTER;
  KouhoListClear(&lbl_802F99C0);
  MapVisitReachedTiles(&COLLECTOR, 0);
#else
  port_steal_targets(THIEF, FILTER);
#endif
  for (i = 0; i < lbl_802F99C0.count; i++) {
    TARGET = KouhoGetUnit(KouhoListGet(&lbl_802F99C0, i));
    if ((u8)UnitIsFasterThan(THIEF, TARGET)) {
      TARGET_SLOT = -1;
      TARGET_RANK = -1;
      for (j = 0; j < 8; j++) {
        SLOT = UnitGetItemChecked(TARGET, j);
        if (SLOT->ITEM) {
          RANK = steal_rank(THIEF, SLOT, IdentFind2("TBL_STEALITEMS"));
          if (RANK >= 0) {
            TARGET_SLOT = j;
            TARGET_RANK = RANK;
            break;
          }
        }
      }
      if (TARGET_SLOT >= 0 && BEST > TARGET_RANK) {
        BEST = TARGET_RANK;
        BEST_TARGET = TARGET;
        BEST_SLOT = TARGET_SLOT;
      }
    }
  }
  if (BEST != 0x7FFFFFFF) {
    X = BEST_TARGET->X;
    Y = BEST_TARGET->Y;
    AiFindTileBeside((u8 *)THIEF, X, Y, &FROM_X, &FROM_Y);
    THIEF->UTIMES_DONE++;
    AiSetDecision(MIND_STEAL, (s8)FROM_X, (s8)FROM_Y, BEST_TARGET, X, Y, BEST_SLOT, 0, 0);
  }
  return lbl_803353C0.done;
}
#pragma pop

/* tu file AiSteal */
#pragma push
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void MapFillGrid(void *, s32, s32);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(void *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif

static inline s32 steal_rank__1(Unit802BB9C4 *UNIT, ItemSlot *SLOT, PORT_BP32(char) *NAMES) {
  s32 RANK;
  if (!(u8)UnitCanSteal(UNIT, SLOT)) {
    return -1;
  }
  RANK = 0;
  while (PORT_BPTR(char, *NAMES)) {
    if (strcmp(name_of(SLOT), PORT_BPTR(char, *NAMES)) == 0) {
      return RANK;
    }
    NAMES++;
    RANK++;
  }
  return -1;
}

#pragma opt_loop_invariants off
static inline u8 steal_item(Unit802BB9C4 *THIEF, StealTargetPredicate FILTER) {
#ifdef __MWERKS__
  StealTargetVisitor COLLECTOR;
#endif
  s8 TARGET_SLOT;
  s8 j;
  ItemSlot *SLOT;
  s8 BEST_SLOT;
  s32 BEST;
  s32 TARGET_RANK;
  Unit802BB9C4 *BEST_TARGET;
  s32 i;
  Unit802BB9C4 *TARGET;
  s32 RANK;
  s16 FROM_X;
  s16 FROM_Y;
  s32 X;
  s32 Y;

  BEST = 0x7FFFFFFF;
  if (!UnitTstSkill(THIEF->SKILLS, SID_STEAL)) {
    return 0;
  }
#ifdef __MWERKS__
  COLLECTOR.VT = VTABLE_ADDRESS_8028EBE0(__vt__9V8028ED40);
  COLLECTOR.UNIT = THIEF;
  COLLECTOR.VT = STATIC_VTABLE(lbl_802A01A0);
  COLLECTOR.PREDICATE = FILTER;
  KouhoListClear(&lbl_802F99C0);
  MapVisitReachedTiles(&COLLECTOR, 0);
#else
  port_steal_targets(THIEF, FILTER);
#endif
  for (i = 0; i < lbl_802F99C0.count; i++) {
    TARGET = KouhoGetUnit(KouhoListGet(&lbl_802F99C0, i));
    if ((u8)UnitIsFasterThan(THIEF, TARGET)) {
      TARGET_SLOT = -1;
      TARGET_RANK = -1;
      for (j = 0; j < 8; j++) {
        SLOT = UnitGetItemChecked(TARGET, j);
        if (SLOT->ITEM) {
          RANK = steal_rank__1(THIEF, SLOT, IdentFind2("TBL_STEALITEMS"));
          if (RANK >= 0) {
            TARGET_SLOT = j;
            TARGET_RANK = RANK;
            break;
          }
        }
      }
      if (TARGET_SLOT >= 0 && BEST > TARGET_RANK) {
        BEST = TARGET_RANK;
        BEST_TARGET = TARGET;
        BEST_SLOT = TARGET_SLOT;
      }
    }
  }
  if (BEST != 0x7FFFFFFF) {
    X = BEST_TARGET->X;
    Y = BEST_TARGET->Y;
    AiFindTileBeside((u8 *)THIEF, X, Y, &FROM_X, &FROM_Y);
    THIEF->UTIMES_DONE++;
    AiSetDecision(MIND_STEAL, (s8)FROM_X, (s8)FROM_Y, BEST_TARGET, X, Y, BEST_SLOT, 0, 0);
  }
  return lbl_803353C0.done;
}

#pragma force_active on
// the same after marking the tiles the thief can move to
u8 AiSteal(Unit802BB9C4 *THIEF, StealTargetPredicate FILTER) {
  Map802D49F8 *MAP = &lbl_802D49F8;

  if (!UnitTstSkill(THIEF->SKILLS, SID_STEAL)) {
    return 0;
  }
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (THIEF->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[THIEF->X + (THIEF->Y << 6)] = 0;
  } else {
    AiMeasureMoves(THIEF, MAP_GRID_MOVE, -1);
  }
  return steal_item(THIEF, FILTER);
}
#pragma pop
