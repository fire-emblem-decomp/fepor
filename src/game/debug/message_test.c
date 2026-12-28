#include "m2c/m2c_prelude.h"
#pragma push
#pragma cplusplus on
#include "game/debug/message_test_menu.h"
#pragma pop
#include "game/menu/menu_item_work.h"
#include "game/proto/event_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/native_vtbl.h"
#include "game/proto/menu_base_slots.h"
#include "game/system/proc_record.h"
#include "game/menu/menu_vtables.h"
#include "game/proto/event_functions_apart_2.h"
#include "game/proto/message_test.h"
#include "game/proto/text_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/id_get_kind.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"
#include "game/menu/menu_model.h"
#include "game/proto/menu.h"
#include "game/event/event_flag_table.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/debug/debug_show_flags.h"
#include "game/map/game_state.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/save/system_record.h"
#include "game/menu/menu_work.h"
#include "game/system/cache_flags.h"
#include "game/system/id_kinds.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_80375E38;
extern void *lbl_80375E3C;
extern void *lbl_80375E40;
PORT_C_END
#endif
PORT_C_BEGIN
// the keys of all messages, what each one is (MessageKind), and how many there are
extern void *lbl_80375E20;
extern u8 *lbl_80375E24;
extern s32 lbl_80375E28;
// the page of the list, how many pages there are, and the message a was pressed on
extern s32 lbl_80375E2C;
extern s32 lbl_80375E30;
extern s32 lbl_80375E34;
PORT_C_END

// what the test colours a message by. a text with $R in front is a scene of the talk window, which should end with $UB$H
typedef enum MessageKind {
  MESSAGE_PLAIN = 0,
  MESSAGE_SCENE = 1,
  MESSAGE_SCENE_ENDS = 2,
  // has $UB$H, but not at its end
  MESSAGE_SCENE_ENDS_EARLY = 4
} MessageKind;

#define MESSAGE_KEYS ((char **)lbl_80375E20)
#define MESSAGES_PER_PAGE 24
// so many names are looked at for the keys of messages
#define MOST_NAMES 0x2800
#define PATH_SIZE 0x40

extern void * lbl_8029D800[];
extern void * lbl_8029D9A4[];
extern void * lbl_8029DA2C[];
extern void * lbl_8029DA78[];
extern void * lbl_8029DAC4[];
static void tu_pool_lbl_80280988(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "\223\372\226{\214\352";
  P[8] = "English";
  P[9] = "German";
  P[10] = "French";
  P[11] = "Spanish";
  P[12] = "Italian";
  P[13] = "Dutch";
  P[14] = "";
  P[15] = "D_";
  P[16] = "F_";
  P[17] = "S_";
  P[18] = "I_";
  P[19] = "_D";
  P[20] = "_F";
  P[21] = "_S";
  P[22] = "_I";
}
void MessageTestInit(void);
void MessageTestOpenList(Proc802B0BB8 *PROC);
void MessageTestShow(Proc802B0BB8 *PROC);
void MessageTestClose(void);

#pragma push
#pragma force_active on
// the list: 24 messages, the page and the end
PORT_SECTION(".data") void * lbl_8029D800[27] = {(void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E38, (void *)&lbl_80375E3C, (void *)&lbl_80375E40, (void *)0x00000000};
#pragma pop

/* tu file MessageTestOpen */
#pragma push
extern ProcWord lbl_8029D86C[];

#pragma push
#pragma force_active on
// the test: it loads the messages, opens the list, shows the message that was picked and starts again with the list. label 0x63
// leaves
PORT_SECTION(".data") ProcWord lbl_8029D86C[41] = {
  0x00002003, (ProcWord)"E_MessTest",
  0x00032102, 0x0000010A,
  0x00001104,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000200F, (ProcWord)&MessageTestInit,
  0x00022102, 0x0000010A,
  0x00001001,
  0x0000200F, (ProcWord)&MessageTestOpenList,
  0x0000100A,
  0x00032102, 0x0000010A,
  0x00001104,
  0x00002102, 0x00000000,
  0x0000200F, (ProcWord)&MessageTestShow,
  0x0000100A,
  0x0000200F, (ProcWord)&TalkClose,
  0x00022102, 0x0000010A,
  0x00001104,
  0x0000100C,
  // MESSAGE_TEST_AT_LEAVE
  0x00631001,
  0x00032102, 0x0000010A,
  0x00001104,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x0000200F, (ProcWord)&MessageTestClose,
  0x00022102, 0x0000010A,
  0x00001104,
  0x00000000
};
#pragma pop

#pragma push
#pragma force_active on
// the files with messages
PORT_SECTION(".data") char *lbl_8029D910[37] = {
  (char *)"c01.m", (char *)"c02.m", (char *)"c03.m", (char *)"c04.m", (char *)"c05.m", (char *)"c06.m",
  (char *)"c07.m", (char *)"c08.m", (char *)"c09.m", (char *)"c10.m", (char *)"c11.m", (char *)"c12.m",
  (char *)"c13.m", (char *)"c14.m", (char *)"c15.m", (char *)"c16.m", (char *)"c17.m", (char *)"c18.m",
  (char *)"c19.m", (char *)"c20.m", (char *)"c21.m", (char *)"c22.m", (char *)"c23.m", (char *)"c24.m",
  (char *)"c25.m", (char *)"c26.m", (char *)"c27.m", (char *)"c28.m", (char *)"c29.m", (char *)"c30.m",
  (char *)"c31.m", (char *)"common.m", (char *)"ending.m", (char *)"tut.m", (char *)"videomode.m", (char *)"yell.m",
  (char *)0x00000000
};
#pragma pop

// native pool order after the cNN.m names. mess/%s%s is read through a pool base pointer in MessageTestClose, the
// DefaultMenu group has no user, the strings after gf_canceled are stripped by the linker
static void SEED_POOL(const char **P) {
  P[0] = "mess/%s%s";
  P[1] = "gf_canceled";
  P[2] = "DefaultMenu";
  P[3] = "SFX_SYS_CANCEL1";
  P[4] = "SFX_SYS_MISS1";
  P[5] = "SFX_SYS_SELECT1";
  P[6] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[7] = "\217I\227\271";
  P[8] = "N/A";
  P[9] = "DefaultMenuItem";
  P[10] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
}

#pragma force_active on
// opens the test of all messages, from the debug menu
void MessageTestOpen(void *PARENT) {
  DEBUG_SHOW_TIMES = 0;
  DEBUG_SHOW_PROCESSES = 0;
  ProcStartBlocking(lbl_8029D86C, (Proc802B0BB8 *)PARENT);
}
#pragma pop

/* tu file MessageTestClose */
#pragma push
#include "game/system/language_names.h"

#ifdef PORT_GAME_SDK
s32 snprintf(char *, u32, const char *, ...);

char *strcpy(char *, const char *);
#endif

#pragma opt_loop_invariants off
#pragma force_active on
// leaves the test: the list and the files go
void MessageTestClose(void) {
  char PATH[PATH_SIZE];
  s32 i;
  char **FILES;
  Sys8033BFB8 *SYSTEM;
  char *POOL;
  char **FOLDERS;
  ArenaFreeTagged(lbl_80375E24);
  ArenaFreeTagged(lbl_80375E20);
  FILES = (*(char *(*)[])&lbl_8029D910);
  SYSTEM = &SYSTEM_RECORD;
  POOL = "-";
  FOLDERS = lbl_8028D1FC;
  lbl_80375E28 = 0;
  lbl_80375E20 = 0;
  for (i = 0; FILES[i] != NULL; i++) {
#ifdef __MWERKS__
    // "mess/%s%s" by its distance in the pool
    snprintf(PATH, PATH_SIZE, (POOL + 0x159), FOLDERS[(u8)SYSTEM->lang], FILES[i]);
#else
    snprintf(PATH, PATH_SIZE, "mess/%s%s", FOLDERS[(u8)SYSTEM->lang], FILES[i]);
#endif
    CacheReleasePath(PATH);
  }
}
#pragma pop

/* tu file MessageTestShow */
#pragma push
#include "game/menu/menu_result.h"

#pragma force_active on
// shows the message in the talk window, or leaves when the list was closed
void MessageTestShow(Proc802B0BB8 *PROC) {
  if (lbl_803754DA == MENU_WAS_CANCELLED) {
    ProcGoto(PROC, 0x63);
    return;
  }
  EventFlagClear((EventFlagTable *)lbl_8033A708.FB4, "gf_canceled");
  lbl_803753B0 &= ~EVENT_SKIPPED;
  TalkOpen(PORT_CAST(char *, ((void **)lbl_80375E20)[lbl_80375E34]), PROC);
}
#pragma pop

/* tu file MessageTestOpenList */
#pragma push
#ifdef __MWERKS__
PORT_C_BEGIN
extern void *lbl_80375E44[2];
PORT_C_END
#endif

#pragma force_active on
// opens the list
void MessageTestOpenList(Proc802B0BB8 *PROC) {
    MenuOpen(&lbl_80375E44, PROC, 0);
}
#pragma pop

/* tu file MessageTestInit */
#pragma push
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif

static inline u8 is_scene(void *KEY) {
  char *TEXT;
  if (KEY == NULL) {
    return 0;
  }
  TEXT = MessageGet((char *)KEY);
  if (TEXT[0] != '$') {
    return 0;
  }
  if (TEXT[1] != 'R') {
    return 0;
  }
  return 1;
}

static inline u8 is_end_code(char *TEXT) {
  if (TEXT[0] == '$' && TEXT[1] == 'U' && TEXT[2] == 'B' && TEXT[3] == '$' && TEXT[4] == 'H') {
    return 1;
  }
  return 0;
}

static inline u8 ends_with_code(void *KEY) {
  char *TEXT;
  if (KEY == NULL) {
    return 0;
  }
  TEXT = MessageGet((char *)KEY);
  return is_end_code(TEXT + strlen(TEXT) - 5);
}

static inline u8 has_end_code(void *KEY) {
  char *TEXT;
  if (KEY == NULL) {
    return 0;
  }
  for (TEXT = MessageGet((char *)KEY); *TEXT != 0; TEXT++) {
    if (TEXT[0] == '$' && TEXT[1] == 'U' && TEXT[2] == 'B' && TEXT[3] == '$' && TEXT[4] == 'H') {
      return 1;
    }
  }
  return 0;
}

#pragma opt_loop_invariants off
#pragma force_active on
// loads all files with messages, counts the names that are keys of messages, and lists them with their kind
void MessageTestInit(void) {
  char PATH[PATH_SIZE];
  Sys8033BFB8 *SYSTEM = &SYSTEM_RECORD;
  s32 i;
  s32 j;
  s32 k;

  for (i = 0; lbl_8029D910[i] != 0; i++) {
    snprintf(PATH, PATH_SIZE, "mess/%s%s", lbl_8028D1FC[(u8)SYSTEM->lang], lbl_8029D910[i]);
    ModuleLoad(PATH);
    CacheAddFlags(PATH, CACHE_FREE_AT_ONCE);
  }
  lbl_80375E28 = 0;
  for (k = 0; k < MOST_NAMES; k++) {
    if (IdGetKind((const char *)IdentGetName(k)) == ID_MESSAGE) {
      lbl_80375E28++;
    }
  }
  (*(void **(*))&lbl_80375E20) = (void **)ArenaAllocPlain(lbl_80375E28 * sizeof(char *));
  lbl_80375E24 = (u8 *)ArenaAllocPlain(lbl_80375E28);
  lbl_80375E28 = 0;
  for (j = 0; j < MOST_NAMES; j++) {
    if (IdGetKind((const char *)IdentGetName(j)) == ID_MESSAGE) {
      ((void **)lbl_80375E20)[lbl_80375E28] = IdentGetName(j);
      if (!is_scene(((void **)lbl_80375E20)[lbl_80375E28])) {
        lbl_80375E24[lbl_80375E28] = MESSAGE_PLAIN;
      } else {
        lbl_80375E24[lbl_80375E28] = MESSAGE_SCENE;
        if (ends_with_code(((void **)lbl_80375E20)[lbl_80375E28])) {
          lbl_80375E24[lbl_80375E28] = MESSAGE_SCENE_ENDS;
        } else if (has_end_code(((void **)lbl_80375E20)[lbl_80375E28])) {
          lbl_80375E24[lbl_80375E28] = MESSAGE_SCENE_ENDS_EARLY;
        }
      }
      lbl_80375E28++;
    }
  }
  lbl_80375E2C = 0;
  lbl_80375E30 = (lbl_80375E28 + (MESSAGES_PER_PAGE - 1)) / MESSAGES_PER_PAGE;
}
#pragma pop

/* tu file MessageTestMenuInit */
#pragma push
#pragma push
#pragma force_active on
// runs before main: makes the list and its three kinds of row
PORT_C_ENTRY void MessageTestMenuInit(void) {
#ifdef __MWERKS__
  lbl_80375E44[1] = MENU_VTABLE8028E500(__vt__9V8028E500);
  lbl_80375E38 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029DAC4));
  lbl_80375E3C = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029DA78));
  lbl_80375E40 = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029DA2C));
  lbl_80375E44[0] = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029D800));
  lbl_80375E44[1] = (*(u8 (*)[])&(*(u8 (*)[])&lbl_8029D9A4));
#else
  port_init_message_test_menu();
#endif
}
#pragma pop

#pragma force_active on
PORT_CTOR_ENTRY static void *const MessageTestMenuInit__ctor = (void *)MessageTestMenuInit;
#pragma pop

/* tu file MessageTestGetX */
#pragma push
#pragma force_active on
// where the list stands, and how wide it is
s32 MessageTestGetX(void) {
    return 0;
}
#pragma pop

/* tu file MessageTestGetWidth */
#pragma push
#pragma force_active on
s32 MessageTestGetWidth(void) {
    return 0x260;
}
#pragma pop

/* tu file MessageTestEndText */
#pragma push
#pragma force_active on
// the last row says "end"
char *MessageTestEndText(void) {
  return "\217I\227\271";
}
#pragma pop

/* tu file MessageTestEnd */
#pragma push
#pragma force_active on
s32 MessageTestEnd(void) {
    return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file MessageTestPageText */
#pragma push
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif
PORT_C_BEGIN
extern char lbl_8033ACC8[];
PORT_C_END

#pragma force_active on
// the row for the pages: the number of this one and of the last
char *MessageTestPageText(void) {
  sprintf(lbl_8033ACC8, "\201\251 %2d/%2d\203y\201[\203W \201\250", lbl_80375E2C + 1, lbl_80375E30);
  return lbl_8033ACC8;
}
#pragma pop

/* tu file MessageTestPressPage */
#pragma push
#pragma force_active on
s32 MessageTestPressPage(void) {
    return 0;
}
#pragma pop

/* tu file MessageTestRowText */
#pragma push
#pragma force_active on
// a row shows the key of its message
char *MessageTestRowText(struct Item8029DAC4 *ROW, MenuItemProc *ITEM) {
  s32 INDEX = ITEM->W.SOURCE_INDEX + lbl_80375E2C * MESSAGES_PER_PAGE;

  if (INDEX >= lbl_80375E28) {
    return "";
  }
  return MESSAGE_KEYS[INDEX];
}
#pragma pop

/* tu file MessageTestTurnPage */
#pragma push
#pragma force_active on
// left and right turn the page
s32 MessageTestTurnPage(void) {
    if (PLAYER_PAD->rep & PAD_ANY_LEFT) {
        lbl_80375E2C = (lbl_80375E2C + lbl_80375E30 - 1) % lbl_80375E30;
    }
    if (PLAYER_PAD->rep & PAD_ANY_RIGHT) {
        lbl_80375E2C = (lbl_80375E2C + 1) % lbl_80375E30;
    }
    return 0;
}
#pragma pop

/* tu file MessageTestPick */
#pragma push
#pragma force_active on
// a shows a scene and closes the list for it. other messages can't be shown
s32 MessageTestPick(struct Item8029DAC4 *ROW, void *MENU, MenuItemProc *ITEM) {
  s32 INDEX = lbl_80375E2C * MESSAGES_PER_PAGE;
  INDEX += ITEM->W.SOURCE_INDEX;
  lbl_80375E34 = INDEX;
  if (INDEX >= lbl_80375E28) {
    return MENU_SOUND_MISS;
  }
  return !is_scene(((void **)lbl_80375E20)[INDEX]) ? MENU_SOUND_MISS : MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file MessageTestDrawRow */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
extern char lbl_8033AC80[];
// where the text of a row ends at the latest
#define PREVIEW_LENGTH 0x46

// the first words of a message: only its japanese letters, which are two bytes each, so no codes and no line ends
static inline char *preview(char *TEXT, char *TO) {
  for (; *TEXT != 0; TEXT++) {
    if (*TEXT != '\n' && (u8)*TEXT >= 0x80) {
      *TO++ = *TEXT++;
      *TO++ = *TEXT;
      if (TO >= lbl_8033AC80 + PREVIEW_LENGTH) {
        break;
      }
    }
  }
  *TO = 0;
  return lbl_8033AC80;
}
}

#pragma force_active on
extern "C" {
// draws a row, the key and the first words: black for a plain message, white for a scene, pink for one that ends as it should
// and red for one that ends too early
void MessageTestDrawRow(struct Item8029DAC4 *ROW, MenuProc *MENU, MenuItemProc *ITEM) {
  s32 INDEX;
  u8 RED;
  u8 GREEN;
  u8 BLUE;
  char *TEXT;

  s32 FIRST = lbl_80375E2C * MESSAGES_PER_PAGE; INDEX = FIRST + ITEM->W.SOURCE_INDEX;
  if (INDEX < lbl_80375E28) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(MENU->W.X, MENU->W.Y, ((Menu8028E500 *)MENU->W.MENU)->v25() - (2.0f), (1.0f));
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
    Gfx2DStateEnd();
    switch (lbl_80375E24[INDEX]) {
    case MESSAGE_PLAIN:
      RED = 0; GREEN = 0; BLUE = 0;
      break;
    case MESSAGE_SCENE:
      RED = 0xff; GREEN = 0xff; BLUE = 0xff;
      break;
    case MESSAGE_SCENE_ENDS:
      RED = 0xff; GREEN = 0; BLUE = 0xff;
      break;
    case MESSAGE_SCENE_ENDS_EARLY:
      RED = 0xff; GREEN = 0; BLUE = 0;
      break;
    }
    Gfx2DBeginDraw(5);
    Gfx2DSetTextPosition(ITEM->W.X, ITEM->W.Y);
    TEXT = MESSAGE_KEYS[INDEX];
    Gfx2DSetText(TEXT);
    Gfx2DSetScale(0.75f);
    Gfx2DSetTopColor(RED, GREEN, BLUE, 0xff);
    Gfx2DEndDraw();
    Gfx2DBeginDraw(5);
    Gfx2DSetTextPosition(ITEM->W.X + 0xb0, ITEM->W.Y);
    if (MESSAGE_KEYS[INDEX] == NULL) {
      TEXT = "";
    } else {
      TEXT = preview(MessageGet(MESSAGE_KEYS[INDEX]), lbl_8033AC80);
    }
    Gfx2DSetText(TEXT);
    Gfx2DSetScale(0.75f);
    Gfx2DSetTopColor(RED, GREEN, BLUE, 0xff);
    Gfx2DEndDraw();
  }
}
#pragma force_active off
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029D9A4[34] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuTitleDefault, (void *)&MenuOpensWithoutCursor, (void *)&MenuDrawDefault, (void *)&MenuOpenedNop, (void *)&MenuClosedNop, (void *)&MenuPlaceItemsNop, (void *)&MenuCancel, (void *)&MenuToggleHelp, (void *)&MenuPressZNop, (void *)&MenuPressStartNop, (void *)&MenuDrawCursorDefault, (void *)&MenuMoveCursor, (void *)&MenuPassLeftRight, (void *)&MenuShowCursorOnInput, (void *)&MenuHandleButtons, (void *)&MenuGetItem, (void *)&MenuItemsXDefault, (void *)&MenuItemsYDefault, (void *)&MessageTestGetWidth, (void *)&MenuHeightDefault, (void *)&MenuRowHeightDefault, (void *)&MessageTestGetX, (void *)&MenuCascadeY, (void *)&MenuOpenTicksDefault, (void *)&MenuCloseTicksDefault, (void *)&MenuDepthDefault, (void *)&MenuOpenSoundDefault, (void *)&MenuCloseSoundDefault, (void *)&MenuCancelSoundDefault, (void *)&MenuErrorSoundDefault, (void *)&MenuSelectSoundDefault, (void *)&MenuCursorSoundDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029DA2C[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MessageTestEndText, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&MessageTestEnd, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029DA78[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MessageTestPageText, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MenuItemTextDefault, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MenuItemDrawDefault, (void *)&MessageTestPressPage, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MenuItemLeftRightNop, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_8029DAC4[19] = {(void *)0x00000000, (void *)0x00000000, (void *)&MenuItemMessageDefault, (void *)&MenuItemLabelDefault, (void *)&MenuItemHelpDefault, (void *)&MenuItemHelpMessage, (void *)&MessageTestRowText, (void *)&MenuItemIconDefault, (void *)&MenuItemStateDefault, (void *)&MenuItemStateAt, (void *)&MessageTestDrawRow, (void *)&MessageTestPick, (void *)&MenuItemPressXNop, (void *)&MenuItemPressZNop, (void *)&MessageTestTurnPage, (void *)&MenuItemIdleNop, (void *)&MenuItemEnterNop, (void *)&MenuItemLeaveNop, (void *)&MenuItemSlotDefault};
#pragma pop
