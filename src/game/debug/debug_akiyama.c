#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/debug_functions.h"
#include "game/native_vtbl.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_vtables.h"
#include "game/debug/debug_akiyama_objects.h"
#ifdef __MWERKS__
PORT_LAYOUT(DebugMenuStorage, PORT_OFFSET(Obj80375C5C, p) == 0 &&
  PORT_OFFSET(Obj80375C5C, vt) == 4 && sizeof(Obj80375C5C) == 8)
#else
#include "game/menu/item_menu_class_functions.h"
#include "game/menu/menu_item_work.h"
#endif
#include "game/proto/map_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/proc.h"
#include "game/proto/tex_db.h"
#include "game/proto/auxiliary.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/menu/menu_item_vtbl.h"
#include "game/item/convoy_items.h"
#include "game/proto/item_functions.h"
#include "game/menu/menu_model.h"
#include "game/strraw.h"
#include "game/proto/menu_base_slots.h"
#include "game/proto/menu.h"
#include "game/proto/map_item_menus.h"
#include "game/proto/bases_main.h"
#include "game/proto/unit_functions.h"
#include "game/proto/menu_providers.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
PORT_C_BEGIN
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
  P[7] = "BasesProxyDesc";
  P[8] = "BasesResumeProxyDesc";
  P[9] = "BasesReportProxyDesc";
  P[10] = "Akiyama";
  P[11] = "N/A";
  P[12] = "DefaultMenuItem";
  P[13] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[14] = "DefaultMenu";
  P[15] = "SFX_SYS_CANCEL1";
  P[16] = "SFX_SYS_MISS1";
  P[17] = "SFX_SYS_SELECT1";
  P[18] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[19] = "Unlock All Tutorials";
  P[20] = "String Test";
  P[21] = "E_BMapPlph";
  P[22] = "\216\204\202\315\201w#X3A\203T\203\223\203_\201[\203X\203g\201[\203\200#x\201x\202\305\202\267\201B";
  P[23] = "\216\204\202\315\201w#X46\203T\203\223\203_\201[\203X\203g\201[\203\200#x\201x\202\305\202\267\201B";
  P[24] = "\216\204\202\315\201w\203T\203\223\203_\201[\203X\203g\201[\203\200\201x\202\305\202\267\201B";
  P[25] = "Base Test";
  P[26] = "Select Reinforcement";
  P[27] = "_mikata_c";
  P[28] = "March";
  P[29] = "Pre-Base Infomation";
  P[30] = "Resume Base Test";
  P[31] = "Base";
  P[32] = "String Editer Test";
  P[33] = "Fill Storage";
  P[34] = "IID_VULNERARY";
  P[35] = "Vf[%d] : %7d";
  P[36] = "---------------";
  P[37] = "Ratio : %7.4f%";
  P[38] = "Bright: %7.4f";
  P[39] = "string constructor: n > max_size\012";
  P[40] = "basic_string::length error.  Resizing out of range\012";
  P[41] = "Memory allocation failure";
}
static void tu_pool_lbl_8027C790(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
}

// one item after the other, each has a table of functions and an object that holds nothing but the address of the table. the host has
// classes for them in rt_map_objects.cpp
extern ProcWord lbl_80298A98[];
extern ProcWord lbl_80298AC0[];
extern ProcWord lbl_80298B00[];
extern void *lbl_80298B4C[];
extern void *lbl_80298C74[];
extern void *lbl_80298E44[];
extern void *lbl_802990A4[];
extern void *lbl_802990F0[];
extern void *lbl_8029913C[];
extern void *lbl_80299188[];
extern void *lbl_80375BC8;
extern void *lbl_80375BCC;
extern void *lbl_80375BD0;
extern void *lbl_80375C4C;
extern void *lbl_80375C50;
#ifdef __MWERKS__
extern void *lbl_80298A88[];
extern void *lbl_80298B2C[];
extern void *lbl_80298BA0[];
extern void *lbl_80298C28[];
extern void *lbl_80298CC0[];
extern void *lbl_80298D48[];
extern void *lbl_80298D9C[];
extern void *lbl_80298DF0[];
extern void *lbl_80298E90[];
extern void *lbl_80298EDC[];
extern void *lbl_80298F28[];
extern void *lbl_80298F74[];
extern void *lbl_80298FC0[];
extern void *lbl_8029900C[];
extern void *lbl_80299058[];
extern void *lbl_80375C30;
extern void *lbl_80375C34;
extern void *lbl_80375C38;
extern void *lbl_80375C3C;
extern void *lbl_80375C40;
extern void *lbl_80375C44;
extern void *lbl_80375C48;
extern void *lbl_80375C54;
extern void *lbl_80375C64;
// the three rows of the string test and its menu, each made the first time the test opens
extern s8 lbl_80375C0C;
extern void *lbl_80375C10;
extern s8 lbl_80375C14;
extern void *lbl_80375C18;
extern s8 lbl_80375C1C;
extern void *lbl_80375C20;
extern s8 lbl_80375C24;
extern void *lbl_80375C28[2];
#endif
// the texts of the three rows with numbers
extern char lbl_80335AD8[];
extern char lbl_80335AF8[];
extern char lbl_80335B18[];

struct BMapSallyProc *SallyOpen(Proc802B0BB8 *PARENT);
u8 *BasesReportOpen(sptr PARENT);
void __dt__3StrFv(StrRaw *s, s32 flag);
void __ct__3StrFPCcRC5Alloc(StrRaw *s, const char *p, void *alloc);
#ifdef PORT_GAME_SDK
u32 strlen(const char *s);
int sprintf(char *buf, const char *fmt, ...);
#endif

#pragma push
#pragma force_active on
#pragma use_lmw_stmw on
static inline void make_tap_row(Obj80375BD4 *ROW, s32 TAP) {
  ROW->vt = lbl_8028E4B4;
  ROW->vt = lbl_802990A4;
  ROW->id = TAP;
}

// makes the items when the program starts
void DebugAkiyamaInit(void) {
  lbl_80375BC8 = lbl_80299188;
  lbl_80375BCC = lbl_8029913C;
  lbl_80375BD0 = lbl_802990F0;
  make_tap_row(&lbl_80375BD4, 0);
  make_tap_row(&lbl_80375BDC, 1);
  make_tap_row(&lbl_80375BE4, 2);
  make_tap_row(&lbl_80375BEC, 3);
  make_tap_row(&lbl_80375BF4, 4);
  make_tap_row(&lbl_80375BFC, 5);
  make_tap_row(&lbl_80375C04, 6);
#ifdef __MWERKS__
  lbl_80375C30 = lbl_80299058;
  lbl_80375C34 = lbl_8029900C;
  lbl_80375C38 = lbl_80298FC0;
  lbl_80375C3C = lbl_80298F74;
  lbl_80375C40 = lbl_80298F28;
  lbl_80375C44 = lbl_80298EDC;
  lbl_80375C48 = lbl_80298E90;
  lbl_80375C4C = lbl_80298E44;
  lbl_80375C50 = lbl_80298C74;
  lbl_80375C54 = lbl_80298C28;
  lbl_80375C5C.vt = MENU_VTABLE8028E500(__vt__9V8028E500);
  lbl_80375C5C.p = lbl_80298B2C;
  lbl_80375C5C.vt = lbl_80298BA0;
  lbl_80375C64 = lbl_80298B4C;
#endif
}
#pragma use_lmw_stmw reset

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const DebugAkiyamaInit__ctor = (void *)DebugAkiyamaInit;

// the page of the programmer akiyama in the debug menu of the map: its icon, its name, and the menu it opens
s32 DebugAkiyamaIcon(void) {
  return 0x21;
}

const char *DebugAkiyamaLabel(void) {
  return "Akiyama";
}

s32 DebugAkiyamaPick(struct Item80298B4C *ITEM, Proc802B0BB8 *MENU) {
#ifdef __MWERKS__
  UnitsLoadModels();
  MenuOpen(&lbl_80375C5C, MENU, 0);
#else
  UnitsLoadModels();
  port_open_80375C5C(MENU);
#endif
  return MENU_SOUND_SELECT;
}

// "Unlock All Tutorials" puts all lessons on the list of the guide
const char *DebugUnlockTutorialsLabel(void) {
  return "Unlock All Tutorials";
}

s32 DebugUnlockTutorialsPick(void) {
  s32 i;
  for (i = 0; i < 64; i++) {
    SkillSetAdd(lbl_8033A708.LESSONS_LISTED, i);
  }
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}

// "String Test" opens a menu of three texts, two of them with another code for the colour
const char *DebugStringTestLabel(void) {
  return "String Test";
}

s32 DebugStringTestState(void) {
  return MENU_ITEM_NORMAL;
}

s32 DebugStringTestPick(void) {
  Proc802B0BB8 *MAP;

  MAP = ProcFindByName("E_BMapPlph");
  MapWindowsHide();
  ProcGoto(MAP, 0);
#ifdef __MWERKS__
  if (lbl_80375C0C == 0) {
    lbl_80375C10 = lbl_80298DF0;
    lbl_80375C0C = 1;
  }
  if (lbl_80375C14 == 0) {
    lbl_80375C18 = lbl_80298D9C;
    lbl_80375C14 = 1;
  }
  if (lbl_80375C1C == 0) {
    lbl_80375C20 = lbl_80298D48;
    lbl_80375C1C = 1;
  }
  if (lbl_80375C24 == 0) {
    lbl_80375C28[1] = MENU_VTABLE8028E500(__vt__9V8028E500);
    lbl_80375C28[0] = lbl_80298A88;
    lbl_80375C28[1] = lbl_80298CC0;
    lbl_80375C24 = 1;
  }
  MenuOpen(lbl_80375C28, MAP, 0);
#else
  port_open_80375C28(MAP);
#endif
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}

// where that menu stands: the x of its rows, its width, the height of a row, and its corner
s32 DebugStringTestMenuItemX(void) {
  return 32;
}

s32 DebugStringTestMenuWidth(void) {
  return 264;
}

s32 DebugStringTestMenuRowHeight(void) {
  return 32;
}

s32 DebugStringTestMenuX(void) {
  return 172;
}

s32 DebugStringTestMenuY(void) {
  return 160;
}

// its three rows say i am a thunderstorm with narrow, wide and plain letters. pressing a does nothing
const char *DebugStringNarrowLabel(void) {
  return "\216\204\202\315\201w#X3A\203T\203\223\203_\201[\203X\203g\201[\203\200#x\201x\202\305\202\267\201B";
}

s32 DebugStringNarrowPick(void) {
  return 0;
}

const char *DebugStringWideLabel(void) {
  return "\216\204\202\315\201w#X46\203T\203\223\203_\201[\203X\203g\201[\203\200#x\201x\202\305\202\267\201B";
}

s32 DebugStringWidePick(void) {
  return 0;
}

const char *DebugStringPlainLabel(void) {
  return "\216\204\202\315\201w\203T\203\223\203_\201[\203X\203g\201[\203\200\201x\202\305\202\267\201B";
}

s32 DebugStringPlainPick(void) {
  return 0;
}

// "Base Test" opens the test of the base for the unit under the cursor
const char *DebugBaseTestLabel(void) {
  return "Base Test";
}

s32 DebugBaseTestState(void) {
  return MENU_ITEM_NORMAL;
}

s32 DebugBaseTestPick(void *SELF, void *MENU, MenuItemProc *ITEM) {
  Proc802B0BB8 *MAP;

  if (ITEM->W.STATE == MENU_ITEM_GREY) {
    return MENU_SOUND_MISS;
  }
  lbl_802F99A8.VALUE = lbl_802D49F8.units[(s8)lbl_8033A708.CURSOR_X + (s8)lbl_8033A708.CURSOR_Y * 64];
  MAP = ProcFindByName("E_BMapPlph");
  MapWindowsHide();
  ProcGoto(MAP, 0);
  BasesTestOpen(MAP);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}

// "Select Reinforcement" opens the choice of the units that join later, from the group with the chapter's name and "_mikata_c"
const char *DebugReinforcementLabel(void) {
  return "Select Reinforcement";
}

s32 DebugReinforcementState(void) {
  return MENU_ITEM_NORMAL;
}

#pragma push
#pragma opt_common_subs off
static inline void append_text(StrRaw *TEXT, const char *MORE) {
  StrAppendChars(TEXT, (sptr)MORE, strlen(MORE));
}

s32 DebugReinforcementPick(void) {
  StrRaw GROUP;
  u8 ALLOCATOR[4];
  sptr MAP;

  MAP = (sptr)ProcFindByName("E_BMapPlph");
  __ct__3StrFPCcRC5Alloc(&GROUP, lbl_8033A708.NAME, ALLOCATOR);
  append_text(&GROUP, "_mikata_c");
  MapWindowsHide();
  ProcGoto((Proc802B0BB8 *)MAP, 0);
  AuxiliaryOpen(StrChars(&GROUP), (void *)MAP);
  __dt__3StrFv(&GROUP, -1);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

// "March" opens the preparations for a battle
const char *DebugMarchLabel(void) {
  return "March";
}

s32 DebugMarchState(void) {
  return MENU_ITEM_NORMAL;
}

s32 DebugMarchPick(void) {
  Proc802B0BB8 *MAP = ProcFindByName("E_BMapPlph");
  MapWindowsHide();
  ProcGoto(MAP, 0);
  SallyOpen(MAP);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}

// goes from the map to the script of a screen of the base
static inline void leave_map_for(ProcWord *SCRIPT) {
  Proc802B0BB8 *MAP = ProcFindByName("E_BMapPlph");
  if (MAP != NULL) {
    MapWindowsHide();
    ProcGoto(MAP, 0);
  }
  ProcStartBlocking(SCRIPT, MAP);
}

// "Pre-Base Infomation" shows the report before the base
const char *DebugPreBaseLabel(void) {
  return "Pre-Base Infomation";
}

s32 DebugPreBaseState(void) {
  return MENU_ITEM_NORMAL;
}

s32 DebugPreBasePick(void) {
  leave_map_for(lbl_80298B00);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}

// "Resume Base Test" opens the base and then the bonus experience, as a loaded save does
const char *DebugResumeBaseLabel(void) {
  return "Resume Base Test";
}

s32 DebugResumeBaseState(void) {
  return MENU_ITEM_NORMAL;
}

s32 DebugResumeBasePick(void) {
  leave_map_for(lbl_80298AC0);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}

// "Base" opens the base
const char *DebugBaseLabel(void) {
  return "Base";
}

s32 DebugBaseState(void) {
  return MENU_ITEM_NORMAL;
}

s32 DebugBasePick(void) {
  leave_map_for(lbl_80298A98);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}

// "String Editer Test" opens the keyboard for names
const char *DebugKeyboardLabel(void) {
  return "String Editer Test";
}

s32 DebugKeyboardState(void) {
  return MENU_ITEM_NORMAL;
}

s32 DebugKeyboardPick(void) {
  sptr MAP = (sptr)ProcFindByName("E_BMapPlph");
  MapWindowsHide();
  ProcGoto((Proc802B0BB8 *)MAP, 0);
  BasesDebugOpen(MAP, 1);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}

// "Fill Storage" fills the convoy with vulneraries
const char *DebugFillStorageLabel(void) {
  return "Fill Storage";
}

s32 DebugFillStorageState(void) {
  return MENU_ITEM_NORMAL;
}

#pragma push
#pragma opt_loop_invariants off
s32 DebugFillStoragePick(void) {
  while (ConvoyFindFree(CONVOY_ITEMS) >= 0) {
    ConvoyAddByIID(CONVOY_ITEMS, "IID_VULNERARY");
  }
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

// a menu for the filter that softens the picture between the lines of the tv (GXSetCopyFilter). it weighs seven lines, a weight of
// 64 in all is the brightness of the picture, and RATIO of it is on the three lines in the middle. nothing opens this menu any more
typedef struct FilterMenu80103DA0 {
  u8 PAD0[8];
  f32 WEIGHT;
  f32 RATIO;
  u16 INNER;
  u16 OUTER;
  u8 TAPS[7];
  u8 CHANGED;
} FilterMenu80103DA0;

// the most the three middle lines and the four outer ones can weigh
#define INNER_MOST 0xC0
#define OUTER_MOST 0x100

static inline FilterMenu80103DA0 *filter_of(void *ITEM) {
  Proc802B0BB8 *MENU = ((Proc802B0BB8 *)ITEM)->PARENT;
  return (FilterMenu80103DA0 *)(PROC_VIEW_OF(MenuProc, MENU))->W.MENU;
}

// a row for the weight of each line
char *DebugFilterTapLabel(Obj80375BD4 *ROW, u8 *ITEM) {
  s32 TAP = ROW->id;
  FilterMenu80103DA0 *FILTER = filter_of(ITEM);
  sprintf(lbl_80335B18, "Vf[%d] : %7d", TAP, FILTER->TAPS[TAP]);
  return lbl_80335B18;
}

s32 DebugFilterTapPick(void) {
  return 0;
}

// a line between the rows
const char *DebugFilterSeparatorLabel(void) {
  return "---------------";
}

s32 DebugFilterSeparatorPick(void) {
  return 0;
}

char *DebugFilterRatioLabel(void *ROW, u8 *ITEM) {
  FilterMenu80103DA0 *FILTER = filter_of(ITEM);
#ifdef __MWERKS__
  sprintf(lbl_80335AF8, "Ratio : %7.4f%", 100.0f * FILTER->RATIO);
#else
  sprintf(lbl_80335AF8, "Ratio : %7.4f%%", 100.0f * FILTER->RATIO);
#endif
  return lbl_80335AF8;
}

// left and right move weight between the middle and the outer lines
s32 DebugFilterRatioAdjust(void *ROW, void *MENU) {
  FilterMenu80103DA0 *FILTER = (FilterMenu80103DA0 *)((MenuProc *)MENU)->W.MENU;

  if (FILTER->INNER != 0 && FILTER->OUTER < 0xFC && (PLAYER_PAD->trig & PAD_ANY_LEFT)) {
    FILTER->INNER--;
    FILTER->OUTER++;
    FILTER->RATIO = FILTER->INNER / FILTER->WEIGHT;
    FILTER->CHANGED = 1;
  } else if (FILTER->INNER < INNER_MOST && FILTER->OUTER != 0 && (PLAYER_PAD->trig & PAD_ANY_RIGHT)) {
    FILTER->INNER++;
    FILTER->OUTER--;
    FILTER->RATIO = FILTER->INNER / FILTER->WEIGHT;
    FILTER->CHANGED = 1;
  }
  return 0;
}

char *DebugFilterBrightnessLabel(void *ROW, u8 *ITEM) {
  FilterMenu80103DA0 *FILTER = filter_of(ITEM);
  sprintf(lbl_80335AD8, "Bright: %7.4f", FILTER->WEIGHT / 64.0f);
  return lbl_80335AD8;
}

// left and right change the brightness and keep the ratio
s32 DebugFilterBrightnessAdjust(void *ROW, void *MENU) {
  FilterMenu80103DA0 *FILTER = (FilterMenu80103DA0 *)((MenuProc *)MENU)->W.MENU;

  if (FILTER->WEIGHT > 0.0f && (PLAYER_PAD->trig & PAD_ANY_LEFT)) {
    FILTER->WEIGHT -= 1.0f;
    FILTER->INNER = FILTER->WEIGHT * FILTER->RATIO;
    FILTER->OUTER = FILTER->WEIGHT - FILTER->INNER;
    FILTER->CHANGED = 1;
  } else if (FILTER->INNER < INNER_MOST && FILTER->OUTER < OUTER_MOST && (PLAYER_PAD->trig & PAD_ANY_RIGHT)) {
    FILTER->WEIGHT += 1.0f;
    FILTER->INNER = FILTER->WEIGHT * FILTER->RATIO;
    FILTER->OUTER = FILTER->WEIGHT - FILTER->INNER;
    FILTER->CHANGED = 1;
  }
  return 0;
}

// the functions of an item, in the order of the slots of Item8028E4B4. what an item doesn't say itself is the function every item has
#define ITEM_TABLE(LABEL, TEXT, ICON, STATE, DRAW, PICK, ADJUST) \
  NULL, NULL, (void *)&MenuItemMessageDefault, (void *)&LABEL, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&TEXT, (void *)&ICON, \
  (void *)&STATE, (void *)&MenuItemStateAt, (void *)&DRAW, (void *)&PICK, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&ADJUST, \
  (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault
// an item with a state, one that is always there, one in a window, and a row of the filter menu
#define DEBUG_ITEM(LABEL, STATE, PICK) ITEM_TABLE(LABEL, MenuItemTextDefault, MenuItemIconDefault, STATE, MenuItemDrawDefault, PICK, MenuItemLeftRightNop)
#define PLAIN_ITEM(LABEL, PICK) DEBUG_ITEM(LABEL, MenuItemStateDefault, PICK)
#define WINDOW_ITEM(LABEL, ICON, PICK) \
  ITEM_TABLE(LABEL, MenuItemTextDefault, ICON, MenuItemStateDefault, LabelMenuItemDraw, PICK, MenuItemLeftRightNop), (void *)&LabelMenuItemBegin, (void *)&LabelMenuItemColour
#define FILTER_ITEM(TEXT, PICK, ADJUST) ITEM_TABLE(MenuItemLabelDefault, TEXT, MenuItemIconDefault, MenuItemStateDefault, MenuItemDrawDefault, PICK, ADJUST)

#ifdef __MWERKS__
// the rows of the string test
PORT_SECTION(".data") void *lbl_80298A88[4] = {&lbl_80375C10, &lbl_80375C18, &lbl_80375C20, NULL};
#endif

// the base, the base of a loaded save and the report before it, each between two fades
PORT_SECTION(".data") ProcWord lbl_80298A98[10] = {
  0x00002003, (ProcWord)"BasesProxyDesc",
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&BasesOpen,
  0x00022103, 0x000000C8,
  0x00000000};

PORT_SECTION(".data") ProcWord lbl_80298AC0[16] = {
  0x00002003, (ProcWord)"BasesResumeProxyDesc",
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&BasesOpen,
  0x00012103, 0x00000000,
  0x00001104,
  0x0004100A,
  0x0000200F, (ProcWord)&BasesOpenAtExp,
  0x00022103, 0x000000C8,
  0x00000000};

PORT_SECTION(".data") ProcWord lbl_80298B00[11] = {
  0x00002003, (ProcWord)"BasesReportProxyDesc",
  0x00032102, 0x000000C8,
  0x00001104,
  0x0000200F, (ProcWord)&BasesReportOpen,
  0x00001104,
  0x00022103, 0x000000C8,
  0x00000000};

#ifdef __MWERKS__
// the items of the page: fill storage, the keyboard, the base, the report, march, reinforcement and the tutorials
PORT_SECTION(".data") void *lbl_80298B2C[8] = {
  &lbl_80375C30, &lbl_80375C34, &lbl_80375C38, &lbl_80375C40, &lbl_80375C44, &lbl_80375C48, &lbl_80375C54, NULL};
#endif

PORT_SECTION(".data") void *lbl_80298B4C[21] = {WINDOW_ITEM(DebugAkiyamaLabel, DebugAkiyamaIcon, DebugAkiyamaPick)};

#ifdef __MWERKS__
// the menu of the page, a plain one
PORT_SECTION(".data") void *lbl_80298BA0[34] = {
  NULL, NULL, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&MenuDrawDefault, (void *)&MenuOpenedNop, (void *)&MenuClosedNop,
  (void *)&MenuPlaceItemsNop, (void *)&MenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop,
  (void *)&MenuDrawCursorDefault, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons,
  (void *)&MenuGetItem, (void *)&MenuItemsXDefault, (void *)&MenuItemsYDefault, (void *)&MenuWidthDefault, (void *)&MenuHeightDefault,
  (void *)&MenuRowHeightDefault, (void *)&MenuCascadeX, (void *)&MenuCascadeY, (void *)&MenuOpenTicksDefault, (void *)&MenuCloseTicksDefault,
  (void *)&MenuDepthDefault, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault,
  (void *)&MenuSelectSoundDefault, (void *)&MenuCursorSoundDefault};

PORT_SECTION(".data") void *lbl_80298C28[19] = {PLAIN_ITEM(DebugUnlockTutorialsLabel, DebugUnlockTutorialsPick)};
#endif
PORT_SECTION(".data") void *lbl_80298C74[19] = {DEBUG_ITEM(DebugStringTestLabel, DebugStringTestState, DebugStringTestPick)};

#ifdef __MWERKS__
// the menu of the string test, which has a place and a size of its own, and its rows
PORT_SECTION(".data") void *lbl_80298CC0[34] = {
  NULL, NULL, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&MenuDrawDefault, (void *)&MenuOpenedNop, (void *)&MenuClosedNop,
  (void *)&MenuPlaceItemsNop, (void *)&MenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop,
  (void *)&MenuDrawCursorDefault, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons,
  (void *)&MenuGetItem, (void *)&DebugStringTestMenuItemX, (void *)&MenuItemsYDefault, (void *)&DebugStringTestMenuWidth, (void *)&MenuHeightDefault,
  (void *)&DebugStringTestMenuRowHeight, (void *)&DebugStringTestMenuX, (void *)&DebugStringTestMenuY, (void *)&MenuOpenTicksDefault, (void *)&MenuCloseTicksDefault,
  (void *)&MenuDepthDefault, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault,
  (void *)&MenuSelectSoundDefault, (void *)&MenuCursorSoundDefault};
PORT_SECTION(".data") void *lbl_80298D48[21] = {WINDOW_ITEM(DebugStringNarrowLabel, MenuItemIconDefault, DebugStringNarrowPick)};
PORT_SECTION(".data") void *lbl_80298D9C[21] = {WINDOW_ITEM(DebugStringWideLabel, MenuItemIconDefault, DebugStringWidePick)};
PORT_SECTION(".data") void *lbl_80298DF0[21] = {WINDOW_ITEM(DebugStringPlainLabel, MenuItemIconDefault, DebugStringPlainPick)};
#endif

PORT_SECTION(".data") void *lbl_80298E44[19] = {DEBUG_ITEM(DebugBaseTestLabel, DebugBaseTestState, DebugBaseTestPick)};
#ifdef __MWERKS__
PORT_SECTION(".data") void *lbl_80298E90[19] = {DEBUG_ITEM(DebugReinforcementLabel, DebugReinforcementState, DebugReinforcementPick)};
PORT_SECTION(".data") void *lbl_80298EDC[19] = {DEBUG_ITEM(DebugMarchLabel, DebugMarchState, DebugMarchPick)};
PORT_SECTION(".data") void *lbl_80298F28[19] = {DEBUG_ITEM(DebugPreBaseLabel, DebugPreBaseState, DebugPreBasePick)};
PORT_SECTION(".data") void *lbl_80298F74[19] = {DEBUG_ITEM(DebugResumeBaseLabel, DebugResumeBaseState, DebugResumeBasePick)};
PORT_SECTION(".data") void *lbl_80298FC0[19] = {DEBUG_ITEM(DebugBaseLabel, DebugBaseState, DebugBasePick)};
PORT_SECTION(".data") void *lbl_8029900C[19] = {DEBUG_ITEM(DebugKeyboardLabel, DebugKeyboardState, DebugKeyboardPick)};
PORT_SECTION(".data") void *lbl_80299058[19] = {DEBUG_ITEM(DebugFillStorageLabel, DebugFillStorageState, DebugFillStoragePick)};
#endif

// the rows of the filter menu: a line's weight, the line between, the ratio and the brightness
PORT_SECTION(".data") void *lbl_802990A4[19] = {FILTER_ITEM(DebugFilterTapLabel, DebugFilterTapPick, MenuItemLeftRightNop)};
PORT_SECTION(".data") void *lbl_802990F0[19] = {PLAIN_ITEM(DebugFilterSeparatorLabel, DebugFilterSeparatorPick)};
PORT_SECTION(".data") void *lbl_8029913C[19] = {FILTER_ITEM(DebugFilterRatioLabel, MenuItemPickDefault, DebugFilterRatioAdjust)};
PORT_SECTION(".data") void *lbl_80299188[20] = {FILTER_ITEM(DebugFilterBrightnessLabel, MenuItemPickDefault, DebugFilterBrightnessAdjust), NULL};
#pragma pop

PORT_C_END

#ifndef __MWERKS__
class Item80298B4C : public Item802905A8 {
public:
  char *v1() MENU_OVERRIDE { return const_cast<char *>(DebugAkiyamaLabel()); }
  s32 v5() MENU_OVERRIDE { return DebugAkiyamaIcon(); }
  s32 v9(MenuProc *MENU, MenuItemProc *) MENU_OVERRIDE {
    return DebugAkiyamaPick(this, process_of(MENU));
  }
};
PORT_LAYOUT(Item80298B4CSize, sizeof(Item80298B4C) == 4)
PORT_C_BEGIN
Item80298B4C lbl_80375C64;
PORT_C_END
#endif
