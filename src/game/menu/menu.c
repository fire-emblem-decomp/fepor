#include "m2c/m2c_prelude.h"
#include "game/menu/menu_scripts.h"
#include "game/gxcolor.h"
#include "game/system/proc_record.h"
#ifndef __MWERKS__
#include "game/menu/command_menu_objects.h"
#include "game/menu/item_menu_objects.h"
#include "game/menu/map_menu_object.h"
#endif
PORT_C_BEGIN
void MenuCountOpen(Proc802B0BB8 *PROCESS);
PORT_C_END
#include "game/menu/menu_item_work.h"
#include "game/menu/menu_work.h"
#include "game/proto/proc.h"
#include "game/proto/sound_manager.h"
#include "game/item/item_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/menu/help_window_record.h"
#include "game/proto/help_window.h"
#include "game/menu/menu_item_vtbl.h"
#pragma push
#pragma cplusplus on
#include "game/menu/menu_model.h"
#include "game/menu/menu_item_at.h"
#pragma pop
#include "game/proto/menu.h"
#ifndef __MWERKS__
PORT_C_BEGIN
char *DialogOpenSound(void);
char *DialogCloseSound(void);
char *DialogSelectSound(void);
char *MenuCursorSoundDefault(void);
PORT_C_END

// makes a process for every item that shows, one row below the other, and finds the one the cursor starts on
static void build_menu_items(MenuProc *MENU) {
  Proc802B0BB8 *PROCESS = menu_process(MENU);
  MenuWork &WORK = MENU->W;
  Menu8028E500 *MODEL = WORK.MODEL;
  s16 Y = 0;
  WORK.ITEM_COUNT = 0;
  WORK.CURSOR = -1;
  for (s32 i = 0; Item8028E4B4 *ENTRY = MODEL->v15(i); ++i) {
    u8 STATE = ENTRY->v7(ENTRY, i);
    if (STATE == MENU_ITEM_HIDDEN) continue;
    if (STATE == MENU_ITEM_FIRST) {
      if (WORK.CURSOR < 0) WORK.CURSOR = WORK.ITEM_COUNT;
      STATE = MENU_ITEM_NORMAL;
    }
    Proc802B0BB8 *CHILD = ProcStart(lbl_8028E4A0, PROCESS);
    // the creator returns the generic process record, this script starts the menu item process
    MenuItemWork &ITEM = view_of<MenuItemProc>(CHILD)->W;
    ITEM = {};
    ITEM.MODEL = ENTRY;
    ITEM.X = MODEL->v16();
    ITEM.Y = Y + MODEL->v17();
    ITEM.SOURCE_INDEX = i;
    ITEM.MENU_INDEX = WORK.ITEM_COUNT;
    ITEM.STATE = STATE;
    Y += MODEL->v20();
    WORK.ITEM_INDICES[WORK.ITEM_COUNT++] = ProcGetNumber(CHILD);
  }
  if (WORK.CURSOR < 0) WORK.CURSOR = 0;
}

static void select_menu_item(MenuProc *MENU) {
  MenuItemProc *ITEM = menu_item_at(MENU, MENU->W.CURSOR);
  ITEM->W.MODEL->v14(MENU, ITEM);
}

PORT_C_ENTRY MenuProc *port_menu_open(Menu8028E500 *MODEL, Proc802B0BB8 *PARENT, u8 LAYER) {
  // the creator takes the parent pointer, or a layer number below 8 for a root, in one pointer sized word
  Proc802B0BB8 *PROCESS = ProcStartUnder(lbl_8028E460, reinterpret_cast<uptr>(PARENT));
  MenuProc *MENU = view_of<MenuProc>(PROCESS);
  MenuWork &WORK = MENU->W;
  WORK = {};
  WORK.MODEL = MODEL;
  if (LAYER != 0) PROCESS->LAYER = LAYER;
  build_menu_items(MENU);
  WORK.X = MODEL->v21();
  WORK.Y = MODEL->v22();
  WORK.WIDTH = MODEL->v18();
  WORK.HEIGHT = MODEL->v19();
  if (!WORK.HEIGHT) WORK.HEIGHT = WORK.ITEM_COUNT * MODEL->v20() + MODEL->v17();
  WORK.PREVIOUS_CURSOR = WORK.CURSOR;
  WORK.CURSOR_X = WORK.CURSOR_Y = -1;
  MODEL->v3(MENU);
  MODEL->v5(MENU);
  select_menu_item(MENU);
  PROCESS->TIMER = MODEL->v23();
  WORK.STATE = MENU_STATE_OPENING;
  if (char *SOUND = MODEL->v26()) SFXPlay(SOUND, 100);
  if (MODEL->v1()) WORK.CURSOR = -1;
  return MENU;
}

#endif

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "E_Menu";
  P[5] = "E_MenuItem";
  P[6] = "N/A";
  P[7] = "DefaultMenuItem";
  P[8] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[9] = "SFX_SYS_MISS1";
  P[10] = "SFX_SYS_CANCEL1";
  P[11] = "SFX_SYS_SELECT1";
  P[12] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[13] = "DefaultMenu";
}

static void tu_pool_lbl_80271B20(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
}

/* tu file MenuCloseAll */
#pragma push
#pragma force_active on
PORT_C_ENTRY void MenuWake(Proc802B0BB8 *arg0);
// closes every menu
void MenuCloseAll(void) {
  ProcForEachOfScript(lbl_8028E460, MenuWake);
}
#pragma pop

/* tu file MenuWake */
#pragma push
#pragma force_active on
// ends the wait of an open menu, so it closes
PORT_C_ENTRY void MenuWake(Proc802B0BB8 *PROCESS) {
    ProcWake(PROCESS);
}
#pragma pop

/* tu file MenuCascadeY */
#pragma push
PORT_C_BEGIN
// how many menus are open, counted by MenuCountOpen
extern s32 lbl_803754DC;
PORT_C_END

#pragma force_active on
// y of a new menu, 16 lower for each one that is open
PORT_C_ENTRY s16 MenuCascadeY(void) {
  lbl_803754DC = 0;
  ProcForEachOfScript(lbl_8028E460, MenuCountOpen);
  return ((lbl_803754DC - 1) << 4) + 0x20;
}
#pragma pop

/* tu file MenuCascadeX */
#pragma push
#pragma force_active on
// x of a new menu, 8 further right for each one that is open
PORT_C_ENTRY s16 MenuCascadeX(void) {
  lbl_803754DC = 0;
  ProcForEachOfScript(lbl_8028E460, MenuCountOpen);
  return ((lbl_803754DC - 1) << 3) + 0x80;
}
#pragma pop

/* tu file MenuCountOpen */
#pragma push
#pragma force_active on
PORT_C_ENTRY void MenuCountOpen(Proc802B0BB8 *PROCESS) {
    lbl_803754DC += 1;
}
#pragma pop

/* tu file MenuGetOpenShare */
/* tu file MenuRefresh */
/* tu file MenuGetFirst */
/* tu file MenuItemDrawDefault */
/* tu file MenuItemStateAt */
/* tu file MenuItemStateDefault */
/* tu file MenuOpen */
/* tu file MenuStartClosing */
/* tu file MenuSetOpen */
/* tu file MenuClosed */
/* tu file MenuUpdate */
/* tu file MenuHandleButtons */
/* tu file MenuShowCursorOnInput */
/* tu file MenuPassLeftRight */
/* tu file MenuMoveCursor */
/* tu file MenuDrawCursorDefault */
/* tu file MenuDrawDefault */
#pragma push
PORT_SECTION(".sdata2") const GXColor lbl_803770A0__raw = {0x00, 0x00, 0x00, 0xFF};
#define lbl_803770A0 lbl_803770A0__raw
PORT_SECTION(".sdata2") const GXColor lbl_803770A4__raw = {0x00, 0x00, 0x00, 0x40};
#define lbl_803770A4 lbl_803770A4__raw
PORT_SECTION(".sdata2") const GXColor lbl_803770A8__raw = {0x00, 0x00, 0x00, 0xFF};
#define lbl_803770A8 lbl_803770A8__raw
PORT_SECTION(".sdata2") const GXColor lbl_803770AC__raw = {0x00, 0x00, 0x00, 0x40};
#define lbl_803770AC lbl_803770AC__raw
PORT_SECTION(".sdata2") const u32 lbl_803770B0__raw = 0xC80000FF;
#define lbl_803770B0 (*(const Color8037A910 (*))&lbl_803770B0__raw)
PORT_SECTION(".sdata2") const u32 lbl_803770B4__raw = 0xC80000FF;
#define lbl_803770B4 (*(const Color8037A910 (*))&lbl_803770B4__raw)

/* tu file MenuGetOpenShare */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// how far a menu is open, 0 to 1, from the ticks its process still waits
f32 MenuGetOpenShare(MenuProc *MENU) {
    s32 TICKS;
    s32 LEFT;
    f32 STEP;

    LEFT = (PROC_OF(MENU))->TIMER + 1;
    switch (MENU->W.STATE) {
    case MENU_STATE_OPEN:
        return (1.0f);
    case MENU_STATE_OPENING:
        TICKS = MENU->W.MODEL->v23() + 1;
        return ((1.0f) / (f32)TICKS) * (f32)(TICKS - LEFT);
    case MENU_STATE_CLOSING:
        TICKS = MENU->W.MODEL->v24() + 1;
        STEP = (1.0f) / (f32)TICKS;
        return STEP * LEFT;
    default:
        return (0.0f);
    }
}
#pragma force_active off
}
#pragma pop

/* tu file MenuRefresh */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#ifdef __MWERKS__
struct Ctl;
struct Item {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual u8 v7(Item *, u8);
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14(Ctl *, struct Ent *);
};
struct Ent {
  u8 pad[0x30];
  s16 X;
  s16 Y;
  Item *MODEL;
  u8 pad38;
  u8 STATE;
  u8 SOURCE_INDEX;
  u8 MENU_INDEX;
  s32 F3C;
};
struct Menu {
  s32 f0;
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5(Ctl *);
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual Item *v15(s32);
  virtual s16 v16();
  virtual s16 v17();
  virtual void v18();
  virtual void v19();
  virtual s16 v20();
};
struct Ctl {
  u8 pad[0x3C];
  Menu *MODEL;
  u8 ITEM_INDICES[0x20];
  s8 ITEM_COUNT;
  u8 pad61;
  s8 CURSOR;
};

extern "C" {
static inline void remove_items(Ctl *MENU) {
  s32 j;
  for (j = 0; j < ((MenuProc *)MENU)->W.ITEM_COUNT; j++) {
    ProcEnd(ProcByNumber(((MenuProc *)MENU)->W.ITEM_INDICES[j]));
  }
}

// makes a process for every item that shows, one row below the other, and finds the one the cursor starts on
static inline void build_items(Ctl *MENU, Menu *MODEL) {
  s16 Y;
  s32 i;
  Item *ENTRY;
  u8 STATE;
  Ent *ITEM;

  Y = 0;
  MENU->ITEM_COUNT = 0;
  MENU->CURSOR = -1;
  for (i = 0;; i++) {
    ENTRY = MODEL->v15(i);
    if (ENTRY == NULL) {
      break;
    }
    STATE = ENTRY->v7(ENTRY, i);
    if (STATE == MENU_ITEM_HIDDEN) {
      continue;
    }
    if (STATE == MENU_ITEM_FIRST) {
      if (MENU->CURSOR < 0) {
        MENU->CURSOR = MENU->ITEM_COUNT;
      }
      STATE = MENU_ITEM_NORMAL;
    }
    ITEM = (Ent *)ProcStart(lbl_8028E4A0, (Proc802B0BB8 *)MENU);
    ITEM->MODEL = ENTRY;
    ITEM->SOURCE_INDEX = i;
    ITEM->MENU_INDEX = MENU->ITEM_COUNT;
    ITEM->STATE = STATE;
    ITEM->X = MODEL->v16();
    ITEM->Y = Y + MODEL->v17();
    ITEM->F3C = 0;
    Y += MODEL->v20();
    MENU->ITEM_INDICES[MENU->ITEM_COUNT++] = ProcGetNumber((Proc802B0BB8 *)ITEM);
  }
  if (MENU->CURSOR < 0) {
    MENU->CURSOR = 0;
  }
}

}
#endif

#pragma force_active on
extern "C" {
// makes the items of an open menu again, after something changed what they show
#ifdef __MWERKS__
void MenuRefresh(Ctl *MENU) {
  Ent *ITEM;

  {
    s32 j;
    for (j = 0; j < MENU->ITEM_COUNT; j++) {
      ProcEnd(ProcByNumber(MENU->ITEM_INDICES[j]));
    }
  }
  build_items(MENU, MENU->MODEL);
  ITEM = (Ent *)ProcByNumber(MENU->ITEM_INDICES[MENU->CURSOR]);
  ITEM->MODEL->v14(MENU, ITEM);
  MENU->MODEL->v5(MENU);
}
#else
void MenuRefresh(MenuProc *MENU) {
  Menu8028E500 *MODEL = MENU->W.MODEL;
  for (s32 j = 0; j < MENU->W.ITEM_COUNT; j++) {
    ProcEnd(ProcByNumber(MENU->W.ITEM_INDICES[j]));
  }
  build_menu_items(MENU);
  select_menu_item(MENU);
  MODEL->v5(MENU);
}
#endif
#pragma force_active off
}
#pragma pop

/* tu file MenuGetFirst */
#pragma push
#pragma force_active on
// the first menu of a chain, the one that something else opened
PORT_C_ENTRY Proc802B0BB8 *MenuGetFirst(Proc802B0BB8 *MENU) {
  Proc802B0BB8 *FIRST = MENU;
  Proc802B0BB8 *PARENT = MENU->PARENT;
  while (PARENT != NULL) {
    if (PARENT->START != MENU->START) {
      return FIRST;
    }
    if (PARENT == NULL) {
      return FIRST;
    }
    FIRST = PARENT;
    PARENT = PARENT->PARENT;
  }
  return NULL;
}
#pragma pop

/* tu file MenuItemDrawDefault */
#pragma push
#pragma cplusplus on

extern "C" {
void Gfx2DStateBegin(void);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 S);
void Gfx2DStateTexture(void *arg0, u16 arg1);
void Gfx2DStateEnd(void);
void Gfx2DSetTextPosition(f32 x, f32 y);
void Gfx2DSetText(const char *s);
void Gfx2DSetScale(f32 farg0);
void Gfx2DSetTopColor(u8 r, u8 g, u8 b, u8 a);
void Gfx2DEndDraw(void);
void Gfx2DBeginDraw(u8 type);
}

#include "game/menu/item_menu_functions.h"

#pragma force_active on
// an item's text, yellow under the cursor and black when it can't be picked
extern "C" void MenuItemDrawDefault(void *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, MENU->W.MODEL->v25() - 2.0f, 1.0f);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(5);
  Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
  Gfx2DSetText(ITEM->W.MODEL->v4(ITEM));
  Gfx2DSetScale(0.75f);
  if (ITEM->W.SELECTED) {
    Gfx2DSetTopColor(0xFF, 0xFF, 0, 0xFF);
  }
  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    Gfx2DSetTopColor(0, 0, 0, 0xFF);
  }
  Gfx2DEndDraw();
}
#pragma pop

/* tu file MenuItemStateAt */
#pragma push
#pragma cplusplus on

#include "game/menu/vslots7.h"

#pragma force_active on
extern "C" {
// v7 of the base item: state for its place in the list
s32 MenuItemStateAt(Item8028E4B4 *THIS) {
  return THIS->v6();
}
#pragma force_active off
}
#pragma pop

/* tu file MenuItemStateDefault */
#pragma push
#pragma force_active on
// v6 of the base item: state, a MENU_ITEM value
PORT_C_ENTRY s32 MenuItemStateDefault(void) {
    return 0;
}
#pragma pop

/* tu file MenuOpen */
#pragma push
// the (s16) cast fixes the operand order of the multiply
#pragma cplusplus on
#pragma use_lmw_stmw on

#ifdef __MWERKS__
struct Ctl__6;
struct Item__6 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual u8 v7(Item__6 *, u8);
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14(Ctl__6 *, struct Ent__6 *);
};
struct Ent__6 {
  u8 pad[0x30];
  s16 X;
  s16 Y;
  Item__6 *MODEL;
  u8 pad38;
  u8 STATE;
  u8 SOURCE_INDEX;
  u8 MENU_INDEX;
  s32 F3C;
};
struct Menu__6 {
  s32 f0;
  virtual void v0();
  virtual u8 v1();
  virtual void v2();
  virtual void v3(Ctl__6 *);
  virtual void v4();
  virtual void v5(Ctl__6 *);
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual Item__6 *v15(s32);
  virtual s16 v16();
  virtual s16 v17();
  virtual s16 v18();
  virtual s16 v19();
  virtual s16 v20();
  virtual s16 v21();
  virtual s16 v22();
  virtual s16 v23();
  virtual void v24();
  virtual void v25();
  virtual void *v26();
};
struct Ctl__6 {
  u8 pad[0x28];
  s16 TIMER;
  u8 pad2A;
  u8 LAYER;
  u8 pad2C[4];
  s16 X, Y, WIDTH, HEIGHT, CURSOR_X, CURSOR_Y;
  Menu__6 *MODEL;
  u8 ITEM_INDICES[0x20];
  s8 ITEM_COUNT;
  u8 STATE;
  s8 CURSOR;
  s8 PREVIOUS_CURSOR;
};

extern "C" {
static inline void remove_items__6(Ctl__6 *MENU) {
  s32 j;
  for (j = 0; j < ((MenuProc *)MENU)->W.ITEM_COUNT; j++) {
    ProcEnd(ProcByNumber(((MenuProc *)MENU)->W.ITEM_INDICES[j]));
  }
}

// makes a process for every item that shows, one row below the other, and finds the one the cursor starts on
static inline void build_items__6(Ctl__6 *MENU, Menu__6 *MODEL) {
  s16 Y;
  s32 i;
  Item__6 *ENTRY;
  u8 STATE;
  Ent__6 *ITEM;

  Y = 0;
  MENU->ITEM_COUNT = 0;
  MENU->CURSOR = -1;
  for (i = 0;; i++) {
    ENTRY = MODEL->v15(i);
    if (ENTRY == NULL) {
      break;
    }
    STATE = ENTRY->v7(ENTRY, i);
    if (STATE == MENU_ITEM_HIDDEN) {
      continue;
    }
    if (STATE == MENU_ITEM_FIRST) {
      if (MENU->CURSOR < 0) {
        MENU->CURSOR = MENU->ITEM_COUNT;
      }
      STATE = MENU_ITEM_NORMAL;
    }
    ITEM = (Ent__6 *)ProcStart(lbl_8028E4A0, (Proc802B0BB8 *)MENU);
    ITEM->MODEL = ENTRY;
    ITEM->SOURCE_INDEX = i;
    ITEM->MENU_INDEX = MENU->ITEM_COUNT;
    ITEM->STATE = STATE;
    ITEM->X = MODEL->v16();
    ITEM->Y = Y + MODEL->v17();
    ITEM->F3C = 0;
    Y += MODEL->v20();
    MENU->ITEM_INDICES[MENU->ITEM_COUNT++] = ProcGetNumber((Proc802B0BB8 *)ITEM);
  }
  if (MENU->CURSOR < 0) {
    MENU->CURSOR = 0;
  }
}

}
#endif

#pragma force_active on
extern "C" {
// opens a menu as a child of PARENT, or as a root when that is a layer number below 8. the model says where it stands and how
// big it is, then come its opening slots, the first item under the cursor and the sound
#ifdef __MWERKS__
void *MenuOpen(void *MODEL, Proc802B0BB8 *PARENT, u8 LAYER) {
  Ctl__6 *MENU;

  MENU = (Ctl__6 *)ProcStartUnder(lbl_8028E460, (uptr)PARENT);
  if (LAYER) {
    MENU->LAYER = LAYER;
  }
  build_items__6(MENU, (Menu__6 *)MODEL);
  MENU->MODEL = (Menu__6 *)MODEL;
  MENU->X = ((Menu__6 *)MODEL)->v21();
  MENU->Y = ((Menu__6 *)MODEL)->v22();
  MENU->WIDTH = ((Menu__6 *)MODEL)->v18();
  if (((Menu__6 *)MODEL)->v19()) {
    MENU->HEIGHT = ((Menu__6 *)MODEL)->v19();
  } else {
    MENU->HEIGHT = (s16)MENU->ITEM_COUNT * ((Menu__6 *)MODEL)->v20() + ((Menu__6 *)MODEL)->v17();
  }
  MENU->PREVIOUS_CURSOR = MENU->CURSOR;
  MENU->CURSOR_X = -1;
  MENU->CURSOR_Y = -1;
  ((Menu__6 *)MODEL)->v3(MENU);
  ((Menu__6 *)MODEL)->v5(MENU);
  {
  Ent__6 *ITEM = (Ent__6 *)ProcByNumber(MENU->ITEM_INDICES[MENU->CURSOR]);
  ((Ent__6 *)ProcByNumber(MENU->ITEM_INDICES[MENU->CURSOR]))->MODEL->v14(MENU, ITEM);
  }
  MENU->TIMER = ((Menu__6 *)MODEL)->v23();
  MENU->STATE = MENU_STATE_OPENING;
  if (((Menu__6 *)MODEL)->v26() != NULL) {
    SFXPlay((char *)(((Menu__6 *)MODEL)->v26()), 100);
  }
  if (((Menu__6 *)MODEL)->v1()) {
    MENU->CURSOR = -1;
  }
  return MENU;
}
#else
void *MenuOpen(void *MODEL, Proc802B0BB8 *PARENT, u8 LAYER) {
  return port_menu_open(port_menu_model(MODEL), PARENT, LAYER);
}
#endif
#pragma force_active off
}
#pragma pop

/* tu file MenuStartClosing */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// the menu begins to close
void MenuStartClosing(MenuProc *MENU) {
  ((MenuProc *)MENU)->W.STATE = MENU_STATE_CLOSING;
  menu_process(MENU)->TIMER = MENU->W.MODEL->v24();
}
#pragma force_active off
}
#pragma pop

/* tu file MenuSetOpen */
#pragma push
#pragma force_active on
// the menu is open now
PORT_C_ENTRY void MenuSetOpen(Proc802B0BB8 *PROCESS) {
    PROC_VIEW_OF(MenuProc, PROCESS)->W.STATE = MENU_STATE_OPEN;
}
#pragma pop

/* tu file MenuClosed */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// the end of the process
void MenuClosed(Proc802B0BB8 *PROCESS) {
  MenuProc *MENU = PROC_VIEW_OF(MenuProc, PROCESS);
  MENU->W.MODEL->v4(MENU);
}
#pragma force_active off
}
#pragma pop

/* tu file MenuUpdate */
#pragma push
#pragma cplusplus on

extern "C" {
// the last item under a cursor, its place in the model's list and in the menu, and what the menu answered
extern u8 lbl_803754D8;
extern u8 lbl_803754D9;
#include "game/menu/menu_result.h"
}

#pragma force_active on
extern "C" {
// one tick of an open menu: cursor, buttons, then what the answer asks for. the menus on layer 0x7B leave no trace of the choice
void MenuUpdate(MenuProc *MENU) {
  Menu8028E500 *MODEL;
  u8 ANSWER;
  u8 BITS;
  f32 X;
  f32 Y;
  char *HELP;

  MODEL = MENU->W.MODEL;
  ANSWER = 0;
  if (!(lbl_803753B0 & 0x80)) {
    if (MENU->W.CURSOR < 0) {
      MODEL->v13(MENU);
      return;
    }
    MODEL->v11(MENU);
    MENU->W.MODEL->v12(MENU);
    if (PROC_OF(MENU)->LAYER != 0x7B) {
      lbl_803754D8 = menu_cursor_item(MENU)->W.SOURCE_INDEX;
      lbl_803754D9 = menu_cursor_item(MENU)->W.MENU_INDEX;
    }
    ANSWER = MENU->W.MODEL->v14(MENU);
    if (PROC_OF(MENU)->LAYER != 0x7B) {
      lbl_803754DA = ANSWER;
    }
  }

  BITS = ANSWER;
  if (BITS & MENU_SOUND_SELECT) {
    if (MODEL->v30() != NULL) {
      SFXPlay(MODEL->v30(), 100);
    }
  }
  if (BITS & MENU_SOUND_CANCEL) {
    if (MODEL->v28() != NULL) {
      SFXPlay(MODEL->v28(), 100);
    }
  }
  if (BITS & MENU_SOUND_MISS) {
    if (MODEL->v29() != NULL) {
      SFXPlay(MODEL->v29(), 100);
    }
  }
  if (BITS & MENU_CLOSE) {
    ProcWake(PROC_OF(MENU));
    {
      MenuItemProc *ITEM = menu_cursor_item(MENU);
      ITEM->W.MODEL->v15(MENU, ITEM);
    }
    if (MODEL->v27() != NULL) {
      SFXPlay(MODEL->v27(), 100);
    }
  } else if (BITS & MENU_CLOSE_ALL) {
    // this menu and the ones it was opened from
    MenuProc *OPEN = MENU;
    if (MODEL->v27() != NULL) {
      SFXPlay(MODEL->v27(), 100);
    }
    while (OPEN != NULL && PROC_OF(OPEN)->START == lbl_8028E460) {
      ProcWake(PROC_OF(OPEN));
      if (PROC_OF(OPEN)->FLAGS & 2) {
        PROC_OF(OPEN)->FLAGS &= ~2;
        PROC_OF(OPEN)->PARENT->HOLD--;
      }
      OPEN = PROC_VIEW_OF(MenuProc, PROC_OF(OPEN)->PARENT);
    }
  } else if (BITS & MENU_HELP_OPEN) {
    X = MENU->W.X + menu_cursor_item(MENU)->W.X;
    Y = MENU->W.Y + menu_cursor_item(MENU)->W.Y;
    HELP = menu_cursor_item(MENU)->W.MODEL->v2();
    if (HELP != NULL) {
      HelpOpenText(&lbl_8033AD68, PROC_OF(MENU), (u8 *)HELP, X, Y);
    } else {
      MenuItemProc *ITEM = menu_cursor_item(MENU);
      HelpOpenItem(&lbl_8033AD68, PROC_OF(MENU), ITEM->W.MODEL->v16(ITEM), X, Y);
    }
    lbl_8033AD68.FLAGS |= lbl_803770D4;
  } else if (BITS & MENU_HELP_CLOSE) {
    HelpClose(&lbl_8033AD68);
  }
}
#pragma force_active off
}
#pragma pop

/* tu file MenuHandleButtons */
#pragma push
#pragma cplusplus on

#ifdef __MWERKS__

struct Handler {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual u8 v9(MenuProc *MENU, MenuItemProc *ITEM);
  virtual u8 v10(MenuProc *MENU, MenuItemProc *ITEM);
  virtual u8 v11(MenuProc *MENU, MenuItemProc *ITEM);
  virtual void v12();
  virtual u8 v13(MenuProc *MENU, MenuItemProc *ITEM);
};

struct Model {
  u32 f0;
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual u8 v6(MenuProc *MENU, MenuItemProc *ITEM);
  virtual u8 v7(MenuProc *MENU, MenuItemProc *ITEM);
  virtual u8 v8(MenuProc *MENU, MenuItemProc *ITEM);
  virtual u8 v9(MenuProc *MENU, MenuItemProc *ITEM);
};
#endif

#pragma force_active on
extern "C" {
// asks the slot of the button that was pressed. a does nothing while the help window is open
#ifdef __MWERKS__
u8 MenuHandleButtons(void *MODEL, MenuProc *MENU) {
  u32 PRESSED;
  MenuItemProc *ITEM;

  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  ITEM = (MenuItemProc *)ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]);
  if ((PRESSED & 0x100) && !(u8)HelpIsOpen(&lbl_8033AD68)) {
    return static_cast<Handler *>(ITEM->W.HANDLER)->v9(MENU, ITEM);
  }
  if (PRESSED & 0x200) {
    return static_cast<Model *>(MENU->W.MENU)->v6(MENU, ITEM);
  }
  if (PRESSED & 0x400) {
    return static_cast<Handler *>(ITEM->W.HANDLER)->v10(MENU, ITEM);
  }
  if (PRESSED & 0x800) {
    return static_cast<Model *>(MENU->W.MENU)->v7(MENU, ITEM);
  }
  if (PRESSED & 0x10) {
    return static_cast<Model *>(MENU->W.MENU)->v8(MENU, ITEM) | static_cast<Handler *>(ITEM->W.HANDLER)->v11(MENU, ITEM);
  }
  if (PRESSED & 0x1000) {
    return static_cast<Model *>(MENU->W.MENU)->v9(MENU, ITEM);
  }
  return static_cast<Handler *>(ITEM->W.HANDLER)->v13(MENU, ITEM);
}
#else
u8 MenuHandleButtons(void *OBJECT, MenuProc *MENU) {
  const u32 PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  MenuItemProc *ITEM = menu_item_at(MENU, MENU->W.CURSOR);
  Menu8028E500 *MODEL = MENU->W.MODEL;
  Item8028E4B4 *HANDLER = ITEM->W.MODEL;
  if ((PRESSED & 0x100) && !(u8)HelpIsOpen(&lbl_8033AD68)) return HANDLER->v9(MENU, ITEM);
  if (PRESSED & 0x200) return MODEL->v6(MENU, ITEM);
  if (PRESSED & 0x400) return HANDLER->v10(MENU, ITEM);
  if (PRESSED & 0x800) return MODEL->v7(MENU, ITEM);
  if (PRESSED & 0x10) return MODEL->v8(MENU, ITEM) | HANDLER->v11(MENU, ITEM);
  if (PRESSED & 0x1000) return MODEL->v9(MENU, ITEM);
  return HANDLER->v13(MENU, ITEM);
}
#endif
#pragma force_active off
}
#pragma pop

/* tu file MenuShowCursorOnInput */
#pragma push
#pragma cplusplus on

#pragma force_active on
// up or down brings the cursor to a menu that has opened without one
extern "C" void MenuShowCursorOnInput(Menu8028E500 *MODEL, MenuProc *MENU) {
  const u32 HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & 0x0C00000C) {
    MENU->W.CURSOR = 0;
    if (MODEL->v31() != NULL) {
      SFXPlay(MODEL->v31(), 100);
    }
  }
}
#pragma pop

/* tu file MenuPassLeftRight */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
// hands left and right on to the item
void MenuPassLeftRight(struct Menu8028E500 *MODEL, MenuProc *MENU) {
  if (PLAYER_PAD->held & 0x03000003) {
    MenuItemProc *ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
    ITEM->W.MODEL->v12(MENU, ITEM);
  }
}
#pragma force_active off
}
#pragma pop

/* tu file MenuMoveCursor */
#pragma push
#pragma cplusplus on

static inline u32 pressed__14(const Pad802F9918 *PAD) { return PAD->held & (PAD->prev ^ PAD->held); }
static inline u32 repeat__14(const Pad802F9918 *PAD) { return PAD->trig; }

#pragma force_active on
extern "C" {
// moves the cursor up and down. a held button stops at the ends, a new press goes on at the other one. an open help window follows
void MenuMoveCursor(Menu8028E500 *MODEL, MenuProc *MENU) {
  u32 REPEAT = repeat__14(PLAYER_PAD);
  u32 PRESSED = pressed__14(PLAYER_PAD);
  f32 X;
  f32 Y;
  char *HELP;

  MENU->W.PREVIOUS_CURSOR = MENU->W.CURSOR;
  if (REPEAT & 0x08000008) {
    if (MENU->W.CURSOR == 0) {
      if (PRESSED != REPEAT) {
        return;
      }
      MENU->W.CURSOR = MENU->W.ITEM_COUNT;
    }
    MENU->W.CURSOR--;
  }
  if (REPEAT & 0x04000004) {
    if (MENU->W.CURSOR == MENU->W.ITEM_COUNT - 1) {
      if (PRESSED != REPEAT) {
        return;
      }
      MENU->W.CURSOR = -1;
    }
    MENU->W.CURSOR++;
  }
  if (MENU->W.CURSOR != MENU->W.PREVIOUS_CURSOR) {
    MenuItemProc *ITEM = MENU_ITEM_AT(MENU, MENU->W.PREVIOUS_CURSOR);
    ITEM->W.MODEL->v15(MENU, ITEM);
    ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
    ITEM->W.MODEL->v14(MENU, ITEM);
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      X = MENU->W.X + menu_cursor_item(MENU)->W.X;
      Y = MENU->W.Y + menu_cursor_item(MENU)->W.Y;
      HELP = MENU_ITEM_AT(MENU, MENU->W.CURSOR)->W.MODEL->v2();
      if (HELP != NULL) {
        HelpGoToText(&lbl_8033AD68, (u8 *)HELP, X, Y);
      } else {
        ITEM = MENU_ITEM_AT(MENU, MENU->W.CURSOR);
        HelpGoToItem(&lbl_8033AD68, ITEM->W.MODEL->v16(ITEM), X, Y);
      }
    }
    if (MODEL->v31() != NULL) {
      SFXPlay(MODEL->v31(), 100);
    }
  }
}
#pragma force_active off
}
#pragma pop

/* tu file MenuDrawCursorDefault */
#pragma push
#pragma cplusplus on

#ifdef __MWERKS__
struct Model__15 {
  u32 f0;
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual s16 v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual f32 v25();
};
#endif

#include "game/menu/menu_colors.h"
#include "game/gxcolor.h"

extern "C" {
void Gfx2DSetRect(f32 x, f32 y, f32 w, f32 h);
void Gfx2DSetOtherCorners(void);
#ifdef __MWERKS__
void Gfx2DSetCornerColors(Color8037A910 *arg0, Color8037A910 *arg1, Color8037A910 *arg2, Color8037A910 *arg3);
#else
void Gfx2DSetCornerColors(GXColor A, GXColor B, GXColor C, GXColor D);
#endif
}

#pragma force_active on
extern "C" {
// draws the cursor, a red bar that covers half the way to the item each tick
#ifdef __MWERKS__
void MenuDrawCursorDefault(struct Menu8028E500 *OBJECT, MenuProc *MENU) {
  Color8037A910 COLOR0;
  Color8037A910 COLOR1;
  Color8037A910 COLOR2;
  Color8037A910 COLOR3;
  s16 Y;

  Y = PROC_VIEW_OF(MenuItemProc, ProcByNumber(MENU->W.ITEM_INDICES[MENU->W.CURSOR]))->W.Y;
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, static_cast<Model__15 *>(MENU->W.MENU)->v25() - (1.0f), (1.0f));
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(0.0f, MENU->W.CURSOR_Y, MENU->W.WIDTH, static_cast<Model__15 *>(MENU->W.MENU)->v20());
  Gfx2DSetOtherCorners();
  COLOR3 = lbl_803770B4;
  COLOR2 = lbl_803770B0;
  COLOR1 = lbl_8037A914;
  COLOR0 = lbl_8037A910;
  Gfx2DSetCornerColors(&COLOR0, &COLOR1, &COLOR2, &COLOR3);
  Gfx2DEndDraw();
}
#else
void MenuDrawCursorDefault(struct Menu8028E500 *OBJECT, MenuProc *MENU) {
  const s16 Y = menu_item_at(MENU, MENU->W.CURSOR)->W.Y;
  if (MENU->W.CURSOR_Y < 0) {
    MENU->W.CURSOR_Y = Y;
  } else {
    MENU->W.CURSOR_Y = (MENU->W.CURSOR_Y + Y) / 2;
  }
  Menu8028E500 *MODEL = MENU->W.MODEL;
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, MODEL->v25() - (1.0f), (1.0f));
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(0.0f, MENU->W.CURSOR_Y, MENU->W.WIDTH, MODEL->v20());
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(port_gxcolor_from_word(lbl_8037A910.rgba), port_gxcolor_from_word(lbl_8037A914.rgba),
              port_gxcolor_from_word(lbl_803770B0__raw), port_gxcolor_from_word(lbl_803770B4__raw));
  Gfx2DEndDraw();
}
#endif
#pragma force_active off
}
#pragma pop

/* tu file MenuDrawDefault */
#pragma push
#pragma cplusplus on

extern "C" {
void Gfx2DStateAlpha(u8 arg0);
}

static inline bool menu_idle(MenuProc *MENU) { return !(PROC_OF(MENU))->HOLD && !(PROC_OF(MENU))->FREEZE; }

#ifdef __MWERKS__
static inline void setColors(GXColor c0, GXColor c1, GXColor c2, GXColor c3) {
  Gfx2DSetCornerColors((Color8037A910 *)&c0, (Color8037A910 *)&c1, (Color8037A910 *)&c2, (Color8037A910 *)&c3);
}
#endif

#pragma force_active on
// draws the plain dark window. behind another menu it is nearly transparent
#ifdef __MWERKS__
extern "C" void MenuDrawDefault(struct Menu8028E500 *OBJECT, MenuProc *MENU) {
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, MENU->W.MODEL->v25(), 1.0f);
  Gfx2DStateTexture(NULL, 0x12);
  if (!menu_idle(MENU)) {
    Gfx2DStateAlpha(0x50);
  }
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(0.0f, 0.0f, MENU->W.WIDTH, MENU->W.HEIGHT);
  Gfx2DSetOtherCorners();
  setColors(lbl_803770A0, lbl_803770A4, lbl_803770A8, lbl_803770AC);
  Gfx2DEndDraw();
}
#else
extern "C" void MenuDrawDefault(struct Menu8028E500 *OBJECT, MenuProc *MENU) {
  Proc802B0BB8 *PROCESS = menu_process(MENU);
  Gfx2DStateBegin();
  Gfx2DStateTransform(MENU->W.X, MENU->W.Y, MENU->W.MODEL->v25(), 1.0f);
  Gfx2DStateTexture(NULL, 0x12);
  if (PROCESS->HOLD || PROCESS->FREEZE) Gfx2DStateAlpha(0x50);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetRect(0.0f, 0.0f, MENU->W.WIDTH, MENU->W.HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(lbl_803770A0, lbl_803770A4,
              lbl_803770A8, lbl_803770AC);
  Gfx2DEndDraw();
}
#endif
#pragma pop
#pragma pop

/* tu file MenuDraw */
#pragma push
#pragma cplusplus on

#ifdef __MWERKS__
struct Obj__6;
struct Unit;

struct Ctl__1006 {
  u8 pad[4];
  virtual void v0();
  virtual void v1();
  virtual void v2(Obj__6 *);
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10(Obj__6 *);
};

struct Hnd {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8(Obj__6 *, Unit *);
};

struct Unit {
  u8 pad[0x34];
  Hnd *MODEL;
  bool SELECTED;
};

struct Obj__6 {
  u8 pad[0x3C];
  Ctl__1006 *MODEL;
  u8 ITEM_INDICES[0x20];
  s8 ITEM_COUNT;
  u8 STATE;
  s8 CURSOR;
};
#endif

extern "C" {
f32 Gfx2DGetDepth(void);
void Gfx2DStateDepth(f32 farg0);
void Gfx2DStateReset(void);

#pragma push
#pragma force_active on

// draws a menu: window, items, and the cursor once it is open
#ifdef __MWERKS__
void MenuDraw(Obj__6 *MENU) {
  f32 Z;
  Unit *ITEM;
  s32 i;

  MENU->MODEL->v2(MENU);
  Z = Gfx2DGetDepth();
  for (i = 0; i < MENU->ITEM_COUNT; i++) {
    ITEM = (Unit *)ProcByNumber(MENU->ITEM_INDICES[i]);
    ITEM->SELECTED = ITEM == (Unit *)ProcByNumber(MENU->ITEM_INDICES[MENU->CURSOR]);
    ITEM->MODEL->v8(MENU, ITEM);
    Gfx2DStateDepth(Z);
  }
  if (MENU->STATE == MENU_STATE_OPEN && MENU->CURSOR >= 0) {
    MENU->MODEL->v10(MENU);
  }
  Gfx2DStateReset();
}
#else
void MenuDraw(MenuProc *MENU) {
  Menu8028E500 *MODEL = MENU->W.MODEL;
  MODEL->v2(MENU);
  const f32 Z = Gfx2DGetDepth();
  for (s32 i = 0; i < MENU->W.ITEM_COUNT; ++i) {
    MenuItemProc *ITEM = menu_item_at(MENU, i);
    ITEM->W.SELECTED = i == MENU->W.CURSOR;
    ITEM->W.MODEL->v8(MENU, ITEM);
    Gfx2DStateDepth(Z);
  }
  if (MENU->W.STATE == MENU_STATE_OPEN && MENU->W.CURSOR >= 0) MODEL->v10(MENU);
  Gfx2DStateReset();
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file MenuToggleHelp */
#pragma push
#pragma force_active on
// v7 of the base menu: y pressed
PORT_C_ENTRY s32 MenuToggleHelp(void) {
  return (u8)HelpIsOpen(&lbl_8033AD68) ? MENU_HELP_CLOSE : MENU_HELP_OPEN;
}
#pragma pop

/* tu file MenuCancel */
#pragma push
#pragma force_active on
// v6 of the base menu: b pressed
PORT_C_ENTRY s32 MenuCancel(void) {
  return (u8)HelpIsOpen(&lbl_8033AD68) ? MENU_HELP_CLOSE : MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file MenuItemHelpMessage */
#pragma push
#pragma cplusplus on

struct Obj_fn_80025620 {
  virtual void v0();
};

extern "C" {
#pragma push
#pragma force_active on
// v3 of the base item: message id as v0 gives it
char *MenuItemHelpMessage(Item8028E4B4 *THIS) {
  return THIS->v0();
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file MenuItemMessageDefault */
#pragma push
#pragma force_active on
// v0 of the base item: message id
PORT_C_ENTRY char *MenuItemMessageDefault(void) {
  return "N/A";
}
#pragma pop

/* tu file MenuItemTextDefault */
#pragma push
#pragma cplusplus on

struct Obj_fn_8002565C {
  virtual void v0();
  virtual void v1();
};

extern "C" {
#pragma push
#pragma force_active on
// v4 of the base item: text to draw
char *MenuItemTextDefault(Item8028E4B4 *THIS) {
  return THIS->v1();
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file MenuItemLabelDefault */
#pragma push
#pragma force_active on
// v1 of the base item: label
PORT_C_ENTRY char *MenuItemLabelDefault(void) {
  return "DefaultMenuItem";
}
#pragma pop

/* tu file MenuItemHelpDefault */
#pragma push
#pragma force_active on
// v2 of the base item: help text, NULL to show the help of the item in v16
PORT_C_ENTRY char *MenuItemHelpDefault(void) {
  return "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
}
#pragma pop

/* tu file MenuItemIconDefault */
#pragma push
#pragma force_active on
// v5 of the base item: icon before the label, 0 for none
PORT_C_ENTRY s32 MenuItemIconDefault(void) {
    return 0;
}
#pragma pop

/* tu file MenuItemPickDefault */
#pragma push
#pragma force_active on
// v9 of the base item: a pressed
PORT_C_ENTRY s32 MenuItemPickDefault(void) {
    return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file MenuItemPressXNop */
#pragma push
#pragma force_active on
// v10 of the base item: x pressed
PORT_C_ENTRY s32 MenuItemPressXNop(void) {
    return 0;
}
#pragma pop

/* tu file MenuItemPressZNop */
#pragma push
#pragma force_active on
// v11 of the base item: z pressed
PORT_C_ENTRY s32 MenuItemPressZNop(void) {
    return 0;
}
#pragma pop

/* tu file MenuItemLeftRightNop */
#pragma push
#pragma force_active on
// v12 of the base item: left or right held
PORT_C_ENTRY s32 MenuItemLeftRightNop(void) {
    return 0;
}
#pragma pop

/* tu file MenuItemIdleNop */
#pragma push
#pragma force_active on
// v13 of the base item: every tick without a button
PORT_C_ENTRY s32 MenuItemIdleNop(void) {
    return 0;
}
#pragma pop

/* tu file MenuItemEnterNop */
#pragma push
#pragma force_active on
// v14 of the base item: the cursor comes to it
PORT_C_ENTRY s32 MenuItemEnterNop(void) {
    return 0;
}
#pragma pop

/* tu file MenuItemLeaveNop */
#pragma push
#pragma force_active on
// v15 of the base item: the cursor leaves it, or the menu closes
PORT_C_ENTRY s32 MenuItemLeaveNop(void) {
    return 0;
}
#pragma pop

/* tu file MenuItemSlotDefault */
#pragma push
#pragma force_active on
// v16 of the base item: the slot whose help shows when v2 is NULL
PORT_C_ENTRY ItemSlot *MenuItemSlotDefault(void) {
    return 0;
}
#pragma pop

/* tu file MenuCloseTicksDefault */
#pragma push
#pragma force_active on
// v24 of the base menu: ticks to close
PORT_C_ENTRY s32 MenuCloseTicksDefault(void) {
    return 0;
}
#pragma pop

/* tu file MenuOpenTicksDefault */
#pragma push
#pragma force_active on
// v23 of the base menu: ticks to open
PORT_C_ENTRY s32 MenuOpenTicksDefault(void) {
    return 1;
}
#pragma pop

/* tu file MenuRowHeightDefault */
#pragma push
#pragma force_active on
// v20 of the base menu: height of a row
PORT_C_ENTRY s32 MenuRowHeightDefault(void) {
    return 0x10;
}
#pragma pop

/* tu file MenuItemsYDefault */
#pragma push
#pragma force_active on
// v17 of the base menu: y of the first item
PORT_C_ENTRY s32 MenuItemsYDefault(void) {
    return 0;
}
#pragma pop

/* tu file MenuItemsXDefault */
#pragma push
#pragma force_active on
// v16 of the base menu: x of the items
PORT_C_ENTRY s32 MenuItemsXDefault(void) {
    return 0x10;
}
#pragma pop

/* tu file MenuGetItem */
#pragma push
#pragma force_active on
#pragma cplusplus on
// v15 of the base menu: item, NULL after the last
extern "C" Item8028E4B4 *MenuGetItem(const Menu8028E500 *THIS, s32 INDEX) {
  return THIS->LIST[INDEX];
}
#pragma pop

/* tu file MenuPlaceItemsNop */
#pragma push
#pragma force_active on
// v5 of the base menu: refresh, the items were made
PORT_C_ENTRY void MenuPlaceItemsNop(void) {

}
#pragma pop

/* tu file MenuDepthDefault */
#pragma push
#pragma force_active on
// v25 of the base menu: depth
PORT_C_ENTRY f32 MenuDepthDefault(void) {
    return (100.0f);
}
#pragma pop

/* tu file MenuOpensWithoutCursor */
#pragma push
#pragma force_active on
// v1 of the base menu: opens without a cursor (nonzero)
PORT_C_ENTRY s32 MenuOpensWithoutCursor(void) {
    return 0;
}
#pragma pop

/* tu file MenuOpenSoundDefault */
#pragma push
#pragma force_active on
// v26 of the base menu: sound when it opens
PORT_C_ENTRY char *MenuOpenSoundDefault(void) {
    return NULL;
}
#pragma pop

/* tu file MenuOpenedNop */
#pragma push
#pragma force_active on
// v3 of the base menu: opens, before its first refresh
PORT_C_ENTRY void MenuOpenedNop(void) {

}
#pragma pop

/* tu file MenuHeightDefault */
#pragma push
#pragma force_active on
// v19 of the base menu: height, 0 for as many rows as there are items
PORT_C_ENTRY s32 MenuHeightDefault(void) {
    return 0;
}
#pragma pop

/* tu file MenuWidthDefault */
#pragma push
#pragma force_active on
// v18 of the base menu: width
PORT_C_ENTRY s32 MenuWidthDefault(void) {
    return 0xC0;
}
#pragma pop

/* tu file MenuClosedNop */
#pragma push
#pragma force_active on
// v4 of the base menu: closed
PORT_C_ENTRY void MenuClosedNop(void) {

}
#pragma pop

/* tu file MenuCloseSoundDefault */
#pragma push
#pragma force_active on
// v27 of the base menu: sound when it closes
PORT_C_ENTRY char *MenuCloseSoundDefault(void) {
    return NULL;
}
#pragma pop

/* tu file MenuErrorSoundDefault */
#pragma push
#pragma force_active on
// v29 of the base menu: error sound
PORT_C_ENTRY char *MenuErrorSoundDefault(void) {
  return "SFX_SYS_MISS1";
}
#pragma pop

/* tu file MenuCancelSoundDefault */
#pragma push
#pragma force_active on
// v28 of the base menu: cancel sound
PORT_C_ENTRY char *MenuCancelSoundDefault(void) {
  return "SFX_SYS_CANCEL1";
}
#pragma pop

/* tu file MenuSelectSoundDefault */
#pragma push
#pragma force_active on
// v30 of the base menu: select sound
PORT_C_ENTRY char *MenuSelectSoundDefault(void) {
  return "SFX_SYS_SELECT1";
}
#pragma pop

/* tu file MenuPressStartNop */
#pragma push
#pragma force_active on
// v9 of the base menu: start pressed
PORT_C_ENTRY s32 MenuPressStartNop(void) {
    return 0;
}
#pragma pop

/* tu file MenuPressZNop */
#pragma push
#pragma force_active on
// v8 of the base menu: z pressed
PORT_C_ENTRY s32 MenuPressZNop(void) {
    return 0;
}
#pragma pop

/* tu file MenuCursorSoundDefault */
#pragma push
#pragma force_active on
// v31 of the base menu: cursor sound
PORT_C_ENTRY char *MenuCursorSoundDefault(void) {
  return "SFX_SYS_CURSOR_WINDOW_MOVE1";
}
#pragma pop

/* tu file MenuTitleDefault */
#pragma push
#pragma force_active on
// v0 of the base menu: title
PORT_C_ENTRY char *MenuTitleDefault(void) {
  return "DefaultMenu";
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8028E460[16] = {0x00002003, (ProcWord)"E_Menu", 0x00002004, (ProcWord)&MenuClosed, 0x00002005, (ProcWord)&MenuDraw, 0x0000100B, 0x0000200F, (ProcWord)&MenuSetOpen, 0x0000201A, (ProcWord)&MenuUpdate, 0x00001023, 0x0000200F, (ProcWord)&MenuStartClosing, 0x0000100B, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8028E4A0[5] = {0x00002003, (ProcWord)"E_MenuItem", 0x00001006, 0x0000100B, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8028E4B4[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MenuItemLabelDefault, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&MenuItemPickDefault, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#include "game/proto/menu_base_slots.h"
