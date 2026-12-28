#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/ai_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/steal_target_filters.h"
#include "game/proto/ai_heal_item.h"
#include "game/proto/system_functions.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/unit_stats.h"
#include "game/proto/ai_search.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/target_list.h"
#include "game/ai/ai_state.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027CE38(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "IID_VULNERARY";
  P[8] = "IID_ELIXIR";
}

/* tu file AiUseFriendsHealingItem */
#pragma push
#pragma use_lmw_stmw on

u8 UnitGetItemCount(Unit802BB9C4 *arg0);
#ifdef __MWERKS__
void MapFillGrid(Map802D49F8 *arg0, s32 arg1, s32 arg2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(Map802D49F8 *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif

#ifdef PORT_GAME_SDK
s32 abs(s32 arg0);
#endif
s32 UnitGiveItem(Unit802BB9C4 *arg0, ItemSlot *arg1);
s32 UnitSearchItem(sptr arg0, uptr arg1);
void UnitDelItem(Unit802BB9C4 *arg0, s8 arg1);

/* the strings live in one pool ("-"); these belong to other functions of this file */
static void pool_prefix(const char **p) {
  p[0] = "-";
  p[1] = "C";
  p[2] = "B";
  p[3] = "A";
  p[4] = "\202\310\202\265";
  p[5] = "\203v\203\214\203C\203\204\201[";
  p[6] = "\202b\202o";
}
#pragma force_active on

static inline u8 kind_of(ItemRec *ITEM) {
  if (ITEM != NULL) return ITEM->TYPE;
  return ITEM_KIND_NONE;
}

static inline u8 use_of(ItemRec *ITEM) {
  if (ITEM != NULL) return ITEM->USE;
  return ITEM_KIND_NONE;
}

// the hp an item gives back
static inline s8 healing_of(Unit802BB9C4 *UNIT, ItemSlot *SLOT) {
  ItemRec *ITEM = SLOT->ITEM;
  if (ITEM == ItemGetByIID("IID_VULNERARY")) return 10;
  if (ITEM == ItemGetByIID("IID_ELIXIR")) return UnitGetMaxHP(UNIT);
  return 0;
}

// the item that comes closest to the hp the unit has lost, or the one with fewer uses when both heal the same
static inline ItemSlot *better_item(Unit802BB9C4 *UNIT, ItemSlot *FIRST, ItemSlot *SECOND) {
  ItemSlot *LARGER = FIRST;
  ItemSlot *SMALLER = SECOND;
  s8 SECOND_HEALS = healing_of(UNIT, SECOND);
  s8 LESS = SECOND_HEALS;
  s8 MORE = healing_of(UNIT, FIRST);
  s8 HP_LOST;
  if (SECOND_HEALS != MORE) {
    if (SECOND_HEALS > MORE) {
      LESS = MORE;
      MORE = SECOND_HEALS;
      SMALLER = FIRST;
      LARGER = SECOND;
    }
    HP_LOST = UnitGetMaxHP(UNIT) - UNIT->UHP;
    if ((abs)(HP_LOST - LESS) <= (abs)(HP_LOST - MORE)) return SMALLER;
    return LARGER;
  }
  {
    u8 FIRST_USES = FIRST->USES;
    if (SECOND->USES < FIRST_USES) return SECOND;
    if (SECOND->USES > FIRST_USES) return FIRST;
    return SECOND;
  }
}

// lets a hurt unit take a healing item out of the bag of a friend it can walk up to and use it at once
u8 AiUseFriendsHealingItem(Unit802BB9C4 *UNIT) {
  Map802D49F8 *MAP = &lbl_802D49F8;
  Unit802BB9C4 *BEST_FRIEND;
  s8 BEST_SLOT;
  ItemSlot *BEST;
  s32 I;
  Unit802BB9C4 *FRIEND;
  s8 SLOT;
  ItemSlot *CANDIDATE;
  ItemSlot *CHOICE;
  s8 NEW_SLOT;
  s16 X;
  s16 Y;

  if (UnitGetItemCount(UNIT) >= 4) {
    return 0;
  }
  if ((lbl_803353C0.flags & AI_IN_PLACE) || (UNIT->FLAGS2 & UNIT_AI_IN_PLACE)) {
    MapFillGrid(MAP, MAP_GRID_MOVE, -1);
    MapUseOwnGrid(MAP, MAP_GRID_MOVE);
    MAP->TAIL.DIST[UNIT->X + UNIT->Y * 64] = 0;
  } else {
    AiMeasureMoves(UNIT, MAP_GRID_MOVE, -1);
  }
  AiStealListTargets(UNIT, AiTargetIsSameArmy);
  BEST_FRIEND = NULL;
  BEST = NULL;
  for (I = 0; I < lbl_802F99C0.count; I++) {
    FRIEND = KouhoGetUnit(KouhoListGet(&lbl_802F99C0, I));
    for (SLOT = 4; SLOT < 8; SLOT++) {
      ItemRec *ITEM = UnitGetItemChecked(FRIEND, SLOT)->ITEM;
      if (ITEM == NULL) break;
      if (kind_of(ITEM) != ITEM_KIND_ITEM || use_of(ITEM) != ITEM_USE_HEAL) continue;
      CANDIDATE = UnitGetItemChecked(FRIEND, SLOT);
      if (BEST == NULL) {
        BEST_FRIEND = FRIEND;
        BEST_SLOT = SLOT;
        BEST = CANDIDATE;
        continue;
      }
      CHOICE = better_item(UNIT, BEST, CANDIDATE);
      if (CHOICE != BEST) {
        BEST_FRIEND = FRIEND;
        BEST_SLOT = SLOT;
        BEST = CHOICE;
      }
    }
  }
  if (BEST_FRIEND != NULL) {
    AiFindTileBeside((u8 *)UNIT, BEST_FRIEND->X, BEST_FRIEND->Y, &X, &Y);
    UnitGiveItem(UNIT, BEST);
    NEW_SLOT = UnitSearchItem((sptr)UNIT, (uptr)BEST->ITEM);
    UnitDelItem(BEST_FRIEND, BEST_SLOT);
    AiSetDecision(MIND_USE_FRIENDS_ITEM, X, Y, UNIT, X, Y, NEW_SLOT, 0, 0);
  }
  return lbl_803353C0.done;
}
#pragma pop

/* tu file AiUseHealingItem */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#pragma opt_common_subs off

typedef ItemRec Item__1;
typedef ItemSlot Slot__1;
#ifdef __MWERKS__
typedef struct {
  u8 PAD[0x19E];
  s8 X;
  s8 Y;
  u8 PAD1A0[0x1A8 - 0x1A0];
  u8 UHP;
  u8 PAD1A9[0x1EC - 0x1A9];
  Slot__1 ITEMS[4];
  u8 PAD20C[0x254 - 0x20C];
  u32 FLAGS2;
} Unit__1;
#else
typedef Unit802BB9C4 Unit__1;
#endif

static inline void write_healing(Unit__1 *UNIT, Slot__1 *SLOT, s8 *OUT) {
  Item__1 *ITEM = SLOT->ITEM;
  if (ITEM == ItemGetByIID("IID_VULNERARY")) {
    *OUT = 10;
    return;
  }
  if (ITEM == ItemGetByIID("IID_ELIXIR")) {
    *OUT = UnitGetMaxHP((Unit802BB9C4 *)UNIT);
    return;
  }
  *OUT = 0;
}

static inline s8 healing_of__1(Unit__1 *UNIT, Slot__1 *SLOT) {
  Item__1 *ITEM = SLOT->ITEM;
  if (ITEM == ItemGetByIID("IID_VULNERARY")) {
    return 10;
  }
  if (ITEM == ItemGetByIID("IID_ELIXIR")) {
    return UnitGetMaxHP((Unit802BB9C4 *)UNIT);
  }
  return 0;
}

typedef struct { Slot__1 *CHOICE; Slot__1 *OTHER; s8 HEALS; } Pair;

// better_item with the arguments the other way round
static inline Slot__1 *better_item__1(Unit__1 *UNIT, Slot__1 *FIRST, Slot__1 *SECOND, Pair *PAIR, Slot__1 **OTHER) {
  u8 FIRST_USES;
  s8 LESS;
  s8 MORE;
  u8 SECOND_USES;
  s8 HP_LOST;
  s32 OFF_BY;

  PAIR->CHOICE = FIRST;
  (*OTHER) = SECOND;
  write_healing(UNIT, FIRST, &PAIR->HEALS);
  LESS = PAIR->HEALS;
  MORE = healing_of__1(UNIT, SECOND);
  if (PAIR->HEALS != MORE) {
    if (PAIR->HEALS > MORE) {
      LESS = MORE;
      MORE = PAIR->HEALS;
      PAIR->CHOICE = SECOND;
      (*OTHER) = FIRST;
    }
    HP_LOST = UnitGetMaxHP((Unit802BB9C4 *)UNIT) - UNIT->UHP;
    OFF_BY = (abs)(HP_LOST - MORE);
    return (abs)(HP_LOST - LESS) <= OFF_BY ? PAIR->CHOICE : (*OTHER);
  }
  SECOND_USES = SECOND->USES;
  if ((FIRST_USES = FIRST->USES) < SECOND_USES) {
    return FIRST;
  }
  if (FIRST_USES > SECOND_USES) {
    return SECOND;
  }
  return FIRST;
}

static inline void use_item(Unit__1 *UNIT, s8 X, s8 Y, s8 SLOT) {
  AiSetDecision(MIND_USE, X, Y, UNIT, X, Y, SLOT, 0, 0);
}

#pragma force_active on
// lets a hurt unit use the healing item in its bag that fits best, on the least dangerous tile it can move to
s32 AiUseHealingItem(void *UNIT) {
  Slot__1 *SLOT;
  u8 *CURSOR;
  Slot__1 *OTHER;
  Slot__1 *BEST;
  Pair PAIR;
  s32 i;
  s32 j;
  s16 X;
  s16 Y;

  BEST = NULL;
  for (i = 0, CURSOR = (u8 *)UNIT; i < 4; i++, CURSOR += sizeof(Slot__1)) {
#ifdef __MWERKS__
    SLOT = (Slot__1 *)(CURSOR + (uptr)&(((Unit__1 *)0)->ITEMS));
#else
    // the scan covers the four item slots after the four weapon slots
    SLOT = &((Unit__1 *)UNIT)->ITEMS[4 + i];
#endif
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (SLOT->ITEM->TYPE == ITEM_KIND_ITEM && SLOT->ITEM->USE == ITEM_USE_HEAL) {
      if (BEST == NULL) {
        BEST = SLOT;
      } else {
        BEST = better_item__1(UNIT, BEST, SLOT, &PAIR, &OTHER);
      }
    }
  }
  if (BEST != NULL) {
    for (j = 4; j < 8; j++) {
      if (BEST == UnitGetItemChecked(UNIT, j)) {
        break;
      }
    }
    X = ((Unit__1 *)UNIT)->X;
    Y = ((Unit__1 *)UNIT)->Y;
    if (!((lbl_803353C0.flags & AI_IN_PLACE) || (((Unit__1 *)UNIT)->FLAGS2 & UNIT_AI_IN_PLACE))) {
      AiFindSafeTile(UNIT, &X, &Y);
    }
    {
      s32 USE_Y = Y;
      s32 USE_X = X;
      use_item(UNIT, (s8)USE_X, (s8)USE_Y, j);
    }
  }
  return BEST != NULL;
}
#pragma pop
