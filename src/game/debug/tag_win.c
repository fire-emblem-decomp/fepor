#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#ifndef __MWERKS__
#pragma cplusplus on
#include "game/debug/preview_controls.h"
#include "game/str_lifecycle.h"
#include "game/widget/desktop_widget.h"
#include "game/widget/list_box_record.h"
#include "game/widget/drop_box_record.h"
#include "game/debug/tag_window.h"
#include "game/widget/layout_items.h"
#endif
#include "game/proto/tool_win_create.h"
#include "game/window_and_item_vtbl.h"
#include "game/proto/tag_win.h"
#include "game/proto/debug_functions.h"
#include "game/proto/tex_db.h"
#include "game/proto/battle_scene.h"
#include "game/proto/tool_win_find.h"
#include "game/proto/battle_preview.h"
#include "game/widget/layout_items.h"
#include "game/debug/anime_control_window.h"
#include "game/debug/tag_window.h"
#include "game/debug/anime_window.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027C6E0(const char **P) {
  P[0] = "%s, %s, %d\012";
  P[1] = "ztool/";
  P[2] = "tagWin.dbx";
  P[3] = "tagWin";
  P[4] = "TagList";
  P[5] = "OkBtn";
  P[6] = "CancelBtn";
  P[7] = "string constructor: n > max_size\012";
  P[8] = "basic_string::length error.  Resizing out of range\012";
  P[9] = "Memory allocation failure";
}

/* tu file TagWinOk */
#pragma push
#include "game/strraw.h"
#ifdef __MWERKS__
void __ct__3StrFPCcRC5Alloc(StrRaw *a0, void *a1, void *a2);
#endif
#include "game/widget/list_box_record.h"
#ifdef __MWERKS__

void __dt__3StrFv(StrRaw *arg0, s32 arg1);
#endif

#ifdef PORT_GAME_SDK
int printf(const char *, ...);
#endif

static inline char *chars_of(StrRaw *TEXT) { return StrChars(TEXT); }
#pragma force_active on
// ok in the window for a motion tag, a part of the animation preview: adds the chosen tag to the motion at the frame the
// slider is on
PORT_C_ENTRY s32 TagWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    StrRaw TAG;
    StrRaw MOTION;
    StrRaw TAG_COPY;
    StrRaw MOTION_COPY;
    s32 ALLOC1;
    s32 ALLOC2;
    s32 FRAME;
    Slider800EE8FC *TIMELINE;

#ifdef __MWERKS__
    __ct__3StrFPCcRC5Alloc(&TAG, ListBoxGetSelectedText(PORT_CAST(ListBox800DDC34 *, lbl_80375BC0->TAG_LIST)), &ALLOC1);
    __ct__3StrFPCcRC5Alloc(&MOTION, ListBoxGetSelectedText(ANIME_WIN->LIST), &ALLOC2);
#else
    port_str_init(&TAG, ListBoxGetSelectedText(lbl_80375BC0->TAG_LIST));
    port_str_init(&MOTION, ListBoxGetSelectedText(ANIME_WIN->LIST));
#endif
    TIMELINE = ANIME_CONTROL->SLIDER;
    FRAME = TIMELINE->VALUE;
    ToolWinHide(lbl_80375BC0);
    printf("%s, %s, %d\012", chars_of(&TAG), chars_of(&MOTION), FRAME);
#ifdef __MWERKS__
    StrCopy((StrBytes *)&TAG_COPY, (const StrBytes *)&TAG);
    StrCopy((StrBytes *)&MOTION_COPY, (const StrBytes *)&MOTION);
#else
    port_str_init(&TAG_COPY, chars_of(&TAG));
    port_str_init(&MOTION_COPY, chars_of(&MOTION));
#endif
    PreviewAddTag(&TAG_COPY, &MOTION_COPY, FRAME);
    __dt__3StrFv(&MOTION_COPY, -1);
    __dt__3StrFv(&TAG_COPY, -1);
    PreviewWriteTags();
    __dt__3StrFv(&MOTION, -1);
    __dt__3StrFv(&TAG, -1);
    return 0;
}
#pragma pop

/* tu file TagWinInit */
#pragma push
#ifdef __MWERKS__
typedef struct Alloc {
    u8 x;
} Alloc;

extern u8 lbl_80298A78[];
#endif

#pragma force_active on
#ifdef __MWERKS__
#define MENU_TEXT_INIT(DEST, TEXT, ALLOCATOR) (*(void (*)(StrRaw *s, const char *p, Alloc *a))&__ct__3StrFPCcRC5Alloc)(DEST, TEXT, ALLOCATOR)
#define MENU_TEXT_DESTROY(DEST) (*(void (*)(StrRaw *s, s32 arg1))&__dt__3StrFv)(DEST, -1)
#else
#define MENU_TEXT_INIT(DEST, TEXT, ALLOCATOR) port_str_init(DEST, TEXT)
#define MENU_TEXT_DESTROY(DEST) port_str_destroy(DEST, -1)
#endif
// builds the window
#ifdef __MWERKS__
void *TagWinInit(void *OBJECT, void *LAYOUT, s32 X, s32 Y) {
  G80375BC0 *SCREEN = OBJECT;
    StrRaw FOLDER;
    StrRaw FILE;
    StrRaw NAME;
    StrRaw LIST_NAME;
    StrRaw OK_NAME;
    StrRaw CANCEL_NAME;
    Alloc ALLOC1;
    Alloc ALLOC3;
    Alloc ALLOC4;
    Alloc ALLOC5;
    Alloc ALLOC6;

    MENU_TEXT_INIT(&FOLDER, "ztool/", &ALLOC1);
    StrConcatChars(&FILE, &FOLDER, "tagWin.dbx");
    MENU_TEXT_INIT(&NAME, "tagWin", &ALLOC3);
    ToolWinCreate(&SCREEN->PREFIX, LAYOUT, X, Y, &FILE, &NAME);
    MENU_TEXT_DESTROY(&NAME);
    MENU_TEXT_DESTROY(&FILE);
    MENU_TEXT_DESTROY(&FOLDER);
    SCREEN->PREFIX.VT = VTABLE_ADDRESS_8028E1BC(lbl_80298A78);
    MENU_TEXT_INIT(&LIST_NAME, "TagList", &ALLOC4);
    SCREEN->TAG_LIST = ToolWinFind(&SCREEN->PREFIX, &LIST_NAME);
    MENU_TEXT_DESTROY(&LIST_NAME);
    MENU_TEXT_INIT(&OK_NAME, "OkBtn", &ALLOC5);
    SCREEN->OK = ToolWinFind(&SCREEN->PREFIX, &OK_NAME);
    MENU_TEXT_DESTROY(&OK_NAME);
    MENU_TEXT_INIT(&CANCEL_NAME, "CancelBtn", &ALLOC6);
    SCREEN->CANCEL = ToolWinFind(&SCREEN->PREFIX, &CANCEL_NAME);
    MENU_TEXT_DESTROY(&CANCEL_NAME);
    SCREEN->OK->ON_CLICK = TagWinOk;
    SCREEN->CANCEL->ON_CLICK = TagWinCancel;
    return SCREEN;
}
#else
PORT_C_ENTRY void *TagWinInit(void *OBJECT, Layout800E8D50 *LAYOUT, s32 X, s32 Y) {
  G80375BC0 *SCREEN = new (OBJECT) G80375BC0();
  StrRaw FILE, NAME;
  port_str_init(&FILE, "ztool/tagWin.dbx");
  port_str_init(&NAME, "tagWin");
  ToolWinCreate(SCREEN, LAYOUT, X, Y, &FILE, &NAME);
  port_str_destroy(&NAME, -1);
  port_str_destroy(&FILE, -1);
  SCREEN->TAG_LIST = port_preview_control<ListBox800DDC34>(SCREEN, "TagList");
  SCREEN->OK = port_preview_control<Win800E4ED4>(SCREEN, "OkBtn");
  SCREEN->CANCEL = port_preview_control<Win800E4ED4>(SCREEN, "CancelBtn");
  SCREEN->OK->ON_CLICK = TagWinOk;
  SCREEN->CANCEL->ON_CLICK = TagWinCancel;
  return SCREEN;
}
#endif
#undef MENU_TEXT_INIT
#undef MENU_TEXT_DESTROY
#pragma pop
