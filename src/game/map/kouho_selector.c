#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/proto/kouho_selector.h"
#include "game/proto/move_limit_view.h"
#include "game/proto/map_cursor.h"
#include "game/proto/sound_manager.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/map/target_list.h"
#include "game/menu/menu_work.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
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
  P[28] = "E_KouhoSelector";
  P[29] = "SFX_SYS_SELECT4";
  P[30] = "SFX_SYS_CANCEL1";
  P[31] = "SFX_SYS_MISS1";
  P[32] = "SFX_SYS_CURSOR_MAP_MOVE1";
}
extern ProcWord lbl_8028EF48[];
static void tu_pool_lbl_80272260(const char **P) {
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
}

/* tu file TargetSelectSlideIn */
/* tu file KouhoSelectorOpen */
/* tu file KouhoSelectorDraw */
/* tu file KouhoSelectorClose */
/* tu file KouhoSelectorUpdate */
/* tu file TargetSelectDrawCursor */
/* tu file TargetSelectMoveCursor */
/* tu file TargetSelectCancel */
/* tu file TargetSelectTake */
/* tu file TargetSelectClose */
#pragma push
#pragma push
PORT_C_BEGIN
f32 Ease(s32, f32, f32, f32, f32);
PORT_C_END

#pragma force_active on
// how the window about a target comes in: from the left and out of nothing within 8 ticks. TICKS counts since the target
// changed
PORT_C_ENTRY void TargetSelectSlideIn(s32 *TICKS, s32 *X, s32 *Y, s32 *ALPHA) {
  s32 TICK;

  *Y = 0;
  TICK = *TICKS;
  TICK++;
  if (TICK > 8) {
    TICK = 8;
  }
  *X = (s32) Ease(6, (-64.0f), (0.0f), (f32) TICK, (8.0f));
  *ALPHA = (s32) Ease(0, (0.0f), (255.0f), (f32) TICK, (8.0f));
}
#pragma pop

#pragma push
#pragma cplusplus on

#include "game/map/kouho_selector_work.h"
#ifdef __MWERKS__
struct Obj8002F0B0 {
  s32 TICKS;
  virtual void v0();
  virtual void v1(void *);
  virtual void v2(void *);
  virtual u8 v3(void *);
  virtual u8 v4(void *);
  virtual void v5(void *);
  virtual void v6();
  virtual void v7(void *);
  virtual void v8(void *);
  virtual void v9(void *);
  virtual char *v10();
};
#else
#include "game/map/kouho_owner.h"
#endif

extern "C" {
#ifdef __MWERKS__
void BMSetCursor(void *arg0, f32 farg0, f32 farg1);
#endif
static inline Pos802F99C0 *first_entry(void) {
  Pos802F99C0 *ENTRY;
  if (lbl_802F99C0.count <= 0) {
    ENTRY = 0;
  } else {
    ENTRY = &lbl_802F99C0.entries[0];
  }
  return ENTRY;
}

static inline Pos802F99C0 *entry_at(s8 X, s8 Y) {
  s32 i;
  for (i = 0; i < lbl_802F99C0.count; i++) {
    if (X == lbl_802F99C0.entries[i].x && Y == lbl_802F99C0.entries[i].y) {
      return &lbl_802F99C0.entries[i];
    }
  }
  return 0;
}

static inline void set_current(KouhoSelectorProc *SELECTOR, Pos802F99C0 *ENTRY) {
  SELECTOR->W.CURRENT = ENTRY;
  if (ENTRY != NULL) {
    SELECTOR->W.PREVIOUS = ENTRY;
  }
}

static inline void move_to(KouhoSelectorProc *SELECTOR, s8 X, s8 Y) {
  SELECTOR->W.OLD_X = SELECTOR->W.CUR_X;
  SELECTOR->W.OLD_Y = SELECTOR->W.CUR_Y;
  SELECTOR->W.X = (0.5f) + X;
  SELECTOR->W.Y = (0.5f) + Y;
  SELECTOR->W.CUR_X = SELECTOR->W.X;
  SELECTOR->W.CUR_Y = SELECTOR->W.Y;
  if (SELECTOR->W.OLD_X != SELECTOR->W.CUR_X || SELECTOR->W.OLD_Y != SELECTOR->W.CUR_Y) {
    set_current(SELECTOR, entry_at(SELECTOR->W.CUR_X, SELECTOR->W.CUR_Y));
  }
}

static inline void show_tile(s8 X, s8 Y) {
  BMSetCursor(&lbl_8033A708, X, Y);
}

static inline void link_entries(void) {
  s32 i;
  for (i = 0; i < lbl_802F99C0.count; i++) {
    s32 COUNT = lbl_802F99C0.count;
    lbl_802F99C0.entries[i].prev = &lbl_802F99C0.entries[(i + COUNT - 1) % COUNT];
    lbl_802F99C0.entries[i].next = &lbl_802F99C0.entries[(i + 1) % COUNT];
  }
}
}

#pragma force_active on
extern "C" {
// lets the player pick one of the places on the list. the owner says what happens at each step (Obj8002F0B0)
KouhoSelectorProc *KouhoSelectorOpen(Obj8002F0B0 *OWNER, uptr PARENT) {
  KouhoSelectorProc *SELECTOR;

  if (PARENT != 0) {
    SELECTOR = (KouhoSelectorProc *)ProcStartBlocking(lbl_8028EF48, (Proc802B0BB8 *)PARENT);
  } else {
    SELECTOR = (KouhoSelectorProc *)ProcStart(lbl_8028EF48, (Proc802B0BB8 *)3U);
  }
  SELECTOR->W.START_X = lbl_8033A708.GRID_X;
  SELECTOR->W.START_Y = lbl_8033A708.GRID_Y;
  link_entries();
  SELECTOR->W.OWNER = OWNER;
  set_current(SELECTOR, first_entry());
  move_to(SELECTOR, first_entry()->x, first_entry()->y);
  {
    s8 X = first_entry()->x;
    BMSetCursor(&lbl_8033A708, X, first_entry()->y);
  }
  OWNER->v1(SELECTOR);
  OWNER->TICKS = 0;
  OWNER->v5(SELECTOR);
  lbl_8033A708.F51D = HINT_PICK_TARGET;
  return SELECTOR;
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// the draw handler in the script of the selector
void KouhoSelectorDraw(KouhoSelectorProc *SELECTOR) {
  SELECTOR->W.OWNER->v9(SELECTOR);
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// the selector closes
void KouhoSelectorClose(KouhoSelectorProc *SELECTOR) {
  SELECTOR->W.OWNER->v2(SELECTOR);
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma cplusplus on

extern "C" {
#include "game/menu/menu_result.h"
extern s32 lbl_803754F8;
}

#pragma force_active on
extern "C" {
// the tick handler: moves the cursor and asks the owner about a and b, who answers like a menu with MENU_CLOSE and the
// others
void KouhoSelectorUpdate(KouhoSelectorProc *SELECTOR) {
  s32 HELD;
  s32 PRESSED;

  if (SELECTOR->W.CURRENT == NULL) {
    SELECTOR->W.OWNER->TICKS = 0;
  } else {
    SELECTOR->W.OWNER->TICKS++;
  }
  if (lbl_803753B0 & 0x80) {
    SELECTOR->W.OWNER->v8(SELECTOR);
  } else {
    SELECTOR->W.OWNER->v7(SELECTOR);
    SELECTOR->W.OWNER->v8(SELECTOR);
    lbl_803754F8 = 0;
    HELD = PLAYER_PAD->held;
    PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
    if (PRESSED & PAD_KEY_A) {
      lbl_803754F8 = SELECTOR->W.OWNER->v3(SELECTOR);
    } else if (PRESSED & PAD_KEY_B) {
      lbl_803754F8 = SELECTOR->W.OWNER->v4(SELECTOR);
    }
  }
  lbl_803754DA = (s8) lbl_803754F8;
  if (lbl_803754F8 & MENU_SOUND_SELECT) {
    SFXPlay((char *)SELECTOR->W.OWNER->v10(), 0x64);
  }
  if (lbl_803754F8 & MENU_SOUND_CANCEL) {
    SFXPlay((char *)( (((u8 *)"SFX_SYS_CANCEL1"))), 0x64);
  }
  if (lbl_803754F8 & MENU_SOUND_MISS) {
    SFXPlay((char *)( (((u8 *)"SFX_SYS_MISS1"))), 0x64);
  }
  if (lbl_803754F8 & MENU_CLOSE) {
    ProcGoto(PROC_OF(SELECTOR), 0x63U);
  }
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma force_active on
// what most owners do: draw the cursor of the map
PORT_C_ENTRY void TargetSelectDrawCursor(void) {
    MapCursorTick();
}
#pragma pop

#pragma push
#pragma cplusplus on

#ifdef __MWERKS__
struct Obj8002F0B0__6 {
  s32 count;
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5(void *);
};
#endif

extern "C" {
static inline void set_position(KouhoSelectorProc *SELECTOR, f32 X, f32 Y) {
  SELECTOR->W.OLD_X = SELECTOR->W.CUR_X;
  SELECTOR->W.OLD_Y = SELECTOR->W.CUR_Y;
  SELECTOR->W.X = X;
  SELECTOR->W.Y = Y;
  SELECTOR->W.CUR_X = SELECTOR->W.X;
  SELECTOR->W.CUR_Y = SELECTOR->W.Y;
  if (SELECTOR->W.OLD_X != SELECTOR->W.CUR_X || SELECTOR->W.OLD_Y != SELECTOR->W.CUR_Y) {
    set_current(SELECTOR, entry_at(SELECTOR->W.CUR_X, SELECTOR->W.CUR_Y));
  }
}

static inline void move_to_tile(KouhoSelectorProc *SELECTOR, s8 X, s8 Y) {
  set_position(SELECTOR, (0.5f) + X, (0.5f) + Y);
}

static inline u8 has_moved(KouhoSelectorProc *SELECTOR) {
  u8 RESULT = 0;
  if (SELECTOR->W.CUR_X != SELECTOR->W.OLD_X || SELECTOR->W.CUR_Y != SELECTOR->W.OLD_Y) {
    RESULT = 1;
  }
  return RESULT;
}

static inline void show_tile__6(s8 X, s8 Y) {
  BMSetCursor(&lbl_8033A708, X, Y);
}
}

#pragma force_active on
extern "C" {
// moves the cursor: freely with the stick, from place to place with the d-pad
void TargetSelectMoveCursor(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR) {
  Pos802F99C0 *NEXT;

  if (!(PLAYER_PAD->held & 0xF)) {
    MapCursorMove();
    {
      f32 Y, X;
      Y = lbl_8033A708.CURSOR_Y;
      X = lbl_8033A708.CURSOR_X;
      set_position(SELECTOR, X, Y);
    }
  } else {
    Pos802F99C0 *PREVIOUS;
    s32 TRIGGERED = PLAYER_PAD->trig;
    NEXT = 0;
    PREVIOUS = SELECTOR->W.PREVIOUS;
    if (TRIGGERED & 9) {
      NEXT = PREVIOUS->prev;
    }
    if (TRIGGERED & 6) {
      NEXT = PREVIOUS->next;
    }
    if (NEXT == 0 || NEXT == PREVIOUS) {
      return;
    }
      move_to_tile(SELECTOR, NEXT->x, NEXT->y);
      show_tile__6(NEXT->x, NEXT->y);
      SFXPlay((char *)((u8 *)"SFX_SYS_CURSOR_MAP_MOVE1"), 0x64);
      set_current(SELECTOR, NEXT);

  }
  if (has_moved(SELECTOR)) {
    OWNER->v5(SELECTOR);
    OWNER->TICKS = 0;
  }
}
#pragma force_active off
}
#pragma pop

#pragma push
#pragma force_active on
// b: closes the selector
PORT_C_ENTRY s32 TargetSelectCancel(void) { lbl_8033A708.F51D = HINT_15; return MENU_CLOSE | MENU_SOUND_CANCEL; }
#pragma pop

#pragma push
#pragma force_active on
// a: takes the place under the cursor and who stands there as the target of the action
s32 TargetSelectTake(void *OWNER, void *PROC) {
  Pos802F99C0 *CURRENT = ((KouhoSelectorProc *)PROC)->W.CURRENT;
  if (CURRENT == NULL) return MENU_SOUND_MISS;
  {
    s8 X = CURRENT->x;
    s8 Y = CURRENT->y;
    lbl_802F99A8.TARGET_X = X;
    lbl_802F99A8.TARGET_Y = Y;
  }
  if (CURRENT->unit != 0) {
    lbl_802F99A8.TARGET = CURRENT->unit != 0 ? &lbl_802BB9C4[CURRENT->unit - 1] : 0;
  }
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

#pragma force_active on
// closes: the marked tiles go and the cursor is back where it was
PORT_C_ENTRY void TargetSelectClose(void *OWNER, KouhoSelectorProc *SELECTOR) {
  MoveLimitViewClose();
  BMSetCursor(&lbl_8033A708, SELECTOR->W.START_X, SELECTOR->W.START_Y);
}
#pragma pop

/* tu file TargetSelectOpen */
#pragma push
#ifdef __MWERKS__
void MapFillGrid(void *, s32, s32);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif

static inline Pos802F99C0 *entry_of(List802F99C0 *LIST, s32 INDEX) {
  if (INDEX >= LIST->count) {
    return NULL;
  }
  return &LIST->entries[INDEX];
}

#pragma force_active on
// opens: marks the places on the map
PORT_C_ENTRY void TargetSelectOpen(void) {
  s32 i;
  MapFillGrid(&lbl_802D49F8, MAP_GRID_MOVE, -1);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
  for (i = 0; i < lbl_802F99C0.count; i++) {
    Pos802F99C0 *PLACE = entry_of(&lbl_802F99C0, i);
    lbl_802D49F8.REACH[PLACE->x + PLACE->y * 64] = 1;
  }
  MoveLimitViewOpen();
}
#pragma pop

/* tu file KouhoListNext */
#pragma push
#pragma force_active on
// moves the read cursor on
void KouhoListNext(List802F99C0 *LIST) {
  LIST->cursor = LIST->cursor + 1;
}
#pragma pop

/* tu file KouhoListGetCurrent */
#pragma push
#pragma force_active on
// the entry at the read cursor, NULL at the end
Pos802F99C0 *KouhoListGetCurrent(List802F99C0 *LIST) {
  s32 INDEX = LIST->cursor;
  if (INDEX >= LIST->count) {
    return NULL;
  }
  return &LIST->entries[INDEX];
}
#pragma pop

/* tu file KouhoListGet */
#pragma push
#pragma force_active on
// the entry with a number, NULL behind the last
Pos802F99C0 *KouhoListGet(List802F99C0 *LIST, s32 INDEX) {
  if (INDEX >= LIST->count) {
    return NULL;
  }
  return &LIST->entries[INDEX];
}
#pragma pop

/* tu file KouhoListFind */
#pragma push
#pragma force_active on
// the entry for a tile, NULL when it is not on the list
Pos802F99C0 *KouhoListFind(List802F99C0 *LIST, s8 X, s8 Y) {
  s32 i;

  for (i = 0; i < LIST->count; i++) {
    if (X == LIST->entries[i].x && Y == LIST->entries[i].y) {
      return &LIST->entries[i];
    }
  }
  return NULL;
}
#pragma pop

/* tu file KouhoListAdd */
#pragma push
#pragma force_active on
// adds a place. what VALUE says is up to the collector
void KouhoListAdd(List802F99C0 *LIST, s32 X, s32 Y, s32 UNIT_ID, s32 VALUE) {
#ifndef __MWERKS__
  const s32 CAPACITY = sizeof(LIST->entries) / sizeof(LIST->entries[0]);
  if (LIST->count >= CAPACITY) {
    return;
  }
#endif
  Pos802F99C0 *ENTRY = &LIST->entries[LIST->count++];
  ENTRY->x = X;
  ENTRY->y = Y;
  ENTRY->unit = UNIT_ID;
  ENTRY->VALUE = VALUE;
#ifdef __MWERKS__
  ENTRY = &LIST->entries[LIST->count];
  ENTRY->x = -1;
#else
  if (LIST->count < CAPACITY) {
    LIST->entries[LIST->count].x = -1;
  }
#endif
}
#pragma pop

/* tu file KouhoListClear */
#pragma push
#pragma force_active on
void KouhoListClear(void *OBJECT) {
    List802F99C0 *LIST = (List802F99C0 *)OBJECT;
    LIST->count = 0;
    LIST->cursor = 0;
    LIST->entries[0].x = -1;
}
#pragma pop

/* tu file KouhoGetUnit */
#pragma push
#pragma force_active on
// the unit of an entry, NULL when nobody stands there
Unit802BB9C4 *KouhoGetUnit(void *ENTRY) {
    u8 ID;

    ID = ((Pos802F99C0 *)ENTRY)->unit;
    if (ID != 0) {
        return &lbl_802BB9C4[ID - 1];
    }
    return NULL;
}
#pragma pop

/* tu file TargetSelectChanged */
#pragma push
#pragma force_active on
// the target changed: nothing to do
PORT_C_ENTRY void TargetSelectChanged(void) {

}
#pragma pop

/* tu file TargetSelectUnusedNop */
#pragma push
#pragma force_active on
// a slot of the owner that does nothing
PORT_C_ENTRY void TargetSelectUnusedNop(void) {

}
#pragma pop

/* tu file TargetSelectDrawNop */
#pragma push
#pragma force_active on
// a selector without a window draws nothing
PORT_C_ENTRY void TargetSelectDrawNop(void) {

}
#pragma pop

/* tu file TargetSelectSound */
#pragma push
#pragma force_active on
// the sound of a
PORT_C_ENTRY char *TargetSelectSound(void) {
  return "SFX_SYS_SELECT4";
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8028EF48[10] = {0x00002003, (ProcWord)"E_KouhoSelector", 0x00002005, (ProcWord)&KouhoSelectorDraw, 0x0000201A, (ProcWord)&KouhoSelectorUpdate, 0x00631001, 0x0000200F, (ProcWord)&KouhoSelectorClose, 0x00000000};
#pragma pop
