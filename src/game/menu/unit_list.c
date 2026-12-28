#include "m2c/m2c_prelude.h"
#include "game/port_wide.h"
#include "game/proto/unit_stats.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/proto/unit_functions.h"
#include "game/system/proc_record.h"
#include "game/system/database_tables.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/proto/skill_set_find.h"
#include "game/proto/class_get_name.h"
#include "game/proto/unit_functions_apart.h"
#ifndef __MWERKS__
#include <new>
#endif
#include "game/gfx/scroll_bar.h"
#include "game/game_new.h"
PORT_C_BEGIN
#include "game/proto/proc.h"
#include "game/proto/unit_list.h"
#include "game/proto/text_functions.h"
#include "game/proto/rect.h"
#include "game/proto/sally.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/class_get_name.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/GAnim.h"
#include "game/proto/unit_get_talk_partners.h"
#include "game/proto/GActor.h"
#include "game/proto/battle_set_up_for_status.h"
#include "game/proto/file_cache.h"
#include "game/proto/unit_status.h"
#include "game/proto/menu_frames.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/proto/auxiliary.h"
#include "game/gxcolor.h"
#include "game/model/node.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/save/system_record.h"
#include "game/menu/help_window_record.h"
#include "game/proto/help_window.h"
#include "game/map/target_list.h"
#include "game/battle/battle_record.h"
#include "game/unit/unit_lists.h"
#include "game/proto/icon_sheet.h"
#include "game/text/text_colors.h"
#include "game/unit/skill_ids.h"
#include "game/unit/unit_ids.h"
#include "game/item/item_ids.h"
#pragma push
#pragma cplusplus on
#include "game/menu/unit_list_page.h"
#pragma pop
// how far apart the pages are, the width of what is shown of one
#define PAGE_WIDTH 0x120
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the columns of the pages, the name comes first on each. on the page of the stats they are the numbers of UnitStat
#define COLUMN_NAME 0
enum StatusColumn { COLUMN_CLASS = 1, COLUMN_LEVEL, COLUMN_EXP, COLUMN_HP, COLUMN_MAX_HP };
enum WeaponColumn { COLUMN_WEAPON = 1, COLUMN_ATTACK, COLUMN_HIT, COLUMN_AVOID };
enum CombatColumn { COLUMN_CRITICAL = 1, COLUMN_CRITICAL_AVOID, COLUMN_RANGE, COLUMN_MOVE, COLUMN_BUILD, COLUMN_WEIGHT };
enum LinkColumn { COLUMN_LINK = 1, COLUMN_STATES };
enum TalkColumn { COLUMN_TALK = 1, COLUMN_TALK_SECOND };
enum AnimationColumn { COLUMN_ANIMATION = 2 };
#define COLUMN_SKILLS 1
#define COLUMN_RANK(KIND) ((KIND) + 1)

char *UnitListRankText(char *TEXT, RowDA2C *ROW, s32 COLUMN);
s32 UnitListRankSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN);
char *UnitListRankHelp(void *PAGE, s32 COLUMN);
void UnitListRankSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM);
char *UnitListCombatText(char *TEXT, RowDA2C *ROW, s32 COLUMN);
s32 UnitListCombatSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN);
char *UnitListCombatHelp(void *PAGE, s32 COLUMN);
void UnitListCombatSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM);
extern void * lbl_8029B15C[];
extern void * lbl_8029B180[];
extern void * lbl_8029B1A4[];
extern void * lbl_8029B258[];
extern void * lbl_8029B27C[];
extern void * lbl_8029B2F4[];
extern void * lbl_8029B3E0[];
extern void * lbl_8029B404[];
static void tu_pool_lbl_8027EF98(const char **P) {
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
char *UnitListStatusText(char *TEXT, RowDA2C *ROW, s32 COLUMN);
s32 UnitListStatusSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN);
char *UnitListStatusHelp(void *PAGE, s32 COLUMN);
void UnitListStatusSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM);

/* tu file UnitListOpenAuxiliary */
#pragma push
extern ProcWord lbl_8029B084[];
// the event tables in unit_list.c own these names, they sit first in the native pool
static void SEED_EVENTS(const char **P) {
  P[0] = "E_UnitListXinfo";
  P[1] = "E_UnitList";
  P[2] = "E_UnitListWithoutFade";
  P[3] = "E_SallyList";
}

#pragma force_active on
// the list of the units that join later in the chapter, a picks them
void UnitListOpenAuxiliary(void *ON_PICK, void *PARENT) {
  UnitListProc *LIST = (UnitListProc *)ProcStartBlocking(lbl_8029B084, (Proc802B0BB8 *)PARENT);
  LIST->W.ON_PICK = (s32 (*)(void *, void *))ON_PICK;
  LIST->W.KIND = UNIT_LIST_AUXILIARY;
}
#pragma pop

/* tu file UnitListOpenSally */
#pragma push
#pragma force_active on
// the list of who goes into battle
void UnitListOpenSally(void *ON_PICK, void *PARENT) {
  UnitListProc *LIST = (UnitListProc *)ProcStartBlocking(lbl_8029B084, (Proc802B0BB8 *)PARENT);
  LIST->W.ON_PICK = (s32 (*)(void *, void *))ON_PICK;
  LIST->W.KIND = UNIT_LIST_SALLY;
}
#pragma pop

/* tu file UnitListBeginAnswered */
#pragma push
void TextBandSetText(void *a, char *s);

// the line at the foot of the screen, one for the rows and one for the headings
static inline void show_caption(UnitListProc *LIST) {
  if (LIST->W.CURSOR < 0) {
    switch (LIST->W.KIND) {
    case UNIT_LIST_SALLY:
    case UNIT_LIST_AUXILIARY:
      TextBandSetText(LIST->W.CAPTION, MessageGet("MESS_LIST_SALLY2"));
      break;
    case UNIT_LIST_ANIMATION:
      TextBandSetText(LIST->W.CAPTION, MessageGet("MESS_LIST_ANIM2"));
      break;
    default:
      TextBandSetText(LIST->W.CAPTION, MessageGet("MESS_LIST_CAP2"));
      break;
    }
  } else {
    switch (LIST->W.KIND) {
    case UNIT_LIST_SALLY:
    case UNIT_LIST_AUXILIARY:
      TextBandSetText(LIST->W.CAPTION, MessageGet("MESS_LIST_SALLY1"));
      break;
    case UNIT_LIST_ANIMATION:
      TextBandSetText(LIST->W.CAPTION, MessageGet("MESS_LIST_ANIM1"));
      break;
    default:
      TextBandSetText(LIST->W.CAPTION, MessageGet("MESS_LIST_CAP1"));
      break;
    }
  }
}

#pragma force_active on
// the question whether to begin was answered. 0x81 is yes, which closes the list too
void UnitListBeginAnswered(UnitListProc *LIST) {
  if (lbl_802F99A8.MODE == 0x81) {
    ProcGoto(PROC_OF(LIST), UNIT_LIST_CLOSE);
  }
  show_caption(LIST);
}
#pragma pop

/* tu file UnitListOpenBases */
#pragma push
extern ProcWord lbl_8029AFA0[];

#pragma force_active on
// the list in the base
void UnitListOpenBases(void *PARENT, void *ARG1) {
  UnitListProc *LIST = (UnitListProc *)ProcStartBlocking(lbl_8029AFA0, (Proc802B0BB8 *)PARENT);
  LIST->W.ON_PICK = NULL;
  LIST->W.KIND = UNIT_LIST_BASES;
}
#pragma pop

/* tu file UnitListOpenAnimation */
#pragma push
extern ProcWord lbl_8029AEB0[];

#pragma force_active on
// the list of the options screen, where a turns a unit's battle animation on and off
void UnitListOpenAnimation(sptr PARENT) {
  extern s32 UnitListToggleAnimation(void *LIST, u8 *UNIT);
  UnitListProc *LIST = (UnitListProc *)ProcStartBlocking(lbl_8029AEB0, (Proc802B0BB8 *)PARENT);
  LIST->W.FACTION = FACTION_PLAYER;
  LIST->W.ON_PICK = (s32 (*)(void *, void *))UnitListToggleAnimation;
  LIST->W.KIND = UNIT_LIST_ANIMATION;
}
#pragma pop

/* tu file UnitListToggleAnimation */
#pragma push
#pragma force_active on
// turns the battle animation of a unit on or off
s32 UnitListToggleAnimation(void *LIST, u8 *UNIT) { ((Unit802BB9C4 *)UNIT)->FLAGS ^= UNIT_NO_ANIMATION; return 1; }
#pragma pop

/* tu file UnitListOpenArmy */
#pragma push
#pragma force_active on
// the list of an army, opened on the map
void UnitListOpenArmy(s32 FACTION, void *PARENT) {
  UnitListProc *LIST = (UnitListProc *)ProcStartBlocking(lbl_8029AEB0, (Proc802B0BB8 *)PARENT);
  LIST->W.FACTION = FACTION;
  LIST->W.ON_PICK = NULL;
  LIST->W.KIND = UNIT_LIST_ARMY;
}
#pragma pop

/* tu file UnitListOpenStatus */
#pragma push
extern ProcWord lbl_8029AE88[];

#pragma force_active on
// opens the status screen over the list
void UnitListOpenStatus(Proc802B0BB8 *LIST) {
  ProcStartBlocking(lbl_8029AE88, LIST);
}
#pragma pop

/* tu file UnitListStatusClosed */
#pragma push
void ListBarSetPosition(void *BAR, s32 POSITION);

void *AutoCall(void (*DRAW)(UnitListProc *), UnitListProc *PARENT);

// scrolls until the cursor's row is one of the nine shown, and neither the first nor the last of them unless the list ends
// there
static inline void scroll_to_cursor(UnitListProc *LIST) {
    s32 ROW;
    s32 LINE;
    LINE = (ROW = LIST->W.CURSOR) - LIST->W.SCROLL / 32;
    if (LINE < 1 || LINE >= 8) {
        if (ROW == 0) {
            LIST->W.SCROLL = 0;
        } else if (ROW == LIST->W.COUNT - 1) {
            LIST->W.SCROLL = (LIST->W.COUNT - 9) * 32;
        } else if (LINE <= 0) {
            LIST->W.SCROLL = (ROW - 1) * 32;
        } else {
            LIST->W.SCROLL = (ROW - 7) * 32;
        }
    }
}

#pragma force_active on
// back from the status screen, where the player may have gone on to another unit. the cursor follows, and the list is drawn
// again
void UnitListStatusClosed(Proc802B0BB8 *STATUS) {
  extern void UnitListDraw(u8 *LIST);
    s8 INDEX;
    RowDA2C *ROW;
    uptr SHOWN;
    s32 i;
    UnitListProc *LIST;

    INDEX = 0;
    LIST = (UnitListProc *)STATUS->PARENT;
    SHOWN = (uptr)lbl_8033A708.STATUS_UNIT;
    ROW = LIST->W.ROWS;
    for (i = 0; i < LIST->W.COUNT; i++) {
        if ((uptr)ROW->UNIT == SHOWN) {
            LIST->W.CURSOR = INDEX;
            break;
        }
        INDEX++;
        ROW++;
    }
    scroll_to_cursor(LIST);
    ListBarSetPosition(LIST->W.SCROLLBAR, LIST->W.SCROLL);
    if (LIST->W.CURSOR < 0) {
        LIST->W.CURSOR_X = LIST->W.PAGES[LIST->W.PAGE]->CURSOR_X[LIST->W.COLUMN];
        LIST->W.CURSOR_Y = 0x42;
        LIST->W.CURSOR_WIDTH = 0;
        LIST->W.CURSOR_HEIGHT = 0;
    } else {
        LIST->W.CURSOR_X = 0x28;
        LIST->W.CURSOR_Y = (LIST->W.CURSOR * 32 + 0x60) - LIST->W.SCROLL;
        LIST->W.CURSOR_WIDTH = 0x1B8;
        LIST->W.CURSOR_HEIGHT = 0x16;
    }
    RectOpen((sptr)("RID_UNITLIST"), LIST);
    LIST->W.DRAW_PROC = (Proc802B0BB8 *)AutoCall((*(void (*)(UnitListProc *LIST))&UnitListDraw), LIST);
}
#pragma pop

/* tu file UnitListStatusOpened */
#pragma push
#pragma force_active on
// opens the status screen for the unit in the cursor's row. the list isn't drawn meanwhile
void UnitListStatusOpened(Proc802B0BB8 *STATUS) {
  UnitListProc *LIST = PROC_VIEW_OF(UnitListProc, STATUS->PARENT);
  void *UNIT;
  ProcEnd(LIST->W.DRAW_PROC);
  RectKill("RID_UNITLIST");
  LIST->W.DRAW_PROC = NULL;
  UNIT = LIST->W.ROWS[LIST->W.CURSOR].UNIT;
  switch (LIST->W.KIND) {
  case UNIT_LIST_ARMY:
  case UNIT_LIST_ANIMATION:
    UnitStatusOpen(UNIT, LIST, 0);
    break;
  case UNIT_LIST_SALLY:
  case UNIT_LIST_AUXILIARY:
  case UNIT_LIST_BASES:
    UnitStatusOpen(UNIT, LIST, 0x1000000);
    break;
  }
}
#pragma pop

/* tu file UnitListClose */
#pragma push
// the picture with the titles and headings of the pages
static inline char *archive_file(void) {
  switch (SYSTEM_RECORD.lang) {
  case 0: return "window/butai.cmp";
  case 2: return "window/butai_ge.cmp";
  case 3: return "window/butai_fr.cmp";
  case 4: return "window/butai_sp.cmp";
  case 5: return "window/butai_it.cmp";
  case 1:
  default: return "window/butai_en.cmp";
  }
}
PORT_C_END
#pragma cplusplus on

#ifdef __MWERKS__
struct ScrollBarClass {
    u8 pad[0x2C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(s32 DELETES);
};
#endif

extern "C" {
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif
void *TextBandDestroy(void *CAPTION, s16 DELETES);
void *SideArrowDestroy(void *ARROW, s16 DELETES);
void ModuleRelease(void *LAYOUT);

#pragma push
#pragma force_active on
// the list closes. the unit, the page and the sort are kept for the next time
void UnitListClose(UnitListProc *LIST) {
    s32 i;
    s32 SORT;
    Glb8033A708 *STATE;

    if (LIST->W.CURSOR < 0) {
        lbl_8033A708.LIST_UNIT = 0;
    } else {
        lbl_8033A708.LIST_UNIT = LIST->W.ROWS[LIST->W.CURSOR].UNIT;
    }
    STATE = &lbl_8033A708;
    STATE->LIST_PAGE = LIST->W.PAGE;
    SORT = LIST->W.SORT;
    if (LIST->W.SORT_ORDER < 0) {
        SORT |= 0x80;
    }
    STATE->LIST_SORT = SORT;
    for (i = 0; i < LIST->W.PAGE_COUNT; i++) {
        __dl__FPv(LIST->W.PAGES[i]);
    }
    ArenaFreeTagged(LIST->W.PAGES);
    if (LIST->W.COUNT != 0) {
        s32 j;
        for (j = 0; j < LIST->W.COUNT; j++) {
            ActorDelete(LIST->W.ROWS[j].MODEL);
        }
        ArenaFreeTagged(LIST->W.ROWS);
    }
    TextBandDestroy(LIST->W.CAPTION, 1);
#ifdef __MWERKS__
    if (((ScrollBarClass *)LIST->W.SCROLLBAR) != NULL) {
        ((ScrollBarClass *)LIST->W.SCROLLBAR)->v6(1);
    }
#else
    port_scrollbar_delete((TutorialScrollBar *)LIST->W.SCROLLBAR);
#endif
    SideArrowDestroy(LIST->W.LEFT_ARROW, 1);
    SideArrowDestroy(LIST->W.RIGHT_ARROW, 1);
    ProcEnd(LIST->W.DRAW_PROC);
    RectKill("RID_UNITLIST");
    ModuleRelease(LIST->W.LAYOUT);
    TexturesRelease(LIST->W.IMAGE);
    CacheReleasePath(archive_file());
}
#pragma pop
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file UnitListToRows */
#pragma push
#pragma force_active on
// the cursor goes from the headings to the first row
void UnitListToRows(UnitListProc *LIST) {
  LIST->W.CURSOR = 0;
  show_caption(LIST);
}
#pragma pop

/* tu file UnitListHeadingInput */
/* tu file UnitListPageHelp */
/* tu file UnitListToHeadings */
/* tu file UnitListRowInput */
/* tu file UnitListPageRight */
/* tu file UnitListPageLeft */
/* tu file UnitListScrollUp */
/* tu file UnitListScrollDown */
/* tu file UnitListInit */
/* tu file UnitListWaitPicture */
/* tu file UnitListDrawPage */
/* tu file UnitListPageDrawCell */
/* tu file UnitListPageText */
/* tu file UnitListPageDrawHeadings */
/* tu file UnitListDraw */
/* tu file UnitListPageSortMark */
/* tu file UnitListDrawNames */
/* tu file UnitListDrawTitle */
/* tu file UnitListPageDrawTitle */
/* tu file UnitListDrawModels */
/* tu file UnitListClearDepth */
/* tu file UnitListDrawCursor */
/* tu file UnitListSort */
/* tu file UnitListPageSortKey */
/* tu file UnitListClipDepthClear */
/* tu file UnitListClipOutlines */
/* tu file UnitListClipHeadings */
/* tu file UnitListClipRows */
/* tu file UnitListClipCells */
/* tu file UnitListSkillDrawCell */
/* tu file UnitListSkillSortKey */
/* tu file UnitListSkillHelp */
/* tu file UnitListSkillSortMark */
/* tu file UnitListTalkText */
/* tu file UnitListTalkSortKey */
/* tu file UnitListTalkHelp */
/* tu file UnitListTalkSortMark */
/* tu file UnitListTalkDrawCell */
#pragma push
// the unit list cursor's first place and its size
PORT_SECTION(".sdata2") const s16 lbl_80378878[2] = {0x28, 0};
#define lbl_80378878 (*(const Pt (*))&lbl_80378878)
PORT_SECTION(".sdata2") const s16 lbl_8037887C[2] = {0x1B8, 0x16};
#define lbl_8037887C (*(const Pt (*))&lbl_8037887C)
// the numbers of this file, each named by its value
static const u32 lbl_80378880__raw = 0x42800000;
#define K_64 (*(const f32 *)&lbl_80378880__raw)
static const u32 lbl_80378884__raw = 0x41800000;
#define K_16 (*(const f32 *)&lbl_80378884__raw)
static const u32 lbl_80378898__raw = 0x43960000;
#define K_300 (*(const f32 *)&lbl_80378898__raw)
static const u32 lbl_8037889C__raw = 0x43780000;
#define K_248 (*(const f32 *)&lbl_8037889C__raw)
static const u32 lbl_803788A0__raw = 0x42840000;
#define K_66 (*(const f32 *)&lbl_803788A0__raw)
static const u32 lbl_803788A4__raw = 0x3F800000;
#define K_1 (*(const f32 *)&lbl_803788A4__raw)
static const u32 lbl_803788A8__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_803788A8__raw)
static const u32 lbl_803788AC__raw = 0x43900000;
#define K_288 (*(const f32 *)&lbl_803788AC__raw)
static const u32 lbl_803788B0__raw = 0x41C00000;
#define K_24 (*(const f32 *)&lbl_803788B0__raw)
static const u32 lbl_803788B4__raw = 0x43C70000;
#define K_398 (*(const f32 *)&lbl_803788B4__raw)
static const u32 lbl_803788B8__raw = 0x42080000;
#define K_34 (*(const f32 *)&lbl_803788B8__raw)
static const u32 lbl_803788BC__raw = 0x42E00000;
#define K_112 (*(const f32 *)&lbl_803788BC__raw)
static const u32 lbl_803788C0__raw = 0x42B00000;
#define K_88 (*(const f32 *)&lbl_803788C0__raw)
static const u32 lbl_803788C4__raw = 0x439B0000;
#define K_310 (*(const f32 *)&lbl_803788C4__raw)
static const u32 lbl_803788C8__raw = 0x43100000;
#define K_144 (*(const f32 *)&lbl_803788C8__raw)
static const u32 lbl_803788CC__raw = 0x43800000;
#define K_256 (*(const f32 *)&lbl_803788CC__raw)
static const u32 lbl_803788D0__raw = 0x43880000;
#define K_272 (*(const f32 *)&lbl_803788D0__raw)
static const u32 lbl_803788D4__raw = 0x44000000;
#define K_512 (*(const f32 *)&lbl_803788D4__raw)
static const u32 lbl_803788D8__raw = 0x42040000;
#define K_33 (*(const f32 *)&lbl_803788D8__raw)
static const u32 lbl_803788DC__raw = 0x40800000;
#define K_4 (*(const f32 *)&lbl_803788DC__raw)
static const u32 lbl_803788E0__raw = 0x40000000;
#define K_2 (*(const f32 *)&lbl_803788E0__raw)
static const u32 lbl_803788E4__raw = 0x43E60000;
#define K_460 (*(const f32 *)&lbl_803788E4__raw)
static const u32 lbl_803788E8__raw = 0x41000000;
#define K_8 (*(const f32 *)&lbl_803788E8__raw)
static const u32 lbl_803788EC__raw = 0x43FA0000;
#define K_500 (*(const f32 *)&lbl_803788EC__raw)
static const u32 lbl_803788F0__raw = 0x43980000;
#define K_304 (*(const f32 *)&lbl_803788F0__raw)
static const u32 lbl_803788F4__raw = 0x42600000;
#define K_56 (*(const f32 *)&lbl_803788F4__raw)
static const u32 lbl_803788F8__raw = 0xBDCCCCCD;
#define K_MINUS_0_1 (*(const f32 *)&lbl_803788F8__raw)
static const u32 lbl_803788FC__raw = 0x41E00000;
#define K_28 (*(const f32 *)&lbl_803788FC__raw)
static const u32 lbl_80378900__raw = 0x41A00000;
#define K_20 (*(const f32 *)&lbl_80378900__raw)
static const u32 lbl_80378904__raw = 0x43580000;
#define K_216 (*(const f32 *)&lbl_80378904__raw)
static const u32 lbl_80378908__raw = 0x42400000;
#define K_48 (*(const f32 *)&lbl_80378908__raw)
static const u32 lbl_8037890C__raw = 0x43400000;
#define K_192 (*(const f32 *)&lbl_8037890C__raw)
static const u32 lbl_80378910__raw = 0x42000000;
#define K_32 (*(const f32 *)&lbl_80378910__raw)
static const u32 lbl_80378914__raw = 0x40490FDB;
#define K_PI (*(const f32 *)&lbl_80378914__raw)
static const u32 lbl_80378918__raw = 0x3F060A92;
#define K_PI_6 (*(const f32 *)&lbl_80378918__raw)
static const u32 lbl_8037891C__raw = 0x40200000;
#define K_2_5 (*(const f32 *)&lbl_8037891C__raw)
static const u32 lbl_80378920__raw = 0x43490000;
#define K_201 (*(const f32 *)&lbl_80378920__raw)
static const u32 lbl_80378924__raw = 0x43480000;
#define K_200 (*(const f32 *)&lbl_80378924__raw)
static const u32 lbl_80378928__raw = 0x3EA8F5C3;
#define K_0_33 (*(const f32 *)&lbl_80378928__raw)
static const u32 lbl_8037892C__raw = 0x3F2B851F;
#define K_0_67 (*(const f32 *)&lbl_8037892C__raw)
static const u32 lbl_80378930__raw = 0x42480000;
#define K_50 (*(const f32 *)&lbl_80378930__raw)

/* tu file UnitListHeadingInput */
#pragma push
#include "game/system/pad_record.h"
f32 EaseOut(s32, f32, f32, f32, f32);

// a page takes sixteen ticks to slide in from the side. true while there is one to go to
static inline u8 slide_left(UnitListProc *LIST) {
  if (LIST->W.PAGE_TICK == 0) {
    if (LIST->W.PAGE == 0) return 0;
    LIST->W.PAGE--;
    if (LIST->W.CURSOR < 0) {
      LIST->W.COLUMN = LIST->W.PAGES[LIST->W.PAGE]->HEADINGS - 1;
    } else {
      LIST->W.COLUMN = 0;
    }
  }
  LIST->W.PAGE_TICK++;
  LIST->W.PAGE_X = EaseOut(2, (LIST->W.PAGE + 1) * PAGE_WIDTH, LIST->W.PAGE * PAGE_WIDTH, K_16, LIST->W.PAGE_TICK);
  if (LIST->W.PAGE_TICK == 0x10) {
    LIST->W.PAGE_TICK = 0;
    if (LIST->W.CURSOR < 0) {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_HEADINGS);
    } else {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_ROWS);
    }
  }
  return 1;
}

static inline u8 slide_right(UnitListProc *LIST) {
  if (LIST->W.PAGE_TICK == 0) {
    if (LIST->W.PAGE == LIST->W.PAGE_COUNT - 1) return 0;
    LIST->W.PAGE++;
    LIST->W.COLUMN = 0;
  }
  LIST->W.PAGE_TICK++;
  LIST->W.PAGE_X = EaseOut(2, (LIST->W.PAGE - 1) * PAGE_WIDTH, LIST->W.PAGE * PAGE_WIDTH, K_16, LIST->W.PAGE_TICK);
  if (LIST->W.PAGE_TICK == 0x10) {
    LIST->W.PAGE_TICK = 0;
    if (LIST->W.CURSOR < 0) {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_HEADINGS);
    } else {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_ROWS);
    }
  }
  return 1;
}
PORT_C_END
#pragma cplusplus on

extern "C" {
void SideArrowPress(void *ARROW);

static inline void move_help(Help8033AD68 *HELP, sptr TEXT, s16 X) {
  HelpGoToText(HELP, (u8 *)TEXT, X, K_64);
}

static inline void show_help(Help8033AD68 *HELP, UnitListProc *LIST, sptr TEXT, s16 X) {
  HelpOpenText(HELP, PROC_OF(LIST), (u8 *)TEXT, X, K_64);
}

// an open help window goes on to the heading the cursor is on now
static inline void follow_with_help(UnitListProc *LIST) {
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    DrawerDA2C *PAGE = LIST->W.PAGES[LIST->W.PAGE];
    move_help(&lbl_8033AD68, PAGE->v2(LIST->W.COLUMN), PAGE->CURSOR_X[LIST->W.COLUMN]);
  }
}
}

// keeps the load of the entry count in its own statement
#pragma opt_propagation off
#pragma force_active on
extern "C" {
// the buttons while the cursor is in the headings. y opens the help, a sorts by the heading and turns the order around when
// the rows are sorted by it already
void UnitListHeadingInput(UnitListProc *LIST) {
  Pad802F9918 *CONTROLLER = PLAYER_PAD;
  u32 PRESSED = CONTROLLER->held & (CONTROLLER->prev ^ CONTROLLER->held);
  u32 REPEATED = CONTROLLER->trig;

  if (PRESSED & PAD_KEY_Y) {
    if (!(u8)HelpIsOpen(&lbl_8033AD68)) {
      DrawerDA2C *PAGE = LIST->W.PAGES[LIST->W.PAGE];
      show_help(&lbl_8033AD68, LIST, PAGE->v2(LIST->W.COLUMN), PAGE->CURSOR_X[LIST->W.COLUMN]);
      lbl_8033AD68.FLAGS |= lbl_803770D4;
    } else {
      HelpClose(&lbl_8033AD68);
    }
  }
  if (REPEATED & PAD_ANY_DOWN) {
    ProcWake(PROC_OF(LIST));
    SFXPlay("SFX_SYS_UNIT_WINDOW_UNIT_SELECT1", 100);
    HelpClose(&lbl_8033AD68);
  } else if (REPEATED & PAD_ANY_LEFT) {
    if (LIST->W.COLUMN == 0) {
      if (slide_left(LIST)) {
        SFXPlay("SFX_SYS_UNIT_WINDOW_SELECT1", 100);
        SideArrowPress(LIST->W.LEFT_ARROW);
        ProcGoto(PROC_OF(LIST), UNIT_LIST_PAGE_LEFT);
      }
    } else {
      LIST->W.COLUMN--;
      SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100);
    }
    follow_with_help(LIST);
  } else if (REPEATED & PAD_ANY_RIGHT) {
    s32 HEADINGS;
    HEADINGS = LIST->W.PAGES[LIST->W.PAGE]->HEADINGS;
    if (LIST->W.COLUMN == HEADINGS - 1) {
      if (slide_right(LIST)) {
        SFXPlay("SFX_SYS_UNIT_WINDOW_SELECT1", 100);
        SideArrowPress(LIST->W.RIGHT_ARROW);
        ProcGoto(PROC_OF(LIST), UNIT_LIST_PAGE_RIGHT);
      }
    } else {
      LIST->W.COLUMN++;
      SFXPlay("SFX_SYS_CURSOR_WINDOW_MOVE2", 100);
    }
    follow_with_help(LIST);
  } else if (PRESSED & PAD_KEY_A) {
    s32 SORT = LIST->W.PAGE * 10 + LIST->W.COLUMN;
    if (LIST->W.SORT == SORT) {
      LIST->W.SORT_ORDER *= -1;
    } else {
      LIST->W.SORT = SORT;
      LIST->W.SORT_ORDER = 1;
    }
    UnitListSort(LIST);
    SFXPlay("SFX_SYS_UNIT_WINDOW_SORT_SELECT1", 100);
  } else if (PRESSED & PAD_KEY_B) {
    if ((u8)HelpIsOpen(&lbl_8033AD68)) {
      HelpClose(&lbl_8033AD68);
    } else {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_CLOSE);
    }
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file UnitListPageHelp */
#pragma push
#pragma force_active on
// a page without help texts
s32 UnitListPageHelp(void) {
    return 0;
}
#pragma pop

/* tu file UnitListToHeadings */
#pragma push
#pragma force_active on
// the cursor goes up into the headings
void UnitListToHeadings(UnitListProc *LIST) {
  LIST->W.CURSOR = -1;
  show_caption(LIST);
}
#pragma pop

/* tu file UnitListRowInput */
#pragma push
#pragma force_active on
// the buttons while the cursor is in the rows. x scrolls twice as fast
void UnitListRowInput(UnitListProc *LIST) {
  Pad802F9918 *CONTROLLER = PLAYER_PAD;
  u32 PRESSED = CONTROLLER->held & (CONTROLLER->prev ^ CONTROLLER->held);
  u32 REPEATED = CONTROLLER->trig;

  if (CONTROLLER->held & PAD_KEY_X) {
    LIST->W.SCROLL_STEP = 0x10;
    REPEATED = PLAYER_PAD->rep;
  } else {
    LIST->W.SCROLL_STEP = 8;
  }
  if (PRESSED & PAD_KEY_START) {
    // asks whether to begin with the units picked so far
    if (LIST->W.KIND == UNIT_LIST_SALLY) {
      SallyAskBeginFromList(PROC_OF(LIST));
      TextBandSetText(LIST->W.CAPTION, MessageGet("MESS_LIST_SALLY3"));
      ProcGoto(PROC_OF(LIST), UNIT_LIST_BEGIN);
    } else if (LIST->W.KIND == UNIT_LIST_AUXILIARY) {
      AuxiliaryAskBegin(PROC_OF(LIST));
      TextBandSetText(LIST->W.CAPTION, MessageGet("MESS_LIST_SALLY3"));
      ProcGoto(PROC_OF(LIST), UNIT_LIST_BEGIN);
    }
  } else if (PRESSED & PAD_KEY_Y) {
    ProcGoto(PROC_OF(LIST), UNIT_LIST_STATUS);
  } else if (REPEATED & PAD_ANY_LEFT) {
    if (slide_left(LIST)) {
      SFXPlay("SFX_SYS_UNIT_WINDOW_SELECT1", 100);
      SideArrowPress(LIST->W.LEFT_ARROW);
      ProcGoto(PROC_OF(LIST), UNIT_LIST_PAGE_LEFT);
    }
  } else if (REPEATED & PAD_ANY_RIGHT) {
    if (slide_right(LIST)) {
      SFXPlay("SFX_SYS_UNIT_WINDOW_SELECT1", 100);
      SideArrowPress(LIST->W.RIGHT_ARROW);
      ProcGoto(PROC_OF(LIST), UNIT_LIST_PAGE_RIGHT);
    }
  } else if (REPEATED & PAD_ANY_UP) {
    // from the first row up into the headings, but only with a new press
    if (LIST->W.CURSOR == 0) {
      if (PRESSED & PAD_ANY_UP) {
        ProcGoto(PROC_OF(LIST), UNIT_LIST_HEADINGS);
        SFXPlay("SFX_SYS_UNIT_WINDOW_UNIT_SELECT1", 100);
      }
    } else {
      LIST->W.CURSOR--;
      SFXPlay("SFX_SYS_UNIT_WINDOW_UNIT_SELECT1", 100);
      if (LIST->W.CURSOR != 0 && LIST->W.CURSOR - LIST->W.SCROLL / 32 == 0) {
        LIST->W.SCROLL -= LIST->W.SCROLL_STEP;
        ListBarSetPosition(LIST->W.SCROLLBAR, LIST->W.SCROLL);
        ProcGoto(PROC_OF(LIST), UNIT_LIST_SCROLL_UP);
      }
    }
  } else if (REPEATED & PAD_ANY_DOWN) {
    // from the last row to the first
    if (LIST->W.CURSOR == LIST->W.COUNT - 1) {
      if (PRESSED & PAD_ANY_DOWN) {
        LIST->W.CURSOR = 0;
        LIST->W.SCROLL = 0;
        ListBarSetPosition(LIST->W.SCROLLBAR, LIST->W.SCROLL);
        SFXPlay("SFX_SYS_UNIT_WINDOW_UNIT_SELECT1", 100);
      }
    } else {
      LIST->W.CURSOR++;
      SFXPlay("SFX_SYS_UNIT_WINDOW_UNIT_SELECT1", 100);
      if (LIST->W.CURSOR != LIST->W.COUNT - 1 && LIST->W.CURSOR - LIST->W.SCROLL / 32 == 8) {
        LIST->W.SCROLL += LIST->W.SCROLL_STEP;
        ListBarSetPosition(LIST->W.SCROLLBAR, LIST->W.SCROLL);
        ProcGoto(PROC_OF(LIST), UNIT_LIST_SCROLL_DOWN);
      }
    }
  } else if (PRESSED & PAD_KEY_B) {
    SFXPlay("SFX_SYS_CANCEL1", 100);
    ProcGoto(PROC_OF(LIST), UNIT_LIST_CLOSE);
  } else if (PRESSED & PAD_KEY_A) {
    void *UNIT = LIST->W.ROWS[LIST->W.CURSOR].UNIT;
    if (LIST->W.ON_PICK) {
      if ((u8)LIST->W.ON_PICK(LIST, UNIT)) {
        SFXPlay("SFX_SYS_SELECT1", 100);
      } else {
        SFXPlay("SFX_SYS_MISS1", 100);
      }
    } else {
      // the map cursor goes to the unit
      UnitPutCursorOn(UNIT, 1);
      ProcGoto(PROC_OF(LIST), UNIT_LIST_CLOSE);
    }
  }
}
#pragma pop

/* tu file UnitListPageRight */
#pragma push
#pragma force_active on
// slide_right once more, for the ticks after the first
s32 UnitListPageRight(UnitListProc *LIST) {
  if (LIST->W.PAGE_TICK == 0) {
    if (LIST->W.PAGE == LIST->W.PAGE_COUNT - 1) {
      return 0;
    }
    LIST->W.PAGE++;
    LIST->W.COLUMN = 0;
  }
  LIST->W.PAGE_TICK++;
  LIST->W.PAGE_X = EaseOut(2, (LIST->W.PAGE - 1) * PAGE_WIDTH, LIST->W.PAGE * PAGE_WIDTH, K_16, LIST->W.PAGE_TICK);
  if (LIST->W.PAGE_TICK == 0x10) {
    LIST->W.PAGE_TICK = 0;
    if (LIST->W.CURSOR < 0) {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_HEADINGS);
    } else {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_ROWS);
    }
  }
  return 1;
}
#pragma pop

/* tu file UnitListPageLeft */
#pragma push
#pragma force_active on
// slide_left once more
s32 UnitListPageLeft(UnitListProc *LIST) {
  if (LIST->W.PAGE_TICK == 0) {
    if (LIST->W.PAGE == 0) {
      return 0;
    }
    LIST->W.PAGE--;
    if (LIST->W.CURSOR < 0) {
      LIST->W.COLUMN = LIST->W.PAGES[LIST->W.PAGE]->HEADINGS - 1;
    } else {
      LIST->W.COLUMN = 0;
    }
  }
  LIST->W.PAGE_TICK++;
  LIST->W.PAGE_X = EaseOut(2, (LIST->W.PAGE + 1) * PAGE_WIDTH, LIST->W.PAGE * PAGE_WIDTH, K_16, LIST->W.PAGE_TICK);
  if (LIST->W.PAGE_TICK == 0x10) {
    LIST->W.PAGE_TICK = 0;
    if (LIST->W.CURSOR < 0) {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_HEADINGS);
    } else {
      ProcGoto(PROC_OF(LIST), UNIT_LIST_ROWS);
    }
  }
  return 1;
}
#pragma pop

/* tu file UnitListScrollUp */
#pragma push
#pragma force_active on
// scrolls on until a row is at the top again
void UnitListScrollUp(UnitListProc *LIST) {
  LIST->W.SCROLL -= LIST->W.SCROLL_STEP;
  ListBarSetPosition(LIST->W.SCROLLBAR, LIST->W.SCROLL);
  if (LIST->W.SCROLL % 32 == 0) {
    ProcWake(PROC_OF(LIST));
  }
}
#pragma pop

/* tu file UnitListScrollDown */
#pragma push
#pragma force_active on
void UnitListScrollDown(UnitListProc *LIST) {
  LIST->W.SCROLL += LIST->W.SCROLL_STEP;
  ListBarSetPosition(LIST->W.SCROLLBAR, LIST->W.SCROLL);
  if (LIST->W.SCROLL % 32 == 0) {
    ProcWake(PROC_OF(LIST));
  }
}
#pragma pop

/* tu file UnitListInit */
#pragma push
#pragma use_lmw_stmw on

#ifdef __MWERKS__
// a page while it is made, with the table of its class as a member
typedef struct {
  char TEXT[0x20];
  u8 COLUMNS;
  u8 HEADINGS;
  u8 PAGE;
  s16 COLUMN_X[10];
  s16 CURSOR_X[10];
  void *TABLE;
} NewPage;
#else
typedef DrawerDA2C NewPage;

static NewPage *new_page(void) {
  void *STORAGE = __nw__FUl(sizeof(NewPage));
  return STORAGE == NULL ? NULL : ::new (STORAGE) NewPage;
}
#endif

typedef struct {
  s16 x;
  s16 y;
} Pt;

void *ModuleLoad(char *FILE_NAME);

u8 ItemGetMaxRange(ItemRec *WEAPON);
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void *SideArrowConstruct(void *ARROW, s32 DIRECTION);
#else
PORT_C_ENTRY Arrow80057BE4 *SideArrowConstruct(Arrow80057BE4 *ARROW, s32 DIRECTION);
#endif
void SideArrowSetPlace(void *ARROW, s32 X, s32 Y);
void *ListBarConstruct(void *BAR);
void ListBarSetPlace(void *BAR, s32 X, s32 Y, s32 HEIGHT);
void ListBarSetTotal(void *BAR, s32 TOTAL);
void ListBarSetVisible(void *BAR, s32 VISIBLE);
void ListBarSetDepth(void *BAR, f32 Z);
#ifdef __MWERKS__
void ListBarSetArrows(void *BAR, s32 ENABLED);
void *TextBandConstruct(void *CAPTION);
#endif
#include "game/gfx/caption_band.h"

extern void * lbl_8029B318[];
extern void * lbl_8029B3BC[];

static inline char *image_file(void) {
  switch (SYSTEM_RECORD.lang) {
  case 0: return "window/butai.tpl";
  case 2: return "window/butai_ge.tpl";
  case 3: return "window/butai_fr.tpl";
  case 4: return "window/butai_sp.tpl";
  case 5: return "window/butai_it.tpl";
  case 1:
  default: return "window/butai_en.tpl";
  }
}

static inline char *layout_file(void) {
  switch (SYSTEM_RECORD.lang) {
  case 0: return "window/RectUnitList.bin";
  case 2: return "window/RectUnitList_ge.bin";
  case 3: return "window/RectUnitList_fr.bin";
  case 4: return "window/RectUnitList_sp.bin";
  case 5: return "window/RectUnitList_it.bin";
  case 1:
  default: return "window/RectUnitList_en.bin";
  }
}

// a row with the unit and a second copy of its map model, which stands at the left of the row. a macro, because COPY has to be a
// local of the block it is used in
#ifdef __MWERKS__
#define ADD_ROW(ROW, ADDED, COPY) do { \
  (ROW)->UNIT = (ADDED); \
  COPY = (ROW)->MODEL = GActorCreate(); \
  COPY->parent = (GNode *)&(ADDED)->SPR; \
  COPY->ANIMATION = AnimLoad(UnitGetAnimPath((ADDED), 0)); \
  COPY->flags |= 0x50028400; \
  ActorPrepare((Obj__34_8005EB40 *)COPY); \
  (ROW)++; \
} while (0)
#else
static inline void add_row(RowDA2C *ROW, Unit802BB9C4 *UNIT) {
  ROW->UNIT = UNIT;
  GNode *NODE = ROW->MODEL = GActorCreate();
  NODE->parent = &UNIT->SPR.NODE;
  NODE->ANIMATION = AnimLoad(UnitGetAnimPath(UNIT, 0));
  NODE->flags |= 0x50028400;
  port_gnode_prepare(NODE);
}
#define ADD_ROW(ROW, ADDED, COPY) add_row((ROW)++, (ADDED))
#endif

// the cursor stands at the start of each column, unless a page changes that
static inline void place_cursors(NewPage *PAGE) {
  s32 i;
  PAGE->HEADINGS = PAGE->COLUMNS;
  for (i = 0; i < PAGE->HEADINGS; i++) {
    PAGE->CURSOR_X[i] = PAGE->COLUMN_X[i];
  }
}

// the row of the unit the cursor was on the last time, -1 if it isn't in this list
static inline s32 row_of_last_unit(UnitListProc *LIST) {
  s32 i;
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_8033A708.LIST_UNIT;
  if (UNIT == NULL) return -1;
  for (i = 0; i < LIST->W.COUNT; i++) {
    if (LIST->W.ROWS[i].UNIT == UNIT) return i;
  }
  return -1;
}

static inline void set_page_table(NewPage *PAGE, void *TABLE) {
#ifdef __MWERKS__
  PAGE->TABLE = lbl_8029B404;
  PAGE->TABLE = TABLE;
#endif
}

static inline NewPage *animation_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B3E0);
    PAGE->PAGE = PAGE_ANIMATION;
    PAGE->COLUMNS = 3;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0xF8;
    PAGE->COLUMN_X[2] = 0x189;
    place_cursors(PAGE);
  }
  return PAGE;
}

static inline NewPage *status_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B3BC);
    PAGE->PAGE = PAGE_STATUS;
    PAGE->COLUMNS = 6;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0xF8;
    PAGE->COLUMN_X[2] = 0x189;
    PAGE->COLUMN_X[3] = 0x1B1;
    PAGE->COLUMN_X[4] = 0x1D9;
    PAGE->COLUMN_X[5] = 0x1F7;
    place_cursors(PAGE);
  }
  return PAGE;
}

static inline NewPage *stats_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B318);
    PAGE->PAGE = PAGE_STATS;
    PAGE->COLUMNS = 8;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0x10C;
    PAGE->COLUMN_X[2] = 0x134;
    PAGE->COLUMN_X[3] = 0x15C;
    PAGE->COLUMN_X[4] = 0x184;
    PAGE->COLUMN_X[5] = 0x1AC;
    PAGE->COLUMN_X[6] = 0x1D4;
    PAGE->COLUMN_X[7] = 0x1FC;
    place_cursors(PAGE);
  }
  return PAGE;
}

static inline NewPage *weapon_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B2F4);
    PAGE->PAGE = PAGE_WEAPON;
    PAGE->COLUMNS = 5;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0x102;
    PAGE->COLUMN_X[2] = 0x189;
    PAGE->COLUMN_X[3] = 0x1BB;
    PAGE->COLUMN_X[4] = 0x1ED;
    place_cursors(PAGE);
  }
  return PAGE;
}

static inline NewPage *combat_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B27C);
    PAGE->PAGE = PAGE_COMBAT;
    PAGE->COLUMNS = 7;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0x10C;
    PAGE->COLUMN_X[2] = 0x13E;
    PAGE->COLUMN_X[3] = 0x166;
    PAGE->COLUMN_X[4] = 0x198;
    PAGE->COLUMN_X[5] = 0x1CA;
    PAGE->COLUMN_X[6] = 0x1FC;
    place_cursors(PAGE);
  }
  return PAGE;
}

static inline NewPage *link_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B258);
    PAGE->PAGE = PAGE_LINK;
    PAGE->COLUMNS = 3;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0x102;
    PAGE->COLUMN_X[2] = 0x184;
    place_cursors(PAGE);
  }
  return PAGE;
}

static inline NewPage *rank_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B1A4);
    PAGE->PAGE = PAGE_RANKS;
    PAGE->COLUMNS = 9;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0x10F;
    PAGE->COLUMN_X[2] = 0x131;
    PAGE->COLUMN_X[3] = 0x153;
    PAGE->COLUMN_X[4] = 0x175;
    PAGE->COLUMN_X[5] = 0x197;
    PAGE->COLUMN_X[6] = 0x1B9;
    PAGE->COLUMN_X[7] = 0x1DB;
    PAGE->COLUMN_X[8] = 0x1FD;
    place_cursors(PAGE);
  }
  return PAGE;
}

// two columns of names under one heading
static inline NewPage *talk_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B180);
    PAGE->PAGE = PAGE_TALK;
    PAGE->COLUMNS = 3;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0x102;
    PAGE->COLUMN_X[2] = 0x198;
    place_cursors(PAGE);
    PAGE->HEADINGS = 2;
  }
  return PAGE;
}

static inline NewPage *skill_page(NewPage *PAGE) {
  if (PAGE != NULL) {
    set_page_table(PAGE, lbl_8029B15C);
    PAGE->PAGE = PAGE_SKILLS;
    PAGE->COLUMNS = 2;
    PAGE->COLUMN_X[0] = 0x70;
    PAGE->COLUMN_X[1] = 0x102;
    place_cursors(PAGE);
  }
  return PAGE;
}

#pragma force_active on
// opens the list: loads its picture, makes a row for each unit and the pages, and puts the cursor on the unit of the last time
void UnitListInit(UnitListProc *LIST) {
  extern void UnitListDraw(u8 *LIST);
  // the order of HELD, SHOWN, ROW and i and a separate SHOWN for the second pass fix the registers
  ItemSlot *HELD;
  RowDA2C *SHOWN;
  RowDA2C *ROW;
  s32 i;
  Unit802BB9C4 *UNIT;
  void *PART;
  s32 LAST;
  Pt SIZE;
  Pt POSITION;

  LIST->W.PAGE_TICK = 0;
  LIST->W.CURSOR = 0;
  LIST->W.PAGE = 0;
  LIST->W.PAGE_X = 0;
  LIST->W.SCROLL = 0;
  LIST->W.TICKS = 0;
  LIST->W.SCROLL_STEP = 8;
  LIST->W.SORT = 0;
  LIST->W.COLUMN = 0;
  LIST->W.SORT_ORDER = 1;
  CacheLoad(archive_file());
  LIST->W.IMAGE = TexturesLoad(image_file());
  LIST->W.LAYOUT = ModuleLoad(layout_file());
  RectOpen((sptr)"RID_UNITLIST", LIST);
  LIST->W.COUNT = 0;
  switch (LIST->W.KIND) {
  case UNIT_LIST_SALLY:
    for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL;) { UNIT = UNIT->NEXT; LIST->W.COUNT++; }
    break;
  case UNIT_LIST_AUXILIARY:
    for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL;) { UNIT = UNIT->NEXT; LIST->W.COUNT++; }
    break;
  case UNIT_LIST_BASES:
    for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL;) { UNIT = UNIT->NEXT; LIST->W.COUNT++; }
    for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL;) { UNIT = UNIT->NEXT; LIST->W.COUNT++; }
    break;
  default:
    for (UNIT = (Unit802BB9C4 *)lbl_802D4744[LIST->W.FACTION].first; UNIT != NULL;) {
      u32 FLAGS = UNIT->FLAGS;
      UNIT = UNIT->NEXT;
      if (!(FLAGS & UNIT_DEAD) && !(FLAGS & UNIT_BENCHED)) LIST->W.COUNT++;
    }
    break;
  }
  if (LIST->W.COUNT == 0) {
    ProcGoto(PROC_OF(LIST), 0);
    return;
  }
  LIST->W.ROWS = (RowDA2C *)ArenaAllocPlain(LIST->W.COUNT * sizeof(RowDA2C));
  ROW = LIST->W.ROWS;
  switch (LIST->W.KIND) {
  case UNIT_LIST_SALLY:
    {
      // NEXT_UNIT is declared before UNIT in this block only, which fixes the registers
      Unit802BB9C4 *NEXT_UNIT;
      Unit802BB9C4 *UNIT;
#ifdef __MWERKS__
      GNode *COPY;
#endif
      for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT_UNIT) {
        NEXT_UNIT = UNIT->NEXT;
        if (!(UNIT->FLAGS & UNIT_NOT_SHOWN)) ADD_ROW(ROW, UNIT, COPY);
      }
    }
    {
      Unit802BB9C4 *UNIT;
      Unit802BB9C4 *NEXT_UNIT;
#ifdef __MWERKS__
      GNode *COPY;
#endif
      for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT_UNIT) {
        NEXT_UNIT = UNIT->NEXT;
        if (UNIT->FLAGS & UNIT_NOT_SHOWN) ADD_ROW(ROW, UNIT, COPY);
      }
    }
    break;
  case UNIT_LIST_AUXILIARY:
    {
      Unit802BB9C4 *UNIT;
      Unit802BB9C4 *NEXT_UNIT;
#ifdef __MWERKS__
      GNode *COPY;
#endif
      for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT_UNIT) {
        NEXT_UNIT = UNIT->NEXT;
        if (UNIT->FLAGS & UNIT_AUXILIARY) ADD_ROW(ROW, UNIT, COPY);
      }
    }
    {
      Unit802BB9C4 *UNIT;
      Unit802BB9C4 *NEXT_UNIT;
#ifdef __MWERKS__
      GNode *COPY;
#endif
      for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT_UNIT) {
        NEXT_UNIT = UNIT->NEXT;
        if (!(UNIT->FLAGS & UNIT_AUXILIARY)) ADD_ROW(ROW, UNIT, COPY);
      }
    }
    break;
  case UNIT_LIST_BASES:
    {
      Unit802BB9C4 *UNIT;
      Unit802BB9C4 *NEXT_UNIT;
#ifdef __MWERKS__
      GNode *COPY;
#endif
      for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT_UNIT) {
        NEXT_UNIT = UNIT->NEXT;
        ADD_ROW(ROW, UNIT, COPY);
      }
    }
    {
      Unit802BB9C4 *UNIT;
      Unit802BB9C4 *NEXT_UNIT;
#ifdef __MWERKS__
      GNode *COPY;
#endif
      for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT_UNIT) {
        NEXT_UNIT = UNIT->NEXT;
        ADD_ROW(ROW, UNIT, COPY);
      }
    }
    break;
  default:
    {
      Unit802BB9C4 *UNIT;
      Unit802BB9C4 *NEXT_UNIT;
#ifdef __MWERKS__
      GNode *COPY;
#endif
      for (UNIT = (Unit802BB9C4 *)lbl_802D4744[LIST->W.FACTION].first; UNIT != NULL; UNIT = NEXT_UNIT) {
        u32 FLAGS = UNIT->FLAGS;
        NEXT_UNIT = UNIT->NEXT;
        if (!(FLAGS & UNIT_DEAD) && !(FLAGS & UNIT_BENCHED)) ADD_ROW(ROW, UNIT, COPY);
      }
    }
    break;
  }
  // what the unit would do with the weapon it holds, worked out as for a battle against nobody
  SHOWN = LIST->W.ROWS;
  HELD = &lbl_8033AEAC.sides[0].HELD;
  for (i = 0; i < LIST->W.COUNT; i++, SHOWN++) {
#ifndef __MWERKS__
    s32 j;
#endif
    BattleSetUpForStatus(&lbl_8033AEAC, SHOWN->UNIT, -1);
#ifdef __MWERKS__
    SHOWN->TALKS_TO[0] = NULL;
    SHOWN->TALKS_TO[1] = NULL;
#else
    for (j = 0; j < 4; j++) {
      SHOWN->TALKS_TO[j] = NULL;
    }
#endif
    UnitGetTalkPartners(SHOWN->UNIT, SHOWN->TALKS_TO);
    if (HELD != NULL && HELD->ITEM != NULL) {
      SHOWN->WEAPON = HELD->ITEM;
      SHOWN->MIN_RANGE = HELD->ITEM ? HELD->ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
      SHOWN->MAX_RANGE = HELD->ITEM ? ItemGetMaxRange(HELD->ITEM) : 0;
      SHOWN->ATTACK = lbl_8033AEAC.sides[0].attack;
      SHOWN->HIT = lbl_8033AEAC.sides[0].ACCURACY;
      SHOWN->AVOID = lbl_8033AEAC.sides[0].AVOID;
      SHOWN->CRITICAL = lbl_8033AEAC.sides[0].CRITICAL;
      SHOWN->CRITICAL_AVOID = lbl_8033AEAC.sides[0].CRITICAL_AVOID;
    } else {
      SHOWN->WEAPON = NULL;
      SHOWN->MIN_RANGE = 0;
      SHOWN->MAX_RANGE = 0;
      SHOWN->ATTACK = 0;
      SHOWN->HIT = 0;
      SHOWN->AVOID = lbl_8033AEAC.sides[0].AVOID;
      SHOWN->CRITICAL = 0;
      SHOWN->CRITICAL_AVOID = lbl_8033AEAC.sides[0].CRITICAL_AVOID;
    }
  }
#ifdef __MWERKS__
#define MAKE_PAGE(INIT) ((struct DrawerDA2C *)INIT((NewPage *)__nw__FUl(sizeof(NewPage))))
#else
#define MAKE_PAGE(INIT) INIT(new_page())
#endif
  if (LIST->W.KIND == UNIT_LIST_ANIMATION) {
    LIST->W.PAGE_COUNT = 1;
    LIST->W.PAGES = (struct DrawerDA2C **)ArenaAllocPlain(sizeof(void *));
    LIST->W.PAGES[0] = MAKE_PAGE(animation_page);
    LIST->W.SORT = 0;
    LIST->W.PAGE = 0;
  } else {
    LIST->W.PAGE_COUNT = 8;
    LIST->W.PAGES = (struct DrawerDA2C **)ArenaAllocPlain(8 * sizeof(void *));
    LIST->W.PAGES[PAGE_STATUS] = MAKE_PAGE(status_page);
    LIST->W.PAGES[PAGE_STATS] = MAKE_PAGE(stats_page);
    LIST->W.PAGES[PAGE_WEAPON] = MAKE_PAGE(weapon_page);
    LIST->W.PAGES[PAGE_COMBAT] = MAKE_PAGE(combat_page);
    LIST->W.PAGES[PAGE_LINK] = MAKE_PAGE(link_page);
    LIST->W.PAGES[PAGE_RANKS] = MAKE_PAGE(rank_page);
    LIST->W.PAGES[PAGE_TALK] = MAKE_PAGE(talk_page);
    LIST->W.PAGES[PAGE_SKILLS] = MAKE_PAGE(skill_page);
    {
      u8 SORT = lbl_8033A708.LIST_SORT;
      LIST->W.SORT = SORT & 0x7F;
      if (SORT & 0x80) LIST->W.SORT_ORDER = -1;
    }
    LIST->W.PAGE = lbl_8033A708.LIST_PAGE;
  }
#undef MAKE_PAGE
  LIST->W.PAGE_X = LIST->W.PAGE * PAGE_WIDTH;
  switch (LIST->W.KIND) {
  case UNIT_LIST_SALLY:
  case UNIT_LIST_AUXILIARY:
    break;
  default:
    UnitListSort(LIST);
    break;
  }
  LAST = row_of_last_unit(LIST);
  if (LAST >= 0) {
    LIST->W.CURSOR = LAST;
    if (LAST - LIST->W.SCROLL / 32 >= 8) {
      if (LAST == LIST->W.COUNT - 1) {
        LIST->W.SCROLL = (LAST - 8) << 5;
      } else {
        LIST->W.SCROLL = (LAST - 7) << 5;
      }
    }
  }
  POSITION = lbl_80378878;
  SIZE = lbl_8037887C;
  POSITION.y = (LIST->W.CURSOR << 5) + 0x60 - LIST->W.SCROLL;
  LIST->W.CURSOR_X = POSITION.x;
  LIST->W.CURSOR_Y = POSITION.y;
  LIST->W.CURSOR_WIDTH = SIZE.x;
  LIST->W.CURSOR_HEIGHT = SIZE.y;
  PART = __nw__FUl(sizeof(Arrow80057BE4));
#ifdef __MWERKS__
  if (PART != NULL) PART = SideArrowConstruct(PART, 1);
#else
  if (PART != NULL) PART = SideArrowConstruct((Arrow80057BE4 *)PART, 1);
#endif
  LIST->W.LEFT_ARROW = PART;
  SideArrowSetPlace(LIST->W.LEFT_ARROW, 0x32, 0x4C);
  PART = __nw__FUl(sizeof(Arrow80057BE4));
#ifdef __MWERKS__
  if (PART != NULL) PART = SideArrowConstruct(PART, 2);
#else
  if (PART != NULL) PART = SideArrowConstruct((Arrow80057BE4 *)PART, 2);
#endif
  LIST->W.RIGHT_ARROW = PART;
  SideArrowSetPlace(LIST->W.RIGHT_ARROW, 0x230, 0x4C);
  PART = __nw__FUl(sizeof(TutorialScrollBar));
  if (PART != NULL) PART = ListBarConstruct(PART);
  LIST->W.SCROLLBAR = PART;
  ListBarSetPlace(LIST->W.SCROLLBAR, 0x22A, 0x60, 0x118);
  ListBarSetTotal(LIST->W.SCROLLBAR, LIST->W.COUNT << 5);
  ListBarSetVisible(LIST->W.SCROLLBAR, 0x120);
  ListBarSetPosition(LIST->W.SCROLLBAR, LIST->W.SCROLL);
  ListBarSetDepth(LIST->W.SCROLLBAR, K_300);
#ifdef __MWERKS__
  ListBarSetArrows(LIST->W.SCROLLBAR, 1);
#else
  ListBarSetArrows((TutorialScrollBar *)LIST->W.SCROLLBAR, 1);
#endif
  PART = __nw__FUl(sizeof(Caption80056BE0));
#ifdef __MWERKS__
  if (PART != NULL) PART = TextBandConstruct(PART);
#else
  if (PART != NULL) PART = TextBandConstruct((Caption80056BE0 *)PART);
#endif
  LIST->W.CAPTION = PART;
  show_caption(LIST);
  LIST->W.DRAW_PROC = (Proc802B0BB8 *)AutoCall((*(void (*)(UnitListProc *LIST))&UnitListDraw), LIST);
  lbl_802F99A8.MODE = 0x80;
}
#pragma pop

/* tu file UnitListWaitPicture */
#pragma push
#pragma force_active on
// waits for the picture
void UnitListWaitPicture(void *LIST) {
  CachePreload(archive_file());
  if (CacheIsReady(archive_file())) {
    ProcWake((Proc802B0BB8 *)LIST);
  }
}
#pragma pop

/* tu file UnitListDrawPage */
#pragma push
// nine rows are shown, ten while they scroll
static inline u8 row_shown(s32 ROW, s16 SCROLL) {
  s32 FIRST = SCROLL / 32;
  s32 LAST = FIRST + 8;
  u8 SHOWN;
  if (SCROLL % 32 != 0) {
    LAST++;
  }
  if (ROW >= FIRST && ROW <= LAST) {
    SHOWN = 1;
  } else {
    SHOWN = 0;
  }
  return SHOWN;
}

PORT_C_END
#pragma cplusplus on

#pragma use_lmw_stmw on
#pragma force_active on
// draws the headings and the cells of a page
extern "C" void UnitListDrawPage(DrawerDA2C *PAGE, UnitListProc *LIST, s32 INDEX) {
  f32 X;
  f32 Y;
  s32 i;
  s32 COLOR;
  RowDA2C *ROW;
  s32 j;

  X = INDEX * PAGE_WIDTH - LIST->W.PAGE_X;
  PAGE->v4(LIST->W.IMAGE, K_248 + X, K_66);
  ROW = LIST->W.ROWS;
  for (i = 0; i < LIST->W.COUNT; i++, ROW++) {
    Y = i * 0x20 + 0x60 - LIST->W.SCROLL;
    if (row_shown(i, LIST->W.SCROLL)) {
      for (j = 1; j < PAGE->COLUMNS; j++) {
        // before a battle the colour says whether the unit is picked, and whether that can be changed
        COLOR = TEXT_WHITE;
        if (LIST->W.KIND == UNIT_LIST_SALLY) {
          if (ROW->UNIT->FLAGS & UNIT_NOT_AVAILABLE) {
            COLOR = TEXT_PINK;
          } else if (ROW->UNIT->FLAGS & UNIT_BENCHED) {
            COLOR = TEXT_GREY;
          } else if (ROW->UNIT->FLAGS & UNIT_FORCED_SALLY) {
            COLOR = TEXT_GREEN_PULSING;
          }
        } else if (LIST->W.KIND == UNIT_LIST_AUXILIARY) {
          if (ROW->UNIT->FLAGS & UNIT_NOT_AVAILABLE) {
            COLOR = TEXT_PINK;
          } else if (!(ROW->UNIT->FLAGS & UNIT_AUXILIARY)) {
            COLOR = TEXT_GREY;
          }
        }
        PAGE->v5(&LIST->W.ROWS[i], COLOR, j, X, Y);
      }
    }
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file UnitListPageDrawCell */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" {
void Gfx2DStateBegin(void);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 SCALE);
void Gfx2DStateTexture(Gfx2DWords8 *TEXTURE, u16 FLAGS);
void Gfx2DStateAlpha(u8 ALPHA);
void Gfx2DStateSetCall(void (*SETUP)(void), s32 ARGUMENT);
#ifdef __MWERKS__
#define GFX2D_STATE(FUNCTION, ADDR) Gfx2DStateSetCall(FUNCTION, 0)
#else
#define GFX2D_STATE(FUNCTION, ADDR) port_gfx2d_state_action(port_gfx2d_##ADDR, NULL)
#endif
void UnitListClipCells(void);
void Gfx2DStateEnd(void);
#ifdef __MWERKS__
void TextQueueStyled(s32 X, s32 Y, u8 COLOR, s32 SHADOW, s32 OUTLINE, const char *FORMAT, ...);
#else
void TextQueueStyled(s16 X, s16 Y, s32 COLOR, u8 SHADOW, u8 OUTLINE, const char *FORMAT, f32 SCALE, f32 SPACING, ...);
#endif
}

#pragma force_active on
extern "C" {
// draws a cell
void UnitListPageDrawCell(DrawerDA2C *PAGE, f32 X, f32 Y, RowDA2C *ROW, s32 COLOR, s32 COLUMN) {
  const char *TEXT;
  f32 LEFT;

  TEXT = PAGE->v0(ROW, COLUMN);
  LEFT = X + PAGE->COLUMN_X[COLUMN];
  if (TEXT != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(LEFT, Y, K_300, K_1);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateAlpha(0xFF);
    GFX2D_STATE(UnitListClipCells, 801316F0);
    Gfx2DStateEnd();
    TextQueueStyled(0, 0, (u8)COLOR, 1, 0, TEXT, K_1, K_0);
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

/* tu file UnitListPageText */
#pragma push
#pragma force_active on
// a page without texts, as that of the skills
s32 UnitListPageText(void) {
    return 0;
}
#pragma pop

/* tu file UnitListPageDrawHeadings */
#pragma push
void Gfx2DSetOtherCorners(void);
void Gfx2DSetPiece(f32 X, f32 Y, f32 IMAGE_X, f32 IMAGE_Y, f32 WIDTH, f32 HEIGHT);
void Gfx2DEndDraw(void);
void Gfx2DBeginDraw(u8 KIND);
void Gfx2DStatePicture(void *IMAGE, s32 INDEX, u16 FLAGS);

#pragma force_active on
// draws the headings of a page, a strip of the picture for each
void UnitListPageDrawHeadings(void *PAGE, sptr IMAGE, f32 X, f32 Y) {
  extern void UnitListClipHeadings();
  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, K_300, K_1);
  Gfx2DStatePicture((void *)IMAGE, 3, 0x11);
  GFX2D_STATE(UnitListClipHeadings, 80131690);
  Gfx2DStateAlpha(0xC0);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(K_0, K_0, K_0, (f32)(((NewPage *)PAGE)->PAGE * 0x18), K_288, K_24);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}
#pragma pop

/* tu file UnitListDraw */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" {
void Gfx2DStateClearCall(void);
void Gfx2DStateReset(void);
}

static inline u8 page_shown(s32 PAGE, s16 PAGE_X) {
  s32 FIRST = PAGE_X / PAGE_WIDTH;
  s32 LAST = FIRST;
  if (PAGE_X % PAGE_WIDTH != 0) {
    LAST = FIRST + 1;
  }
  u8 SHOWN;
  if (PAGE >= FIRST && PAGE <= LAST) {
    SHOWN = 1;
  } else {
    SHOWN = 0;
  }
  return SHOWN;
}

static inline void draw_pages(UnitListProc *LIST) {
  s32 i;
  for (i = 0; i < LIST->W.PAGE_COUNT; i++) {
    if (page_shown(i, LIST->W.PAGE_X)) {
      UnitListDrawPage(LIST->W.PAGES[i], LIST, i);
    }
  }
}

static inline void draw_image_part(s32 *X, s32 *Y, s32 HEIGHT, s32 WIDTH) {
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(K_0, K_0, *X, *Y, WIDTH, HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

#pragma opt_common_subs off
#pragma force_active on
// draws the list
extern "C" void UnitListDraw(u8 *OBJECT) {
  UnitListProc *LIST = (UnitListProc *)OBJECT;
  s32 BOTTOM;
  s32 RIGHT;
  s32 TOP;
  s32 LEFT;
  u8 SORT;

  UnitListDrawModels(LIST);
  UnitListDrawTitle(LIST);
  UnitListDrawNames(LIST);
  // at the top right, what the rows are sorted by
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_398, K_34, K_300, K_1);
  Gfx2DStatePicture(LIST->W.IMAGE, 4, 0x11);
  Gfx2DStateClearCall();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  SORT = LIST->W.SORT;
  LIST->W.PAGES[SORT / 10]->v6(SORT % 10, &LEFT, &TOP, &RIGHT, &BOTTOM);
  draw_image_part(&LEFT, &TOP, BOTTOM - TOP, RIGHT - LEFT);
  Gfx2DStateReset();
  draw_pages(LIST);
  UnitListDrawCursor(LIST);
  LIST->W.TICKS++;
}
#pragma pop
PORT_C_BEGIN

/* tu file UnitListPageSortMark */
#pragma push
#pragma force_active on
// where the picture has the text for the sort of a heading
void UnitListPageSortMark(void *PAGE, void *COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
  *LEFT = 0;
  *TOP = 0x14;
  *RIGHT = 0x30;
  *BOTTOM = 0x28;
}
#pragma pop

/* tu file UnitListDrawNames */
#pragma push
void Gfx2DSetRect(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void Gfx2DSetColor(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA);
void Gfx2DFlipPictureY(void);

// mwcc declares (f32, f32, s32, s32) so the float args load before the u8 arg, same registers as (s32, s32, f32, f32).
// the host ABI orders registers by position, so it takes the real order
#ifdef __MWERKS__
f32 EaseUpAndDown(f32, f32, s32, s32);
#define CALL_8005A078(FROM, TO, PERIOD, TICK) EaseUpAndDown(FROM, TO, PERIOD, TICK)
#else
f32 EaseUpAndDown(s32, s32, f32, f32);
#define CALL_8005A078(FROM, TO, PERIOD, TICK) EaseUpAndDown(PERIOD, TICK, FROM, TO)
#endif

#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma force_active on
// draws what stays in place while the pages slide: the names of the units with a bar and a line under each, the number of
// the page, and the arrow of the sort, which bobs up and down
void UnitListDrawNames(UnitListProc *LIST) {
  extern void UnitListClipRows();
  RowDA2C *ROW;
  s32 i;
  s32 COLOR;
  Unit802BB9C4 *UNIT;
  char *NAME;
  f32 Y;
  f32 OFFSET;

  ROW = LIST->W.ROWS;
  for (i = 0; i < LIST->W.COUNT; i++, ROW++) {
    Y = i * 32 + 0x60 - LIST->W.SCROLL;
    UNIT = ROW->UNIT;
    if (row_shown(i, LIST->W.SCROLL)) {
      COLOR = TEXT_WHITE;
      if (LIST->W.KIND == UNIT_LIST_SALLY) {
        if (UNIT->FLAGS & UNIT_NOT_AVAILABLE) {
          COLOR = TEXT_PINK;
        } else if (UNIT->FLAGS & UNIT_BENCHED) {
          COLOR = TEXT_GREY;
        } else if (UNIT->FLAGS & UNIT_FORCED_SALLY) {
          COLOR = TEXT_GREEN_PULSING;
        }
      } else if (LIST->W.KIND == UNIT_LIST_AUXILIARY) {
        if (UNIT->FLAGS & UNIT_NOT_AVAILABLE) {
          COLOR = TEXT_PINK;
        } else if (!(UNIT->FLAGS & UNIT_AUXILIARY)) {
          COLOR = TEXT_GREY;
        }
      }
      NAME = (char *)PersonGetName(UNIT->PERSON);
      if (NAME != NULL) {
        Gfx2DStateBegin();
        Gfx2DStateTransform(K_112, Y, K_300, K_1);
        Gfx2DStateTexture(0, 0x13);
        Gfx2DStateAlpha(0xFF);
        GFX2D_STATE(UnitListClipRows, 801316C0);
        Gfx2DStateEnd();
        TextQueueStyled(0, 0, COLOR, 1, 0, NAME, K_1, K_0);
      }
      Y = i * 32 + 0x6C - LIST->W.SCROLL;
      Gfx2DStateBegin();
      Gfx2DStateTransform(K_88, Y, K_310, K_1);
      Gfx2DStatePicture(LIST->W.IMAGE, 2, 0x11);
      GFX2D_STATE(UnitListClipRows, 801316C0);
      Gfx2DStateAlpha(0xFF);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(1);
      Gfx2DSetPiece(K_0, K_0, K_0, K_0, K_144, K_16);
      Gfx2DSetOtherCorners();
      Gfx2DEndDraw();
      Y = i * 32 + 0x77 - LIST->W.SCROLL;
      Gfx2DStateBegin();
      Gfx2DStateTransform(K_256, Y, K_310, K_1);
      Gfx2DStateTexture(0, 0x12);
      GFX2D_STATE(UnitListClipRows, 801316C0);
      Gfx2DStateAlpha(0x60);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(1);
      Gfx2DSetRect(K_0, K_0, K_272, K_1);
      Gfx2DSetOtherCorners();
      Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
      Gfx2DEndDraw();
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_512, K_33, K_300, K_1);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateClearCall();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  TextQueueStyled(0, 0, TEXT_WHITE, 0, 1, "%d", K_1, K_0, LIST->W.PAGE + 1);
  TextQueueStyled(0x10, 0, TEXT_YELLOW, 0, 1, "/", K_1, K_0);
  TextQueueStyled(0x20, 0, TEXT_YELLOW, 0, 1, "%d", K_1, K_0, LIST->W.PAGE_COUNT);
  OFFSET = CALL_8005A078(K_0, K_4, 0x40, LIST->W.TICKS) - K_2;
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_460, K_8 + (K_24 + OFFSET), K_300, K_1);
  Gfx2DStatePicture(LIST->W.IMAGE, 0x12, 0x11);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(K_0, K_0, K_0, K_0, K_16, K_24);
  if (LIST->W.SORT_ORDER < 0) {
    Gfx2DFlipPictureY();
  }
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}
#pragma pop

/* tu file UnitListDrawTitle */
#pragma push
PORT_C_END
#pragma cplusplus on

extern "C" {
void Gfx2DFlipPictureX(void);
void Gfx2DStateMoveDepth(f32 Z);
void TextQueue(s16 X, s16 Y, s32 COLOR, const char *FORMAT, ...);
}

// the band behind the line at the top, one half and its mirror image
static inline void draw_band(UnitListProc *LIST) {
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_0, K_16, K_500, K_1);
  Gfx2DStatePicture(LIST->W.IMAGE, 0x14, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(K_0, K_0, K_0, K_0, K_304, K_56);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DBeginDraw(1);
  Gfx2DSetPiece(K_304, K_0, K_0, K_0, K_304, K_56);
  Gfx2DFlipPictureX();
  Gfx2DEndDraw();
}

#pragma force_active on
// draws the line at the top: the title of the page, or before a battle how many units are picked and how many can be. the
// two counts are written out, because the bytes need their locals in this function
extern "C" void UnitListDrawTitle(UnitListProc *LIST) {
  switch (LIST->W.KIND) {
  case UNIT_LIST_SALLY: {
    Unit802BB9C4 *UNIT;
    s16 COUNT;
    s16 LIMIT;
    s16 PICKED;
    u32 FLAGS;
    draw_band(LIST);
    COUNT = 0;
    UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first;
    while (UNIT != NULL) {
      FLAGS = UNIT->FLAGS;
      UNIT = UNIT->NEXT;
      if (!(FLAGS & UNIT_BENCHED)) {
        COUNT++;
      }
    }
    LIMIT = lbl_802F99C0.count;
    PICKED = COUNT;
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_0_1);
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
    Gfx2DStateEnd();
    if (PICKED == LIMIT) {
      TextQueue(0x40, 0x10, TEXT_BLACK, MessageGet("MESS_SALLY_NOREST"));
      TextQueue(0x140, 0x10, TEXT_WHITE, "#C0c%2d", PICKED);
      TextQueue(0x158, 0x10, TEXT_WHITE, "#C0c/%2d", LIMIT);
    } else {
      MessageSetVariableNumber(0, LIMIT - PICKED);
      TextQueue(0x40, 0x10, TEXT_BLACK, MessageGet("MESS_SALLY_REST"));
      TextQueue(0x140, 0x10, TEXT_WHITE, "#C02%2d", PICKED);
      TextQueue(0x158, 0x10, TEXT_WHITE, "#C0c/%2d", LIMIT);
    }
    break;
  }
  case UNIT_LIST_AUXILIARY: {
    Unit802BB9C4 *UNIT;
    s16 COUNT;
    s16 LIMIT;
    s16 PICKED;
    u32 FLAGS;
    draw_band(LIST);
    COUNT = 0;
    UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first;
    while (UNIT != NULL) {
      FLAGS = UNIT->FLAGS;
      UNIT = UNIT->NEXT;
      if (FLAGS & UNIT_AUXILIARY) {
        COUNT++;
      }
    }
    LIMIT = lbl_802F99C0.count;
    PICKED = COUNT;
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_0_1);
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x13);
    Gfx2DStateEnd();
    if (PICKED == LIMIT) {
      TextQueue(0x40, 0x10, TEXT_BLACK, MessageGet("MESS_AUXILIARY_NOREST"));
      TextQueue(0x148, 0x10, TEXT_WHITE, "#C0c%2d", PICKED);
      TextQueue(0x160, 0x10, TEXT_WHITE, "#C0c/%2d", LIMIT);
    } else {
      MessageSetVariableNumber(0, LIMIT - PICKED);
      TextQueue(0x40, 0x10, TEXT_BLACK, MessageGet("MESS_AUXILIARY_REST"));
      TextQueue(0x148, 0x10, TEXT_WHITE, "#C02%2d", PICKED);
      TextQueue(0x160, 0x10, TEXT_WHITE, "#C0c/%2d", LIMIT);
    }
    break;
  }
  default:
    LIST->W.PAGES[LIST->W.PAGE]->v3(LIST->W.IMAGE, K_28, K_20);
    break;
  }
}
#pragma pop
PORT_C_BEGIN

/* tu file UnitListPageDrawTitle */
#pragma push
#pragma force_active on
// draws the title of a page over its plate, a strip of the picture for each
void UnitListPageDrawTitle(void *PAGE, sptr IMAGE, f32 X, f32 Y) {
    Gfx2DStateBegin();
    Gfx2DStateClearCall();
    Gfx2DStateAlpha(0xff);
    Gfx2DStateEnd();
    Gfx2DStateBegin();
    Gfx2DStateTransform(X, Y, K_500, K_1);
    Gfx2DStatePicture((void *)IMAGE, 0, 0x11U);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece(K_0, K_0, K_0, K_0, K_216, K_48);
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
    Gfx2DStateBegin();
    Gfx2DStateTransform(K_8 + X, K_8 + Y, K_300, K_1);
    Gfx2DStatePicture((void *)IMAGE, 0x11, 0x11U);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetPiece(K_0, K_0, K_0, (f32)(((NewPage *)PAGE)->PAGE << 5), K_192, K_32);
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
}
#pragma pop

/* tu file UnitListDrawModels */
#pragma push
#include "game/mtx.h"

#include "game/vec3.h"

#ifdef PORT_GAME_SDK
void PSMTXRotRad(Mtx M, s32 AXIS, f32 ANGLE);
void PSMTXScale(Mtx M, f32 X, f32 Y, f32 Z);
void PSMTXConcat(Mtx A, Mtx B, Mtx AB);
void PSMTXTrans(Mtx M, f32 X, f32 Y, f32 Z);
#endif
void Gfx2DSetCall(void (*DRAW)(void), void *ARGUMENT);
#ifdef __MWERKS__
#define GFX2D_DRAW(FUNCTION, ADDR, ARG) Gfx2DSetCall((void (*)())FUNCTION, ARG)
#else
#define GFX2D_DRAW(FUNCTION, ADDR, ARG) port_gfx2d_draw_action(port_gfx2d_##ADDR, ARG)
#endif

#pragma use_lmw_stmw on
#pragma force_active on
// draws the models of the units, seen a little from above and from the side. a unit that isn't picked is dark
void UnitListDrawModels(UnitListProc *LIST) {
  extern void UnitListClipOutlines();
  extern void UnitListClipRows();
  extern void UnitListClearDepth();
  extern void UnitListClipDepthClear();
  Mtx PLACE;
  Mtx UPRIGHT;
  Mtx TURN;
  Mtx TILT;
  Mtx VIEW;
  Vec POSITION;
  RowDA2C *ROW;
  s32 i;
  f32 X;
  f32 Y;
  Unit802BB9C4 *UNIT;
  GNode *MODEL;

  PSMTXRotRad(UPRIGHT, 'X', K_PI);
  PSMTXRotRad(TURN, 'Y', K_PI_6);
  PSMTXRotRad(TILT, 'X', K_PI_6);
  PSMTXScale(VIEW, K_2_5, K_2_5, K_2_5);
  PSMTXConcat(UPRIGHT, VIEW, VIEW);
  PSMTXConcat(TURN, VIEW, VIEW);
  PSMTXConcat(TILT, VIEW, VIEW);
  ROW = LIST->W.ROWS;
  // clears the depth behind the models
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_0, K_0, K_201, K_1);
  Gfx2DStateTexture(0, 0x410);
  Gfx2DStateAlpha(0xFF);
  GFX2D_STATE(UnitListClipDepthClear, 80131630);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(0xB);
  GFX2D_DRAW(UnitListClearDepth, 80131090, NULL);
  Gfx2DEndDraw();
  for (i = 0; i < LIST->W.COUNT; i++, ROW++) {
    UNIT = ROW->UNIT;
    MODEL = ROW->MODEL;
    UnitGetModelShift(UNIT, &POSITION, K_2_5);
    X = K_64 + POSITION.x;
    Y = POSITION.y + (i * 32 + 0x60 - LIST->W.SCROLL);
    if (row_shown(i, LIST->W.SCROLL)) {
      if (LIST->W.KIND == UNIT_LIST_SALLY && (UNIT->FLAGS & UNIT_BENCHED)) {
        ActorSetColor(MODEL, 0x40, 0x40, 0x40);
      } else if (LIST->W.KIND == UNIT_LIST_AUXILIARY && !(UNIT->FLAGS & UNIT_AUXILIARY)) {
        ActorSetColor(MODEL, 0x40, 0x40, 0x40);
      } else {
        ActorSetColor(MODEL, 0x80, 0x80, 0x80);
      }
      PSMTXTrans(PLACE, X, K_24 + Y, K_200);
      PSMTXConcat(PLACE, VIEW, MODEL->m10);
      ActorSetAlpha(MODEL, 0xFF);
      ActorSetOpaqueAlpha(MODEL, 0xFF);
      ActorAdvance(MODEL);
      ActorUpdate(MODEL);
      Gfx2DStateBegin();
      Gfx2DStateTransform(K_0, K_0, K_200, K_1);
      Gfx2DStateTexture(0, 0x410);
      Gfx2DStateAlpha(0xFF);
      if (LIST->W.SCROLL % 32 != 0) {
        GFX2D_STATE(UnitListClipRows, 801316C0);
      }
      Gfx2DStateEnd();
      Gfx2DBeginDraw(0xB);
      GFX2D_DRAW(ActorDrawNow, 80069E24, MODEL);
      Gfx2DEndDraw();
    }
  }
  Gfx2DStateBegin();
  GFX2D_STATE(UnitListClipOutlines, 80131660);
  Gfx2DStateEnd();
  UnitOutlinesDrawFlat(0x64);
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
}
#pragma pop

/* tu file UnitListClearDepth */
#pragma push
void GfxFillAlpha(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, GXColor *COLOR);

#pragma force_active on
// clears the alpha of the whole screen before the models, the colours stay
void UnitListClearDepth(void) {
    GfxFillAlpha(PORT_2D_LEFT_INT(0), 0, PORT_SCREEN_W(0x260), 0x1E0, 0);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_80131090(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitListClearDepth();
}
#endif
#pragma pop

/* tu file UnitListDrawCursor */
#pragma push
void SideArrowSetShown(void *ARROW, s8 SHOWN);
void SideArrowDraw(void *ARROW);
#ifdef __MWERKS__
void ListBarDraw(void *BAR);
#endif
void TextBandDraw(void *CAPTION);

static inline void move_cursor(UnitListProc *LIST, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT) {
  LIST->W.CURSOR_X = (LIST->W.CURSOR_X + X) / 2;
  LIST->W.CURSOR_Y = (LIST->W.CURSOR_Y + Y) / 2;
  LIST->W.CURSOR_WIDTH = (LIST->W.CURSOR_WIDTH + WIDTH) / 2;
  LIST->W.CURSOR_HEIGHT = (LIST->W.CURSOR_HEIGHT + HEIGHT) / 2;
}

// half the way to its heading or row each tick. it waits while the rows scroll
static inline void follow_with_cursor(UnitListProc *LIST) {
  if (LIST->W.SCROLL % 32 == 0) {
    s16 HEIGHT;
    s16 WIDTH;
    s16 Y;
    s16 X;
    if (LIST->W.CURSOR < 0) {
      WIDTH = 0;
      HEIGHT = WIDTH;
      Y = 0x42;
      X = LIST->W.PAGES[LIST->W.PAGE]->CURSOR_X[LIST->W.COLUMN];
    } else {
      X = 0x28;
      WIDTH = 0x1B8;
      HEIGHT = 0x16;
      Y = LIST->W.CURSOR * 32 + 0x60 - LIST->W.SCROLL;
    }
    move_cursor(LIST, X, Y, WIDTH, HEIGHT);
  }
}

#pragma use_lmw_stmw on
#pragma force_active on
// draws the cursor, the arrows, the scroll bar and the line at the foot
void UnitListDrawCursor(UnitListProc *LIST) {
  s16 X;
  s16 Y;
  s16 WIDTH;
  s16 HEIGHT;
  s32 LEFT_WIDTH;
  s32 RIGHT_WIDTH;

  follow_with_cursor(LIST);
  X = LIST->W.CURSOR_X;
  Y = LIST->W.CURSOR_Y;
  WIDTH = LIST->W.CURSOR_WIDTH;
  HEIGHT = LIST->W.CURSOR_HEIGHT;
  Gfx2DStateBegin();
  Gfx2DStateClearCall();
  Gfx2DStateEnd();
  // the panel over a row, in two pieces
  if (LIST->W.CURSOR >= 0) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(X + 0x2E, Y + 5, K_300, K_1);
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
    LEFT_WIDTH = K_0_33 * (WIDTH + 0x10);
    RIGHT_WIDTH = K_0_67 * (WIDTH + 0x10);
    DrawMenuGlow(LEFT_WIDTH / 2, HEIGHT / 2, LEFT_WIDTH, 0x18, 0x19, 0x4B, 1);
    DrawMenuGlow(LEFT_WIDTH + RIGHT_WIDTH / 2, HEIGHT / 2, RIGHT_WIDTH, 0x18, 0x19, 0x4B, 1);
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_0, K_0, K_50, K_1);
  Gfx2DStateTexture(0, 0x11);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  DrawMovingHand(X, Y, 1);
  Gfx2DStateReset();
  // an arrow at each side while there is a page there
  if (LIST->W.PAGE != 0) {
    SideArrowSetShown(LIST->W.LEFT_ARROW, 1);
  } else {
    SideArrowSetShown(LIST->W.LEFT_ARROW, 0);
  }
  if (LIST->W.PAGE < LIST->W.PAGE_COUNT - 1) {
    SideArrowSetShown(LIST->W.RIGHT_ARROW, 1);
  } else {
    SideArrowSetShown(LIST->W.RIGHT_ARROW, 0);
  }
  SideArrowDraw(LIST->W.LEFT_ARROW);
  SideArrowDraw(LIST->W.RIGHT_ARROW);
#ifdef __MWERKS__
  ListBarDraw(LIST->W.SCROLLBAR);
#else
  ListBarDraw((TutorialScrollBar *)LIST->W.SCROLLBAR);
#endif
  TextBandDraw(LIST->W.CAPTION);
}
#pragma pop

/* tu file UnitListSort */
#pragma push
PORT_C_END
#pragma cplusplus on

// the row address is computed before the page lookup, as in the original
static inline RowDA2C *row_at(UnitListProc *LIST, s32 INDEX) { return &LIST->W.ROWS[INDEX]; }
static inline s32 sort_key(UnitListProc *LIST, RowDA2C *ROW) {
  return LIST->W.SORT_ORDER * LIST->W.PAGES[LIST->W.SORT / 10]->v1(ROW, LIST->W.SORT % 10);
}

#pragma use_lmw_stmw on
#pragma push
#pragma force_active on
// sorts the rows by the marked heading, the highest first. rows that are equal keep their order
extern "C" void UnitListSort(UnitListProc *LIST) {
  s32 i;
  s32 j;

  for (i = 0; i < LIST->W.COUNT; i++) {
    for (j = 0; j < LIST->W.COUNT - 1 - i; j++) {
      if (sort_key(LIST, row_at(LIST, j)) < sort_key(LIST, row_at(LIST, j + 1))) {
        RowDA2C ROW = LIST->W.ROWS[j];
        LIST->W.ROWS[j] = LIST->W.ROWS[j + 1];
        LIST->W.ROWS[j + 1] = ROW;
      }
    }
  }
}
#pragma pop

// mwcc emits a function with a c++ struct copy only after the next top-level declaration, this one keeps it ahead of
// UnitListPageSortKey
typedef RowDA2C RowCopyDA2C;
#pragma pop
PORT_C_BEGIN

/* tu file UnitListPageSortKey */
#pragma push
#pragma force_active on
// a page without an order
s32 UnitListPageSortKey(void) {
    return 0;
}
#pragma pop

/* tu file UnitListClipDepthClear */
#pragma push
#ifdef PORT_GAME_SDK
void GXSetScissor(u32, u32, u32, u32);
#endif

#pragma force_active on
// only the strip at the left with the models, for that clear
void UnitListClipDepthClear(void) {
    PORT_SCISSOR_2D(0, 0, 0x80, 0x1E0);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_80131630(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitListClipDepthClear();
}
#endif
#pragma pop

/* tu file UnitListClipOutlines */
#pragma push
#pragma force_active on
// the same strip a little narrower, for the outlines around the models
void UnitListClipOutlines(void) {
    PORT_SCISSOR_2D(0, 0, 0x78, 0x1E0);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_80131660(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitListClipOutlines();
}
#endif
#pragma pop

/* tu file UnitListClipHeadings */
#pragma push
#pragma force_active on
// the part of the screen the pages slide in
void UnitListClipHeadings(void) {
    PORT_SCISSOR_2D(0xF8, 0, 0x120, 0x1E0);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_80131690(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitListClipHeadings();
}
#endif
#pragma pop

/* tu file UnitListClipRows */
#pragma push
#pragma force_active on
// the nine rows
void UnitListClipRows(void) {
    PORT_SCISSOR_2D(0, 0x60, 0x260, 0x120);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_801316C0(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitListClipRows();
}
#endif
#pragma pop

/* tu file UnitListClipCells */
#pragma push
#pragma force_active on
// the cells of a page within the nine rows
void UnitListClipCells(void) {
    PORT_SCISSOR_2D(0xF8, 0x60, 0x120, 0x120);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_801316F0(void *ARGUMENT) {
  (void)ARGUMENT;
  UnitListClipCells();
}
#endif
#pragma pop

/* tu file UnitListSkillDrawCell */
#pragma push
#include "game/gfx/icon_sheet_class.h"

#pragma force_active on
// draws the icons of a unit's skills side by side
void UnitListSkillDrawCell(void *PAGE, RowDA2C *ROW, f32 X, f32 Y) {
  s32 ICON_X;
  Unit802BB9C4 *UNIT;
  s32 i;
  Tbl80375488 *SKILL;

  Gfx2DStateBegin();
  Gfx2DStateTransform(X, Y, K_300, K_1);
  GFX2D_STATE(UnitListClipCells, 801316F0);
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
  UNIT = ROW->UNIT;
  ICON_X = 0x102;
  for (i = 0; i < SKILL_COUNT; i++) {
    SKILL = (Tbl80375488 *)SkillSetFind(UNIT->SKILLW, i);
    if (SKILL != NULL && SKILL->ICON != 0) {
      IconSheetDraw(lbl_802FA830, ICON_X, 0, SKILL->ICON);
      ICON_X += 0x20;
    }
  }
}
#pragma pop

/* tu file UnitListSkillSortKey */
#pragma push
#pragma opt_loop_invariants off
#pragma force_active on
// the page of the skills, sorted by how many a unit has
s32 UnitListSkillSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  s32 COUNT;
  Unit802BB9C4 *UNIT;
  s32 i;
  Tbl80375488 *SKILL;

  COUNT = 0;
  UNIT = ROW->UNIT;
  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case COLUMN_SKILLS:
    for (i = 0; i < SKILL_COUNT; i++) {
      SKILL = (Tbl80375488 *)SkillSetFind(UNIT->SKILLW, i);
      if (SKILL != NULL && SKILL->ICON != 0) {
        COUNT++;
      }
    }
    return COUNT;
  }
  return 0;
}
#pragma pop

/* tu file UnitListSkillHelp */
#pragma push
#pragma force_active on
char *UnitListSkillHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_SKILLS:
    return "Mess_Help_list_Skill";
  default:
    return "Mess_Help_list_Name";
  }
}
#pragma pop

/* tu file UnitListSkillSortMark */
#pragma push
#pragma force_active on
void UnitListSkillSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
  switch (COLUMN) {
  case COLUMN_NAME:
    *LEFT = 0;
    *TOP = 0;
    *RIGHT = 0x30;
    *BOTTOM = 0x14;
    break;
  case COLUMN_SKILLS:
    *LEFT = 0;
    *TOP = 0x2A8;
    *RIGHT = 0x30;
    *BOTTOM = 0x2BC;
    break;
  }
}
#pragma pop

/* tu file UnitListTalkText */
#pragma push
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

#pragma force_active on
// the page of who a unit can talk to in this chapter. of the two units, the row has room for four
char *UnitListTalkText(char *TEXT, RowDA2C *ROW, s32 COLUMN) {
  const Unit802BB9C4 *OTHER;

  switch (COLUMN) {
  case COLUMN_NAME:
    return NULL;
  case COLUMN_TALK:
    OTHER = ROW->TALKS_TO[0];
    if (OTHER == NULL) {
      sprintf(TEXT, "\201|\201|\201|\201|");
    } else {
      sprintf(TEXT, "%s", PersonGetName(OTHER->PERSON));
    }
    break;
  case COLUMN_TALK_SECOND:
    OTHER = ROW->TALKS_TO[1];
    if (OTHER == NULL) {
      sprintf(TEXT, "\201|\201|\201|\201|");
    } else {
      sprintf(TEXT, "%s", PersonGetName(OTHER->PERSON));
    }
    break;
  }
  return TEXT;
}
#pragma pop

/* tu file UnitListTalkSortKey */
#pragma push
#pragma force_active on
s32 UnitListTalkSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  const Unit802BB9C4 *UNIT = ROW->UNIT;
  s32 COUNT = 0;

  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case COLUMN_TALK:
    if (ROW->TALKS_TO[0] != NULL) COUNT = 1;
    if (ROW->TALKS_TO[1] != NULL) COUNT++;
    return COUNT;
  }
  return 0;
}
#pragma pop

/* tu file UnitListTalkHelp */
#pragma push
#pragma force_active on
char *UnitListTalkHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_TALK:
    return "Mess_Help_list_Talk";
  default:
    return "Mess_Help_list_Name";
  }
}
#pragma pop

/* tu file UnitListTalkSortMark */
#pragma push
#pragma force_active on
void UnitListTalkSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
  switch (COLUMN) {
  case COLUMN_NAME:
    *LEFT = 0;
    *TOP = 0;
    *RIGHT = 0x30;
    *BOTTOM = 0x14;
    break;
  case COLUMN_TALK:
    *LEFT = 0;
    *TOP = 0x294;
    *RIGHT = 0x30;
    *BOTTOM = 0x2A8;
    break;
  }
}
#pragma pop

/* tu file UnitListTalkDrawCell */
#pragma push
PORT_C_END
#pragma cplusplus on

#pragma force_active on
extern "C" {
// draws a cell of the names a unit can talk to
void UnitListTalkDrawCell(DrawerDA2C *PAGE, f32 X, f32 Y, RowDA2C *ROW, s32 COLOR, s32 COLUMN) {
  const char *TEXT;
  f32 LEFT;

  TEXT = PAGE->v0(ROW, COLUMN);
  LEFT = X + PAGE->COLUMN_X[COLUMN];
  if (TEXT != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(LEFT, Y, K_300, K_1);
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateAlpha(0xFF);
    GFX2D_STATE(UnitListClipCells, 801316F0);
    Gfx2DStateEnd();
    TextQueueStyled(0, 0, (u8)COLOR, 1, 0, TEXT, K_1, K_0);
  }
}
#pragma force_active off
}
#pragma pop
PORT_C_BEGIN

// event tables of this tu, defined after their callbacks (the names come first in the pool through SEED_EVENTS)
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029AE88[10] = {0x00002003, (ProcWord)"E_UnitListXinfo", 0x0000100A, 0x0000200F, (ProcWord)&UnitListStatusOpened, 0x00002014, (ProcWord)&UnitStatusIsOpen, 0x0000200F, (ProcWord)&UnitListStatusClosed, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029AEB0[60] = {0x00002003, (ProcWord)"E_UnitList", 0x0000100A, 0x00032102, 0x00000032, 0x0000201A, (ProcWord)&UnitListWaitPicture, 0x00001104, 0x0000200F, (ProcWord)&MapViewHold, 0x0000200F, (ProcWord)&CtrlInfoHide, 0x00002004, (ProcWord)&UnitListClose, 0x0000200F, (ProcWord)&UnitListInit, 0x0000200F, (ProcWord)&MenuBackdropOpen, 0x00022102, 0x00000032, 0x00001104, 0x00011001, 0x0000201A, (ProcWord)&UnitListRowInput, 0x00031001, 0x0000201A, (ProcWord)&UnitListScrollDown, 0x0001100C, 0x00021001, 0x0000201A, (ProcWord)&UnitListScrollUp, 0x0001100C, 0x00041001, 0x0000201A, (ProcWord)&UnitListPageLeft, 0x00051001, 0x0000201A, (ProcWord)&UnitListPageRight, 0x00061001, 0x0000200F, (ProcWord)&UnitListToHeadings, 0x0000201A, (ProcWord)&UnitListHeadingInput, 0x0000200F, (ProcWord)&UnitListToRows, 0x0001100C, 0x00071001, 0x0000200F, (ProcWord)&UnitListOpenStatus, 0x0000100A, 0x0001100C, 0x00001001, 0x00032102, 0x00000032, 0x00001104, 0x0000200F, (ProcWord)&MapViewRelease, 0x00022102, 0x00000032, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029AFA0[57] = {0x00002003, (ProcWord)"E_UnitListWithoutFade", 0x0000201A, (ProcWord)&UnitListWaitPicture, 0x0000100A, 0x0000200F, (ProcWord)&MapViewHold, 0x0000200F, (ProcWord)&CtrlInfoHide, 0x00002004, (ProcWord)&UnitListClose, 0x0000200F, (ProcWord)&UnitListInit, 0x0000200F, (ProcWord)&MenuBackdropOpen, 0x00022102, 0x00000032, 0x00001104, 0x00011001, 0x0000201A, (ProcWord)&UnitListRowInput, 0x00031001, 0x0000201A, (ProcWord)&UnitListScrollDown, 0x0001100C, 0x00021001, 0x0000201A, (ProcWord)&UnitListScrollUp, 0x0001100C, 0x00041001, 0x0000201A, (ProcWord)&UnitListPageLeft, 0x0001100C, 0x00051001, 0x0000201A, (ProcWord)&UnitListPageRight, 0x0001100C, 0x00061001, 0x0000200F, (ProcWord)&UnitListToHeadings, 0x0000201A, (ProcWord)&UnitListHeadingInput, 0x0000200F, (ProcWord)&UnitListToRows, 0x0001100C, 0x00071001, 0x0000200F, (ProcWord)&UnitListOpenStatus, 0x0000100A, 0x0001100C, 0x00001001, 0x00032102, 0x00000032, 0x00001104, 0x0000200F, (ProcWord)&MapViewRelease, 0x00000000};
#pragma pop

#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_8029B084[54] = {0x00002003, (ProcWord)"E_SallyList", 0x0000201A, (ProcWord)&UnitListWaitPicture, 0x00072102, 0x000000C8, 0x0000100A, 0x0000200F, (ProcWord)&CtrlInfoHide, 0x00002004, (ProcWord)&UnitListClose, 0x0000200F, (ProcWord)&UnitListInit, 0x00011001, 0x0000201A, (ProcWord)&UnitListRowInput, 0x00031001, 0x0000201A, (ProcWord)&UnitListScrollDown, 0x0001100C, 0x00021001, 0x0000201A, (ProcWord)&UnitListScrollUp, 0x0001100C, 0x00041001, 0x0000201A, (ProcWord)&UnitListPageLeft, 0x0001100C, 0x00051001, 0x0000201A, (ProcWord)&UnitListPageRight, 0x0001100C, 0x00061001, 0x0000200F, (ProcWord)&UnitListToHeadings, 0x0000201A, (ProcWord)&UnitListHeadingInput, 0x0000200F, (ProcWord)&UnitListToRows, 0x0001100C, 0x00071001, 0x0000200F, (ProcWord)&UnitListOpenStatus, 0x0000100A, 0x0001100C, 0x00081001, 0x0000100A, 0x0000200F, (ProcWord)&UnitListBeginAnswered, 0x0001100C, 0x00001001, 0x00072102, 0x000000C8, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
// the class of the page with the skills
PORT_SECTION(".data") void * lbl_8029B15C[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListPageText, (void *)&UnitListSkillSortKey, (void *)&UnitListSkillHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListSkillDrawCell, (void *)&UnitListSkillSortMark};
#pragma pop

#pragma push
#pragma force_active on
// the class of the page with who it can talk to
PORT_SECTION(".data") void * lbl_8029B180[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListTalkText, (void *)&UnitListTalkSortKey, (void *)&UnitListTalkHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListTalkDrawCell, (void *)&UnitListTalkSortMark};
#pragma pop

#pragma push
#pragma force_active on
// the class of the page with the weapon ranks
PORT_SECTION(".data") void * lbl_8029B1A4[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListRankText, (void *)&UnitListRankSortKey, (void *)&UnitListRankHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListPageDrawCell, (void *)&UnitListRankSortMark};
#pragma pop

/* tu file UnitListRankText */
/* tu file UnitListRankSortKey */
#pragma push
/* tu file UnitListRankText */
#pragma push
char *RankGetLetter(u8 RANK);

#pragma force_active on
// the page of the weapon ranks
char *UnitListRankText(char *TEXT, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;

  switch (COLUMN) {
  case COLUMN_NAME:
    return NULL;
  case COLUMN_RANK(ITEM_KIND_SWORD):
    sprintf(TEXT, "%s", RankGetLetter(UnitGetWeaponRank(UNIT, ITEM_KIND_SWORD)));
    break;
  case COLUMN_RANK(ITEM_KIND_LANCE):
    sprintf(TEXT, "%s", RankGetLetter(UnitGetWeaponRank(UNIT, ITEM_KIND_LANCE)));
    break;
  case COLUMN_RANK(ITEM_KIND_AXE):
    sprintf(TEXT, "%s", RankGetLetter(UnitGetWeaponRank(UNIT, ITEM_KIND_AXE)));
    break;
  case COLUMN_RANK(ITEM_KIND_BOW):
    sprintf(TEXT, "%s", RankGetLetter(UnitGetWeaponRank(UNIT, ITEM_KIND_BOW)));
    break;
  case COLUMN_RANK(ITEM_KIND_FLAME):
    sprintf(TEXT, "%s", RankGetLetter(UnitGetWeaponRank(UNIT, ITEM_KIND_FLAME)));
    break;
  case COLUMN_RANK(ITEM_KIND_THUNDER):
    sprintf(TEXT, "%s", RankGetLetter(UnitGetWeaponRank(UNIT, ITEM_KIND_THUNDER)));
    break;
  case COLUMN_RANK(ITEM_KIND_WIND):
    sprintf(TEXT, "%s", RankGetLetter(UnitGetWeaponRank(UNIT, ITEM_KIND_WIND)));
    break;
  case COLUMN_RANK(ITEM_KIND_ROD):
    sprintf(TEXT, "%s", RankGetLetter(UnitGetWeaponRank(UNIT, ITEM_KIND_ROD)));
    break;
  }
  return TEXT;
}
#pragma pop

/* tu file UnitListRankSortKey */
#pragma push
#pragma force_active on
s32 UnitListRankSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;

  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case COLUMN_RANK(ITEM_KIND_SWORD):
    return UnitGetWeaponRank(UNIT, ITEM_KIND_SWORD);
  case COLUMN_RANK(ITEM_KIND_LANCE):
    return UnitGetWeaponRank(UNIT, ITEM_KIND_LANCE);
  case COLUMN_RANK(ITEM_KIND_AXE):
    return UnitGetWeaponRank(UNIT, ITEM_KIND_AXE);
  case COLUMN_RANK(ITEM_KIND_BOW):
    return UnitGetWeaponRank(UNIT, ITEM_KIND_BOW);
  case COLUMN_RANK(ITEM_KIND_FLAME):
    return UnitGetWeaponRank(UNIT, ITEM_KIND_FLAME);
  case COLUMN_RANK(ITEM_KIND_THUNDER):
    return UnitGetWeaponRank(UNIT, ITEM_KIND_THUNDER);
  case COLUMN_RANK(ITEM_KIND_WIND):
    return UnitGetWeaponRank(UNIT, ITEM_KIND_WIND);
  case COLUMN_RANK(ITEM_KIND_ROD):
    return UnitGetWeaponRank(UNIT, ITEM_KIND_ROD);
  }
  return 0;
}
#pragma pop
#pragma pop

/* tu file UnitListRankHelp */
/* tu file UnitListRankSortMark */
#pragma push
/* tu file UnitListRankHelp */
#pragma push
#pragma force_active on
char *UnitListRankHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_RANK(ITEM_KIND_SWORD):
    return "Mess_Help_list_SW";
  case COLUMN_RANK(ITEM_KIND_LANCE):
    return "Mess_Help_list_SP";
  case COLUMN_RANK(ITEM_KIND_AXE):
    return "Mess_Help_list_AX";
  case COLUMN_RANK(ITEM_KIND_BOW):
    return "Mess_Help_list_BW";
  case COLUMN_RANK(ITEM_KIND_FLAME):
    return "Mess_Help_list_FR";
  case COLUMN_RANK(ITEM_KIND_THUNDER):
    return "Mess_Help_list_TH";
  case COLUMN_RANK(ITEM_KIND_WIND):
    return "Mess_Help_list_WD";
  case COLUMN_RANK(ITEM_KIND_ROD):
    return "Mess_Help_list_Rod";
  case COLUMN_NAME:
  default:
    return "Mess_Help_list_Name";
  }
}
#pragma pop

/* tu file UnitListRankSortMark */
#pragma push
#pragma force_active on
void UnitListRankSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
    switch (COLUMN) {
    case COLUMN_NAME:
        *LEFT = 0;
        *TOP = 1;
        *RIGHT = 0x30;
        *BOTTOM = 0x14;
        return;
    case COLUMN_RANK(ITEM_KIND_SWORD):
        *LEFT = 0;
        *TOP = 0x1F4;
        *RIGHT = 0x30;
        *BOTTOM = 0x208;
        return;
    case COLUMN_RANK(ITEM_KIND_LANCE):
        *LEFT = 0;
        *TOP = 0x208;
        *RIGHT = 0x30;
        *BOTTOM = 0x21C;
        return;
    case COLUMN_RANK(ITEM_KIND_AXE):
        *LEFT = 0;
        *TOP = 0x21C;
        *RIGHT = 0x30;
        *BOTTOM = 0x230;
        return;
    case COLUMN_RANK(ITEM_KIND_BOW):
        *LEFT = 0;
        *TOP = 0x230;
        *RIGHT = 0x30;
        *BOTTOM = 0x244;
        return;
    case COLUMN_RANK(ITEM_KIND_FLAME):
        *LEFT = 0;
        *TOP = 0x244;
        *RIGHT = 0x30;
        *BOTTOM = 0x258;
        return;
    case COLUMN_RANK(ITEM_KIND_THUNDER):
        *LEFT = 0;
        *TOP = 0x258;
        *RIGHT = 0x30;
        *BOTTOM = 0x26C;
        return;
    case COLUMN_RANK(ITEM_KIND_WIND):
        *LEFT = 0;
        *TOP = 0x26C;
        *RIGHT = 0x30;
        *BOTTOM = 0x280;
        return;
    case COLUMN_RANK(ITEM_KIND_ROD):
        *LEFT = 0;
        *TOP = 0x280;
        *RIGHT = 0x30;
        *BOTTOM = 0x294;
        return;
    default:
        return;
    }
}
#pragma pop
#pragma pop

/* tu file UnitListLinkText */
#pragma push
#pragma opt_loop_invariants off

#ifdef PORT_GAME_SDK
char *strcat(char *, const char *);
#endif

#pragma force_active on
// the page of the unit it carries or is carried by, and of its states as icons
char *UnitListLinkText(char *TEXT, RowDA2C *ROW, s32 COLUMN) {
  char ICON[8];
  Unit802BB9C4 *UNIT = ROW->UNIT;
  Unit802BB9C4Status *STATES = &UNIT->ST;
  Unit802BB9C4 *OTHER;
  s32 i;
  switch (COLUMN) {
  case COLUMN_NAME:
    return NULL;
  case COLUMN_LINK:
    OTHER = UNIT->LINK;
    if (OTHER != NULL) {
      sprintf(TEXT, "%s", PersonGetName(OTHER->PERSON));
    } else {
      sprintf(TEXT, "\201|\201|\201|\201|");
    }
    break;
  case COLUMN_STATES:
    if (UnitStatesGetCount(STATES) == 0) {
      sprintf(TEXT, "\201|\201|\201|\201|");
    } else {
      sprintf(TEXT, "");
      for (i = 0; i < UnitStatesGetCount(STATES); i++) {
        sprintf(ICON, "#P%03X", UnitStatesGetIcon(STATES, i) - 1);
        strcat(TEXT, ICON);
      }
    }
    break;
  }
  return TEXT;
}
#pragma pop

/* tu file UnitListLinkSortKey */
#pragma push
#pragma force_active on
s32 UnitListLinkSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;
  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case COLUMN_LINK:
    return UNIT->LINK != NULL;
  case COLUMN_STATES:
    return UnitStatesGetCount(&UNIT->ST);
  }
  return 0;
}
#pragma pop

/* tu file UnitListLinkHelp */
#pragma push
#pragma force_active on
char *UnitListLinkHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_LINK:
    return "Mess_Help_list_Link";
  case COLUMN_STATES:
    return "Mess_Help_list_Cond";
  default:
    return "Mess_Help_list_Name";
  }
}
#pragma pop

/* tu file UnitListLinkSortMark */
#pragma push
#pragma force_active on
void UnitListLinkSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
  switch (COLUMN) {
  case COLUMN_NAME:
    *LEFT = 0;
    *TOP = 0;
    *RIGHT = 0x30;
    *BOTTOM = 0x14;
    break;
  case COLUMN_LINK:
    *LEFT = 0;
    *TOP = 0x1CC;
    *RIGHT = 0x30;
    *BOTTOM = 0x1E0;
    break;
  case COLUMN_STATES:
    *LEFT = 0;
    *TOP = 0x1E0;
    *RIGHT = 0x30;
    *BOTTOM = 0x1F4;
    break;
  }
}
#pragma pop

#pragma push
#pragma force_active on
// the class of the page with the unit it carries, and its states
PORT_SECTION(".data") void * lbl_8029B258[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListLinkText, (void *)&UnitListLinkSortKey, (void *)&UnitListLinkHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListPageDrawCell, (void *)&UnitListLinkSortMark};
#pragma pop

#pragma push
#pragma force_active on
// the class of the page with critical hits, range and body
PORT_SECTION(".data") void * lbl_8029B27C[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListCombatText, (void *)&UnitListCombatSortKey, (void *)&UnitListCombatHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListPageDrawCell, (void *)&UnitListCombatSortMark};
#pragma pop

/* tu file UnitListCombatText */
/* tu file UnitListCombatSortKey */
#pragma push
/* tu file UnitListCombatText */
#pragma push
s8 UnitGetMove(Unit802BB9C4 *UNIT);
s8 UnitGetBuild(void *UNIT);
s8 UnitGetWeight(void *UNIT);

#pragma force_active on
// the page of the critical hits, the range and the body
char *UnitListCombatText(char *TEXT, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;

  switch (COLUMN) {
  case COLUMN_NAME:
    return NULL;
  case COLUMN_CRITICAL:
    sprintf(TEXT, "%2d", ROW->CRITICAL);
    break;
  case COLUMN_CRITICAL_AVOID:
    sprintf(TEXT, "%2d", ROW->CRITICAL_AVOID);
    break;
  case COLUMN_RANGE:
    if (ROW->MIN_RANGE == 0) {
      sprintf(TEXT, "\201|\201|");
    } else if (ROW->MIN_RANGE != ROW->MAX_RANGE) {
      sprintf(TEXT, "%d-%d", ROW->MIN_RANGE, ROW->MAX_RANGE);
    } else {
      sprintf(TEXT, "%2d", ROW->MIN_RANGE);
    }
    break;
  case COLUMN_MOVE:
    sprintf(TEXT, "%2d", UnitGetMove(UNIT));
    break;
  case COLUMN_BUILD:
    sprintf(TEXT, "%2d", UnitGetBuild(UNIT));
    break;
  case COLUMN_WEIGHT:
    sprintf(TEXT, "%2d", UnitGetWeight(UNIT));
    break;
  }
  return TEXT;
}
#pragma pop

/* tu file UnitListCombatSortKey */
#pragma push
#pragma force_active on
s32 UnitListCombatSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;

  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case COLUMN_CRITICAL:
    return ROW->CRITICAL;
  case COLUMN_CRITICAL_AVOID:
    return ROW->CRITICAL_AVOID;
  case COLUMN_RANGE:
    return ROW->MIN_RANGE + ROW->MAX_RANGE * 100;
  case COLUMN_MOVE:
    return UnitGetMove(UNIT);
  case COLUMN_BUILD:
    return UnitGetBuild(UNIT);
  case COLUMN_WEIGHT:
    return UnitGetWeight(UNIT);
  }
  return 0;
}
#pragma pop
#pragma pop

/* tu file UnitListCombatHelp */
#pragma push
#pragma force_active on
char *UnitListCombatHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_CRITICAL:
    return "Mess_Help_list_Crit";
  case COLUMN_CRITICAL_AVOID:
    return "Mess_Help_list_CritAvo";
  case COLUMN_RANGE:
    return "Mess_Help_list_Range";
  case COLUMN_MOVE:
    return "Mess_Help_list_Move";
  case COLUMN_BUILD:
    return "Mess_Help_list_Build";
  case COLUMN_WEIGHT:
    return "Mess_Help_list_Weight";
  }
  return "Mess_Help_list_Name";
}
#pragma pop

/* tu file UnitListCombatSortMark */
#pragma push
#pragma force_active on
void UnitListCombatSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
    switch (COLUMN) {
    case COLUMN_NAME:
        *LEFT = 0;
        *TOP = 0;
        *RIGHT = 0x30;
        *BOTTOM = 0x14;
        return;
    case COLUMN_CRITICAL:
        *LEFT = 0;
        *TOP = 0x154;
        *RIGHT = 0x30;
        *BOTTOM = 0x168;
        return;
    case COLUMN_CRITICAL_AVOID:
        *LEFT = 0;
        *TOP = 0x168;
        *RIGHT = 0x30;
        *BOTTOM = 0x17C;
        return;
    case COLUMN_RANGE:
        *LEFT = 0;
        *TOP = 0x17C;
        *RIGHT = 0x30;
        *BOTTOM = 0x190;
        return;
    case COLUMN_MOVE:
        *LEFT = 0;
        *TOP = 0x190;
        *RIGHT = 0x30;
        *BOTTOM = 0x1A4;
        return;
    case COLUMN_BUILD:
        *LEFT = 0;
        *TOP = 0x1A4;
        *RIGHT = 0x30;
        *BOTTOM = 0x1B8;
        return;
    case COLUMN_WEIGHT:
        *LEFT = 0;
        *TOP = 0x1B8;
        *RIGHT = 0x30;
        *BOTTOM = 0x1CC;
        return;
    default:
        return;
    }
}
#pragma pop

/* tu file UnitListWeaponText */
#pragma push
#include "game/proto/item_accessors.h"

#pragma force_active on
// the page of the weapon in hand
char *UnitListWeaponText(char *TEXT, RowDA2C *ROW, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_NAME:
    return NULL;
  case COLUMN_WEAPON:
    if (ROW->WEAPON == NULL) {
      sprintf(TEXT, "\201|\201|\201|\201|");
    } else {
      sprintf(TEXT, "%s", ItemGetName(ROW->WEAPON));
    }
    break;
  case COLUMN_ATTACK:
    if (ROW->ATTACK == 0) {
      sprintf(TEXT, "\201|\201|", ROW->ATTACK);
    } else {
      sprintf(TEXT, "%3d", ROW->ATTACK);
    }
    break;
  case COLUMN_HIT:
    if (ROW->HIT == 0) {
      sprintf(TEXT, "\201|\201|", ROW->HIT);
    } else {
      sprintf(TEXT, "%3d", ROW->HIT);
    }
    break;
  case COLUMN_AVOID:
    sprintf(TEXT, "%3d", ROW->AVOID);
    break;
  }
  return TEXT;
}
#pragma pop

/* tu file UnitListWeaponSortKey */
#pragma push
#pragma force_active on
s32 UnitListWeaponSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;
  ItemRec *WEAPON;

  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case COLUMN_WEAPON:
    WEAPON = ROW->WEAPON;
    if (WEAPON == NULL) {
      return 0;
    }
    return WEAPON->uidx;
  case COLUMN_ATTACK:
    return ROW->ATTACK;
  case COLUMN_HIT:
    return ROW->HIT;
  case COLUMN_AVOID:
    return ROW->AVOID;
  }
  return 0;
}
#pragma pop

/* tu file UnitListWeaponHelp */
#pragma push
#pragma force_active on
char *UnitListWeaponHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_WEAPON:
    return "Mess_Help_list_Equip";
  case COLUMN_ATTACK:
    return "Mess_Help_list_At";
  case COLUMN_HIT:
    return "Mess_Help_list_Hit";
  case COLUMN_AVOID:
    return "Mess_Help_list_Avo";
  default:
    return "Mess_Help_list_Name";
  }
}
#pragma pop

/* tu file UnitListWeaponSortMark */
#pragma push
#pragma force_active on
void UnitListWeaponSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
  switch (COLUMN) {
  case COLUMN_NAME:
    *LEFT = 0;
    *TOP = 0;
    *RIGHT = 0x30;
    *BOTTOM = 0x14;
    break;
  case COLUMN_WEAPON:
    *LEFT = 0;
    *TOP = 0x104;
    *RIGHT = 0x40;
    *BOTTOM = 0x118;
    break;
  case COLUMN_ATTACK:
    *LEFT = 0;
    *TOP = 0x118;
    *RIGHT = 0x30;
    *BOTTOM = 0x12C;
    break;
  case COLUMN_HIT:
    *LEFT = 0;
    *TOP = 0x12C;
    *RIGHT = 0x30;
    *BOTTOM = 0x140;
    break;
  case COLUMN_AVOID:
    *LEFT = 0;
    *TOP = 0x140;
    *RIGHT = 0x30;
    *BOTTOM = 0x154;
    break;
  }
}
#pragma pop

#pragma push
#pragma force_active on
// the class of the page with the weapon in hand
PORT_SECTION(".data") void * lbl_8029B2F4[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListWeaponText, (void *)&UnitListWeaponSortKey, (void *)&UnitListWeaponHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListPageDrawCell, (void *)&UnitListWeaponSortMark};
#pragma pop

/* tu file UnitListStatsText */
/* tu file UnitListStatsSortKey */
/* tu file UnitListStatsHelp */
/* tu file UnitListStatsSortMark */
#pragma push
char *UnitListStatsText(char *TEXT, RowDA2C *ROW, s32 COLUMN);
s32 UnitListStatsSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN);
char *UnitListStatsHelp(void *PAGE, s32 COLUMN);
void UnitListStatsSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM);

#pragma push
#pragma force_active on
// the class of the page with the stats
PORT_SECTION(".data") void * lbl_8029B318[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListStatsText, (void *)&UnitListStatsSortKey, (void *)&UnitListStatsHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListPageDrawCell, (void *)&UnitListStatsSortMark};
#pragma pop

/* tu file UnitListStatsText */
#pragma push
s8 UnitGetStr(void *UNIT);
s8 UnitGetMpow(void *UNIT);
s8 UnitGetTech(void *UNIT);
s8 UnitGetQuick(void *UNIT);
s8 UnitGetLuck(void *UNIT);
s8 UnitGetDef(void *UNIT);
s8 UnitGetMdef(void *UNIT);

// a stat at its limit is green
static inline void print_stat(char *TEXT, s32 LIMIT, s32 STAT) {
  if (STAT >= LIMIT) {
    sprintf(TEXT, "%s%2d%s", "#C22", STAT, "#c");
  } else {
    sprintf(TEXT, "%2d", STAT);
  }
}

#pragma force_active on
// the page of the stats
char *UnitListStatsText(char *TEXT, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;
  const Unit802BB9C4Class *CLASS = UNIT->CLASS;
  switch (COLUMN) {
  case COLUMN_NAME:
    return NULL;
  case STAT_STRENGTH:
    print_stat(TEXT, CLASS->CAPS[STAT_STRENGTH], UnitGetStr(UNIT));
    break;
  case STAT_MAGIC:
    print_stat(TEXT, CLASS->CAPS[STAT_MAGIC], UnitGetMpow(UNIT));
    break;
  case STAT_SKILL:
    print_stat(TEXT, CLASS->CAPS[STAT_SKILL], UnitGetTech(UNIT));
    break;
  case STAT_SPEED:
    print_stat(TEXT, CLASS->CAPS[STAT_SPEED], UnitGetQuick(UNIT));
    break;
  case STAT_LUCK:
    print_stat(TEXT, LUCK_CAP, UnitGetLuck(UNIT));
    break;
  case STAT_DEFENSE:
    print_stat(TEXT, CLASS->CAPS[STAT_DEFENSE], UnitGetDef(UNIT));
    break;
  case STAT_RESISTANCE:
    print_stat(TEXT, CLASS->CAPS[STAT_RESISTANCE], UnitGetMdef(UNIT));
    break;
  }
  return TEXT;
}
#pragma pop

/* tu file UnitListStatsSortKey */
#pragma push
#pragma force_active on
s32 UnitListStatsSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;

  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case STAT_STRENGTH:
    return UnitGetStr(UNIT);
  case STAT_MAGIC:
    return UnitGetMpow(UNIT);
  case STAT_SKILL:
    return UnitGetTech(UNIT);
  case STAT_SPEED:
    return UnitGetQuick(UNIT);
  case STAT_LUCK:
    return UnitGetLuck(UNIT);
  case STAT_DEFENSE:
    return UnitGetDef(UNIT);
  case STAT_RESISTANCE:
    return UnitGetMdef(UNIT);
  }
  return 0;
}
#pragma pop

/* tu file UnitListStatsHelp */
#pragma push
#pragma force_active on
char *UnitListStatsHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
    case STAT_STRENGTH:
      return "Mess_Help_list_Str";
    case STAT_MAGIC:
      return "Mess_Help_list_Mpow";
    case STAT_SKILL:
      return "Mess_Help_list_Tech";
    case STAT_SPEED:
      return "Mess_Help_list_Quick";
    case STAT_LUCK:
      return "Mess_Help_list_Luck";
    case STAT_DEFENSE:
      return "Mess_Help_list_Def";
    case STAT_RESISTANCE:
      return "Mess_Help_list_Mdef";
  }
  return "Mess_Help_list_Name";
}
#pragma pop

/* tu file UnitListStatsSortMark */
#pragma push
#pragma force_active on
void UnitListStatsSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
    switch (COLUMN) {
    case COLUMN_NAME:
        *LEFT = 0;
        *TOP = 0;
        *RIGHT = 0x30;
        *BOTTOM = 0x14;
        return;
    case STAT_STRENGTH:
        *LEFT = 0;
        *TOP = 0x78;
        *RIGHT = 0x30;
        *BOTTOM = 0x8C;
        return;
    case STAT_MAGIC:
        *LEFT = 0;
        *TOP = 0x8C;
        *RIGHT = 0x30;
        *BOTTOM = 0xA0;
        return;
    case STAT_SKILL:
        *LEFT = 0;
        *TOP = 0xA0;
        *RIGHT = 0x30;
        *BOTTOM = 0xB4;
        return;
    case STAT_SPEED:
        *LEFT = 0;
        *TOP = 0xB4;
        *RIGHT = 0x30;
        *BOTTOM = 0xC8;
        return;
    case STAT_LUCK:
        *LEFT = 0;
        *TOP = 0xC8;
        *RIGHT = 0x30;
        *BOTTOM = 0xDC;
        return;
    case STAT_DEFENSE:
        *LEFT = 0;
        *TOP = 0xDC;
        *RIGHT = 0x30;
        *BOTTOM = 0xF0;
        return;
    case STAT_RESISTANCE:
        *LEFT = 0;
        *TOP = 0xF0;
        *RIGHT = 0x30;
        *BOTTOM = 0x104;
        return;
    default:
        return;
    }
}
#pragma pop

#pragma force_active on
// the class of the page with class, level and hp
PORT_SECTION(".data") void * lbl_8029B3BC[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListStatusText, (void *)&UnitListStatusSortKey, (void *)&UnitListStatusHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListPageDrawCell, (void *)&UnitListStatusSortMark};
#pragma pop

/* tu file UnitListStatusText */
#pragma push
s8 UnitGetMaxHP(Unit802BB9C4 *UNIT);

#pragma force_active on
// the page of the class, the level and the hp
char *UnitListStatusText(char *TEXT, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;
  s8 MAX_HP;

  switch (COLUMN) {
  case COLUMN_NAME:
    return NULL;
  case COLUMN_CLASS:
    return (char *)ClassGetName(UNIT->CLASS);
  case COLUMN_LEVEL:
    sprintf(TEXT, "%2d", UNIT->SLEVEL);
    break;
  case COLUMN_EXP:
    if (UnitGetExp(UNIT) == EXP_NONE) {
      sprintf(TEXT, "\201|\201|");
    } else {
      sprintf(TEXT, "%2d", UnitGetExp(UNIT));
    }
    break;
  case COLUMN_HP:
    sprintf(TEXT, "%2d", UNIT->HP);
    break;
  case COLUMN_MAX_HP:
    MAX_HP = UnitGetMaxHP(UNIT);
    if (MAX_HP >= UNIT->CLASS->CAPS[STAT_HP]) {
      sprintf(TEXT, "/%s%2d%s", "#C22", MAX_HP, "#c");
    } else {
      sprintf(TEXT, "/%2d", MAX_HP);
    }
    break;
  }
  return TEXT;
}
#pragma pop

/* tu file UnitListStatusSortKey */
#pragma push
#pragma force_active on
s32 UnitListStatusSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;

  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case COLUMN_CLASS:
    return -UNIT->CLASS->INDEX;
  case COLUMN_LEVEL:
    return UNIT->SLEVEL;
  case COLUMN_EXP:
    return UnitGetExp(UNIT);
  case COLUMN_HP:
    return UNIT->HP;
  case COLUMN_MAX_HP:
    return UnitGetMaxHP(UNIT);
  }
  return 0;
}
#pragma pop

/* tu file UnitListStatusHelp */
#pragma push
#pragma force_active on
char *UnitListStatusHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_CLASS:
    return "Mess_Help_list_Class";
  case COLUMN_LEVEL:
    return "Mess_Help_list_LV";
  case COLUMN_EXP:
    return "Mess_Help_list_EXP";
  case COLUMN_HP:
    return "Mess_Help_list_HP";
  case COLUMN_MAX_HP:
    return "Mess_Help_list_MHP";
  default:
    return "Mess_Help_list_Name";
  }
}
#pragma pop

/* tu file UnitListStatusSortMark */
#pragma push
#pragma force_active on
void UnitListStatusSortMark(void *PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
    switch (COLUMN) {
    case COLUMN_NAME:
        *LEFT = 0;
        *TOP = 0;
        *RIGHT = 0x30;
        *BOTTOM = 0x14;
        break;
    case COLUMN_CLASS:
        *LEFT = 0;
        *TOP = 0x14;
        *RIGHT = 0x30;
        *BOTTOM = 0x28;
        break;
    case COLUMN_LEVEL:
        *LEFT = 0;
        *TOP = 0x28;
        *RIGHT = 0x30;
        *BOTTOM = 0x3C;
        break;
    case COLUMN_EXP:
        *LEFT = 0;
        *TOP = 0x3C;
        *RIGHT = 0x30;
        *BOTTOM = 0x50;
        break;
    case COLUMN_HP:
        *LEFT = 0;
        *TOP = 0x50;
        *RIGHT = 0x30;
        *BOTTOM = 0x64;
        break;
    case COLUMN_MAX_HP:
        *LEFT = 0;
        *TOP = 0x64;
        *RIGHT = 0x30;
        *BOTTOM = 0x78;
        break;
    }
}
#pragma pop

/* tu file UnitListAnimationText */
#pragma push
#pragma force_active on
// the page of the options screen, with the battle animation
char *UnitListAnimationText(char *TEXT, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;
  switch (COLUMN) {
  case COLUMN_NAME:
    return NULL;
  case COLUMN_CLASS:
    return (char *)ClassGetName(UNIT->CLASS);
  case COLUMN_ANIMATION:
    if (!(UNIT->FLAGS & UNIT_NO_ANIMATION)) {
      sprintf(TEXT, "#C13%s", MessageGet("MCFG_ON"));
    } else {
      sprintf(TEXT, "%s", MessageGet("MCFG_OFF"));
    }
    return TEXT;
  }
  return NULL;
}
#pragma pop

/* tu file UnitListAnimationSortKey */
#pragma push
#pragma force_active on
s32 UnitListAnimationSortKey(void *PAGE, RowDA2C *ROW, s32 COLUMN) {
  Unit802BB9C4 *UNIT = ROW->UNIT;
  switch (COLUMN) {
  case COLUMN_NAME:
    return -UNIT->PERSON->LIST_ORDER;
  case COLUMN_CLASS:
    return -UNIT->CLASS->INDEX;
  case COLUMN_ANIMATION:
    return !(UNIT->FLAGS & UNIT_NO_ANIMATION);
  }
  return 0;
}
#pragma pop

/* tu file UnitListAnimationHelp */
#pragma push
#pragma force_active on
char *UnitListAnimationHelp(void *PAGE, s32 COLUMN) {
  switch (COLUMN) {
  case COLUMN_CLASS:
    return "Mess_Help_list_Class";
  case COLUMN_ANIMATION:
    return "Mess_Help_list_Anim";
  default:
    return "Mess_Help_list_Name";
  }
}
#pragma pop
void UnitListAnimationSortMark(s32 PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM);
#pragma push
#pragma force_active on
// the class of the page with the battle animation
PORT_SECTION(".data") void * lbl_8029B3E0[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListAnimationText, (void *)&UnitListAnimationSortKey, (void *)&UnitListAnimationHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListPageDrawCell, (void *)&UnitListAnimationSortMark};
#pragma pop

#pragma push
#pragma force_active on
// the class all pages have in common
PORT_SECTION(".data") void * lbl_8029B404[9] = {(void *)0x00000000, (void *)0x00000000, (void *)&UnitListPageText, (void *)&UnitListPageSortKey, (void *)&UnitListPageHelp, (void *)&UnitListPageDrawTitle, (void *)&UnitListPageDrawHeadings, (void *)&UnitListPageDrawCell, (void *)&UnitListPageSortMark};
#pragma pop
PORT_C_END

#ifndef __MWERKS__
struct DrawerDA2CMethods {
  char *(*TEXT)(char *, RowDA2C *, s32);
  s32 (*SORT)(void *, RowDA2C *, s32);
  char *(*HELP)(void *, s32);
  void (*BOUNDS)(void *, s32, s32 *, s32 *, s32 *, s32 *);
};

static void animation_page_bounds(void *, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
  UnitListAnimationSortMark(0, COLUMN, LEFT, TOP, RIGHT, BOTTOM);
}

// by UnitListPage
static const DrawerDA2CMethods PAGE_METHODS[] = {
  {UnitListStatusText, UnitListStatusSortKey, UnitListStatusHelp, UnitListStatusSortMark},
  {UnitListStatsText, UnitListStatsSortKey, UnitListStatsHelp, UnitListStatsSortMark},
  {UnitListWeaponText, UnitListWeaponSortKey, UnitListWeaponHelp, UnitListWeaponSortMark},
  {UnitListCombatText, UnitListCombatSortKey, UnitListCombatHelp, UnitListCombatSortMark},
  {UnitListLinkText, UnitListLinkSortKey, UnitListLinkHelp, UnitListLinkSortMark},
  {UnitListRankText, UnitListRankSortKey, UnitListRankHelp, UnitListRankSortMark},
  {UnitListTalkText, UnitListTalkSortKey, UnitListTalkHelp, UnitListTalkSortMark},
  {NULL, UnitListSkillSortKey, UnitListSkillHelp, UnitListSkillSortMark},
  {UnitListAnimationText, UnitListAnimationSortKey, UnitListAnimationHelp, animation_page_bounds},
};

const char *DrawerDA2C::v0(RowDA2C *ROW, s32 COLUMN) {
  return PAGE_METHODS[PAGE].TEXT == NULL ? NULL : PAGE_METHODS[PAGE].TEXT(TEXT, ROW, COLUMN);
}

s32 DrawerDA2C::v1(RowDA2C *ROW, s32 COLUMN) {
  return PAGE_METHODS[PAGE].SORT(this, ROW, COLUMN);
}

sptr DrawerDA2C::v2(s32 COLUMN) {
  return (sptr)PAGE_METHODS[PAGE].HELP(this, COLUMN);
}

void DrawerDA2C::v3(void *IMAGE, f32 X, f32 Y) {
  UnitListPageDrawTitle(this, (sptr)IMAGE, X, Y);
}

void DrawerDA2C::v4(void *IMAGE, f32 X, f32 Y) {
  UnitListPageDrawHeadings(this, (sptr)IMAGE, X, Y);
}

void DrawerDA2C::v5(RowDA2C *ROW, s32 COLOR, s32 COLUMN, f32 X, f32 Y) {
  if (PAGE == PAGE_SKILLS) {
    UnitListSkillDrawCell(this, ROW, X, Y);
    return;
  }
  const char *CELL = v0(ROW, COLUMN);
  if (CELL == NULL) return;

  Gfx2DStateBegin();
  Gfx2DStateTransform(X + COLUMN_X[COLUMN], Y, K_300, K_1);
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateAlpha(0xFF);
  port_gfx2d_state_action(port_gfx2d_801316F0, NULL);
  Gfx2DStateEnd();
  TextQueueStyled(0, 0, (u8)COLOR, 1, 0, CELL, K_1, K_0);
}

void DrawerDA2C::v6(s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
  PAGE_METHODS[PAGE].BOUNDS(this, COLUMN, LEFT, TOP, RIGHT, BOTTOM);
}
#endif
