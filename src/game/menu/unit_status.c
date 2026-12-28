#include "m2c/m2c_prelude.h"
#include "game/menu/unit_window_draw.h"
#include "game/system/ease_types.h"
#include "game/menu/unit_status_script.h"
#include "game/save/system_record.h"
#include "game/menu/unit_status_strings.h"
#include "game/menu/unit_help_places.h"
#include "game/menu/unit_status_work.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"
#include "game/unit/support_bonus.h"
#include "game/model/node.h"
#include "game/map/game_state.h"
#include "game/menu/help_window_record.h"
#include "game/battle/battle_record.h"
#include "game/item/item_record.h"
#include "game/map/map_grids.h"
#include "game/unit/skill_ids.h"
#include "game/unit/unit_animation_ids.h"
#include "game/unit/unit_ids.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/ai_functions.h"
#include "game/proto/map_is_playable.h"
#include "game/proto/person_get_yell_level.h"
#include "game/proto/unit_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/proto/map_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/battle_functions.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/proto/unit_stats.h"
#include "game/proto/affinity.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/GActor.h"
#include "game/proto/GAnim.h"
#include "game/proto/face.h"
#include "game/proto/unit_status.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/arena.h"
#include "game/proto/skill_text.h"
#include "game/proto/sound_manager.h"
#include "game/proto/help_window.h"
#include "game/proto/battle_set_up_for_status.h"
#ifndef __MWERKS__
#include "game/proto/icon_sheet.h"
#endif

#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int sprintf(char *, const char *, ...);
#endif

#pragma force_active off
#pragma push
#pragma force_active on
// how far DrawCapacityDial moves its discs up and down. 3 and 6 pixels as words
PORT_SECTION(".rodata") const u32 lbl_802756C8[9] = {
  0x00000000, 0x40400000, 0x00000000, 0xC0400000, 0x00000000, 0x40C00000, 0x00000000, 0xC0C00000, 0x00000000
};
#pragma pop

/* tu file DrawHintLine */
#pragma push
#pragma force_active on
// draws the line of button hints at the bottom of the screen
void DrawHintLine(void *TEXT, s32 AT_LEFT) {
  draw_hint_line((char *)TEXT, AT_LEFT);
}
#pragma pop

/* tu file WindowDrawBonus */
#pragma push
#pragma force_active on
// draws how much a value is raised or lowered
void WindowDrawBonus(f32 X, f32 Y, s32 BONUS) {
  DrawBonusDigits(BONUS, X, Y);
}
#pragma pop

/* tu file DrawTitle */
#pragma push
// as draw_plain_picture, but with the numbers of the other files, because the literals of this one have a fixed place
static inline void draw_shared_picture(f32 X, f32 Y, s32 PICTURE) {
  ResFixA *HEADER;
  f32 HEIGHT;
  f32 WIDTH;
  f32 U;
  f32 V;
  ResFixHdr *PICTURES;
  GXColor COLOR;
  f32 LEFT;

  HEADER = picture_header(lbl_803757BC, PICTURE);
  HEIGHT = (f32) HEADER->height * K_1;
  WIDTH = (f32) HEADER->width * K_1;
  COLOR = *TextColorGet(TEXT_WHITE);
  PICTURES = xinfo_pictures();
  HEADER = picture_header(PICTURES, PICTURE);
  U = (f32) HEADER->width;
  V = (f32) HEADER->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(PICTURES, PICTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(K_0);
  LEFT = X;
  Gfx2DSetCorner1(LEFT, Y, K_0, K_0);
  Gfx2DSetCorner2(LEFT + WIDTH, Y + HEIGHT, U, V);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

#pragma opt_common_subs off
// how long the strip behind a title is
static inline f32 title_width(char *TITLE, f32 MIN_WIDTH) {
  f32 WIDTH = MIN_WIDTH;
  if (MIN_WIDTH <= K_10 + (f32) TextWidth(TITLE, -1, K_1)) {
    WIDTH = K_10 + (f32) TextWidth(TITLE, -1, K_1);
  }
  return WIDTH;
}
#pragma force_active on
// draws a title as draw_title of unit_window_draw.h does, for the windows of other files. COLOR is a TextColor
void DrawTitle(char *TITLE, u8 COLOR, f32 X, f32 Y, f32 MIN_WIDTH) {
  f32 WIDTH;
  WIDTH = title_width(TITLE, MIN_WIDTH);
  use_plain();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, WIDTH, K_18);
  Gfx2DSetOtherCorners();
  Gfx2DSetColor(0, 0, 0, 0xFF);
  Gfx2DEndDraw();
  draw_shared_picture(X + WIDTH, Y, XINFO_TITLE_END);
  move_depth(K_MINUS_1);
  use_text();
  TextQueueStyled(K_10 + X, Y - K_3, COLOR, 0, 0, TITLE, K_1, K_0);
  move_depth(K_1);
}
#pragma pop

// the panels for the windows of other files

/* tu file WindowDrawCapacityDial */
#pragma push
#pragma force_active on
void WindowDrawCapacityDial(s32 CAPACITY, f32 X, f32 Y, f32 USED) {
  DrawCapacityDial(CAPACITY, X, Y, USED);
}
#pragma pop

/* tu file WindowDrawBattleValues */
#pragma push
#pragma force_active on
void WindowDrawBattleValues(void *SIDE, u8 NEEDS_WEAPON, f32 X, f32 Y) {
  DrawBattleValues((Battle8033AEACSide *)SIDE, NEEDS_WEAPON, X, Y);
}
#pragma pop

/* tu file WindowDrawGreyPanel */
#pragma push
#pragma force_active on
void WindowDrawGreyPanel(GXColor *COLOR, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  GXColor PANEL_COLOR;

  PANEL_COLOR = *COLOR;
  DrawGreyPanel(&PANEL_COLOR, X, Y, WIDTH, HEIGHT);
}
#pragma pop

/* tu file WindowDrawItemsPanel */
#pragma push
#pragma force_active on
void WindowDrawItemsPanel(u8 ALPHA, u8 COLORS, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  DrawItemsPanel(ALPHA, COLORS, X, Y, WIDTH, HEIGHT);
}
#pragma pop

/* tu file WindowDrawTwigsPanel */
#pragma push
#pragma force_active on
void WindowDrawTwigsPanel(u8 ALPHA, u8 COLORS, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT) {
  DrawTwigsPanel(ALPHA, COLORS, X, Y, WIDTH, HEIGHT);
}
#pragma pop

/* tu file WindowDrawPanel */
#pragma push
#pragma force_active on
void WindowDrawPanel(u8 ALPHA, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT, u8 COLORS) {
  DrawPanel(ALPHA, COLORS, X, Y, WIDTH, HEIGHT);
}
#pragma pop

/* tu file UnitStatusOpen */
#pragma push
#pragma force_active on
// opens the unit window. PARENT stands still until it is closed. FLAGS as in Disp8008A00C
void UnitStatusOpen(void *UNIT, void *PARENT, s32 FLAGS) {
  UnitStatusProc *PROC = PROC_VIEW_OF(UnitStatusProc, ProcStartBlocking(lbl_802938E4, PARENT));
  PROC->W.UNIT = (Unit802BB9C4 *)UNIT;
  PROC->W.FLAGS = FLAGS;
  SFXPlay(XINFO_STR_SOUND_INFO_WINDOW_OPEN1, 100);
}
#pragma pop

// how many frames the pages and the window take to slide
#define XINFO_SLIDE_FRAMES 7
#define SLIDE(WINDOW, FROM, TO) Ease(EASE_OUT_2, (FROM), (TO), XINFO_SLIDE_FRAMES - (WINDOW)->FRAMES_LEFT, K_7)

/* tu file UnitStatusUnitIn */
#pragma push
#pragma force_active on
// another unit, the second half: the window with the new one slides in from below or above and gets solid
void UnitStatusUnitIn(void *PROC) {
  Disp8008A00C *WINDOW = ((UnitStatusProc *)PROC)->W.DISPLAY;
  s8 ALPHA;

  WINDOW->FRAMES_LEFT--;
  if (WINDOW->STEP == 1) {
    WINDOW->HEAD_Y = SLIDE(WINDOW, K_140, K_40);
    WINDOW->PAGE_Y = SLIDE(WINDOW, K_239, K_139);
  } else {
    WINDOW->HEAD_Y = SLIDE(WINDOW, K_MINUS_60, K_40);
    WINDOW->PAGE_Y = SLIDE(WINDOW, K_39, K_139);
  }
  WINDOW->HEAD_X = K_32;
  WINDOW->PAGE_X = K_31;
  ALPHA = SLIDE(WINDOW, K_0, K_255);
  WINDOW->PAGE_ALPHA = ALPHA;
  WINDOW->HEAD_ALPHA = ALPHA;
  if (WINDOW->FRAMES_LEFT <= 0) {
    ProcWake(PROC);
  }
}
#pragma pop

/* tu file UnitStatusChangeUnit */
#pragma push
#pragma force_active on
// another unit, between the halves: finds the next or the last one of its army, or the one it carries or is carried by, and works
// out what the window shows of it
void UnitStatusChangeUnit(UnitStatusProc *PROC) {
  Disp8008A00C *WINDOW;
  Unit802BB9C4 *UNIT;
  UnitList802D4744 *ARMY;
  s32 COUNT;

  WINDOW = PROC->W.DISPLAY;
  if (WINDOW->STEP == 1) {
    do {
      UNIT = WINDOW->UNIT;
      if (UNIT->NEXT != NULL) {
        WINDOW->UNIT = UNIT->NEXT;
      } else if (WINDOW->FLAGS & XINFO_WHOLE_ARMY) {
        // behind the last unit on the map come the absent ones, and the other way round
        ARMY = (UnitList802D4744 *)UNIT->GROUP;
        switch (ARMY->kind) {
        case FACTION_PLAYER:
          if (lbl_802D4744[FACTION_ABSENT].first != NULL) {
            WINDOW->UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first;
          } else {
            WINDOW->UNIT = (Unit802BB9C4 *)ARMY->first;
          }
          break;
        case FACTION_ABSENT:
          if (lbl_802D4744[FACTION_PLAYER].first != NULL) {
            WINDOW->UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first;
          } else {
            WINDOW->UNIT = (Unit802BB9C4 *)ARMY->first;
          }
          break;
        default:
          WINDOW->UNIT = (Unit802BB9C4 *)ARMY->first;
          break;
        }
      } else {
        WINDOW->UNIT = (Unit802BB9C4 *)((UnitList802D4744 *)UNIT->GROUP)->first;
      }
      UNIT = WINDOW->UNIT;
      if (!(UNIT->FLAGS & UNIT_IN_FOG) && !(UNIT->FLAGS & 0x80) && !(UNIT->FLAGS & (UNIT_DEAD | UNIT_BENCHED)) && MapIsPlayable(&lbl_802D49F8, UNIT->X, UNIT->Y)) {
        break;
      }
    } while (!(WINDOW->FLAGS & XINFO_WHOLE_ARMY));
  } else if (WINDOW->STEP == -1) {
    do {
      UNIT = WINDOW->UNIT;
      if (UNIT->PREV != NULL) {
        WINDOW->UNIT = UNIT->PREV;
      } else if (WINDOW->FLAGS & XINFO_WHOLE_ARMY) {
        ARMY = (UnitList802D4744 *)UNIT->GROUP;
        switch (ARMY->kind) {
        case FACTION_PLAYER:
          if (lbl_802D4744[FACTION_ABSENT].last != NULL) {
            WINDOW->UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].last;
          } else {
            WINDOW->UNIT = (Unit802BB9C4 *)ARMY->last;
          }
          break;
        case FACTION_ABSENT:
          if (lbl_802D4744[FACTION_PLAYER].last != NULL) {
            WINDOW->UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].last;
          } else {
            WINDOW->UNIT = (Unit802BB9C4 *)ARMY->last;
          }
          break;
        default:
          WINDOW->UNIT = (Unit802BB9C4 *)ARMY->last;
          break;
        }
      } else {
        WINDOW->UNIT = (Unit802BB9C4 *)((UnitList802D4744 *)UNIT->GROUP)->last;
      }
      UNIT = WINDOW->UNIT;
      if (!(UNIT->FLAGS & UNIT_IN_FOG) && !(UNIT->FLAGS & 0x80) && !(UNIT->FLAGS & (UNIT_DEAD | UNIT_BENCHED)) && MapIsPlayable(&lbl_802D49F8, UNIT->X, UNIT->Y)) {
        break;
      }
    } while (!(WINDOW->FLAGS & XINFO_WHOLE_ARMY));
  } else {
    WINDOW->UNIT = WINDOW->UNIT->LINK;
  }
  if (WINDOW->FACE != NULL) {
    StillFaceClose(WINDOW->FACE);
  }
  WINDOW->FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(UnitGetSmallPortrait(WINDOW->UNIT), 0));
  if (WINDOW->MODEL != NULL) {
    ActorDelete((struct GNode *)WINDOW->MODEL);
  }
  WINDOW->MODEL = GActorCreate();
  WINDOW->MODEL->parent = (GNode *)&WINDOW->UNIT->SPR;
  WINDOW->MODEL->flags |= NODE_DEPTH_WRITTEN | NODE_NO_CALLBACKS | NODE_WRITES_ALPHA | NODE_UNLIT;
  WINDOW->MODEL->ANIMATION = AnimLoad(UnitGetAnimPath((Unit802BB9C4 *)WINDOW->UNIT, UNIT_ANIM_WAIT));
  ActorPrepare((Obj__34_8005EB40 *)WINDOW->MODEL);
  BattleSetUpForStatus(&lbl_8033AEAC, WINDOW->UNIT, -1);
  // the states it is in, by their icons, and how many turns each still lasts
  UNIT = WINDOW->UNIT;
  WINDOW->STATE_ICONS[4] = WINDOW->STATE_ICONS[3] = WINDOW->STATE_ICONS[2] = WINDOW->STATE_ICONS[1] = WINDOW->STATE_ICONS[0] = -1;
  COUNT = 0;
  if (UNIT->ST.POISON) {
    WINDOW->STATE_ICONS[0] = STATE_ICON_POISON;
    COUNT = 1;
    WINDOW->STATE_TURNS[0] = UNIT->ST.POISON;
  }
  if (UNIT->ST.SLEEP) {
    WINDOW->STATE_ICONS[COUNT] = STATE_ICON_SLEEP;
    WINDOW->STATE_TURNS[COUNT] = UNIT->ST.SLEEP;
    COUNT++;
  }
  if (UNIT->ST.SILENCE) {
    WINDOW->STATE_ICONS[COUNT] = STATE_ICON_SILENCE;
    WINDOW->STATE_TURNS[COUNT] = UNIT->ST.SILENCE;
    COUNT++;
  }
  if (UNIT->ST.SHOCK) {
    WINDOW->STATE_ICONS[COUNT] = STATE_ICON_SHOCK;
    WINDOW->STATE_TURNS[COUNT] = UNIT->ST.SHOCK;
    COUNT++;
  }
  if (UNIT->ST.PARALYSE) {
    WINDOW->STATE_ICONS[COUNT] = STATE_ICON_PARALYSE;
    WINDOW->STATE_TURNS[COUNT] = UNIT->ST.PARALYSE;
  }
  UnitStatusFindSkills(WINDOW);
  WINDOW->FRAMES_LEFT = XINFO_SLIDE_FRAMES;
}
#pragma pop

/* tu file UnitStatusUnitOut */
#pragma push
#pragma force_active on
// another unit, the first half: the window slides up or down and fades out
void UnitStatusUnitOut(void *PROC) {
  Disp8008A00C *WINDOW = ((UnitStatusProc *)PROC)->W.DISPLAY;
  s8 ALPHA;

  WINDOW->FRAMES_LEFT--;
  if (WINDOW->STEP == 1) {
    WINDOW->HEAD_Y = SLIDE(WINDOW, K_40, K_MINUS_60);
    WINDOW->PAGE_Y = SLIDE(WINDOW, K_139, K_39);
  } else {
    WINDOW->HEAD_Y = SLIDE(WINDOW, K_40, K_140);
    WINDOW->PAGE_Y = SLIDE(WINDOW, K_139, K_239);
  }
  WINDOW->HEAD_X = K_32;
  WINDOW->PAGE_X = K_31;
  ALPHA = SLIDE(WINDOW, K_255, K_0);
  WINDOW->PAGE_ALPHA = ALPHA;
  WINDOW->HEAD_ALPHA = ALPHA;
  if (WINDOW->FRAMES_LEFT <= 0) {
    ProcWake(PROC);
  }
}
#pragma pop

/* tu file UnitStatusUnitOutInit */
#pragma push
#pragma force_active on
void UnitStatusUnitOutInit(void *PROC) {
  ((UnitStatusProc *)PROC)->W.DISPLAY->FRAMES_LEFT = XINFO_SLIDE_FRAMES;
}
#pragma pop

/* tu file UnitStatusPageIn */
#pragma push
#pragma force_active on
// another page, the second half: it slides in from the right or the left. the upper part of the window stays
void UnitStatusPageIn(void *PROC) {
  Disp8008A00C *WINDOW = ((UnitStatusProc *)PROC)->W.DISPLAY;

  WINDOW->FRAMES_LEFT--;
  if (WINDOW->STEP == 1) {
    WINDOW->PAGE_X = SLIDE(WINDOW, K_231, K_31);
  } else {
    WINDOW->PAGE_X = SLIDE(WINDOW, K_MINUS_169, K_31);
  }
  WINDOW->PAGE_Y = K_139;
  WINDOW->PAGE_ALPHA = SLIDE(WINDOW, K_0, K_255);
  if (WINDOW->FRAMES_LEFT <= 0) {
    ProcWake((Proc802B0BB8 *)PROC);
  }
}
#pragma pop

/* tu file UnitStatusChangePage */
#pragma push
#pragma force_active on
// another page, between the halves. behind the third comes the first again
void UnitStatusChangePage(void *PROC) {
  Disp8008A00C *WINDOW = ((UnitStatusProc *)PROC)->W.DISPLAY;
  if (WINDOW->STEP == 1) {
    WINDOW->PAGE = WINDOW->PAGE + 1;
    if ((s8) WINDOW->PAGE > 2) {
      WINDOW->PAGE = 0;
    }
  } else {
    WINDOW->PAGE = WINDOW->PAGE - 1;
    if ((s8) WINDOW->PAGE < 0) {
      WINDOW->PAGE = 2;
    }
  }
  WINDOW->FRAMES_LEFT = XINFO_SLIDE_FRAMES;
}
#pragma pop

/* tu file UnitStatusPageOut */
#pragma push
#pragma force_active on
// another page, the first half: the old one slides out to the other side
void UnitStatusPageOut(void *PROC) {
  Disp8008A00C *WINDOW;

  WINDOW = ((UnitStatusProc *)PROC)->W.DISPLAY;
  WINDOW->FRAMES_LEFT--;
  if (WINDOW->STEP == 1) {
    WINDOW->PAGE_X = SLIDE(WINDOW, K_31, K_MINUS_169);
  } else {
    WINDOW->PAGE_X = SLIDE(WINDOW, K_31, K_231);
  }
  WINDOW->PAGE_Y = K_139;
  WINDOW->PAGE_ALPHA = SLIDE(WINDOW, K_255, K_0);
  if (WINDOW->FRAMES_LEFT <= 0) {
    ProcWake(PROC);
  }
}
#pragma pop

/* tu file UnitStatusPageOutInit */
#pragma push
#pragma force_active on
void UnitStatusPageOutInit(void *PROC) {
  ((UnitStatusProc *)PROC)->W.DISPLAY->FRAMES_LEFT = XINFO_SLIDE_FRAMES;
}
#pragma pop

/* tu file UnitStatusShowHelp */
#pragma push
#pragma pool_strings on
// mwcc takes (box, x, y, text), the same registers as the real (box, text, x, y). the host ABI orders registers by position
#ifdef __MWERKS__
#define SHOW_HELP(X, Y, TEXT) (*(void (*)(Help8033AD68 *, f32, f32, char *))&HelpGoToText)(&lbl_8033AD68, X, Y, (char *)(TEXT))
#else
#define SHOW_HELP(X, Y, TEXT) HelpGoToText(&lbl_8033AD68, (u8 *)(TEXT), X, Y)
#endif

#pragma force_active on
// moves the help to a place of the page and gives it the text for what is there
void UnitStatusShowHelp(Disp8008A00C *WINDOW, Ent80293038 *PLACE) {
  char KEY[0x20];
  u8 KIND;

  KIND = PLACE->KIND;
  if (KIND >= XINFO_HELP_STATE && KIND <= XINFO_HELP_STATE + XINFO_STATES - 1) {
    {
    s32 i = KIND - XINFO_HELP_STATE;
    switch (WINDOW->STATE_ICONS[i]) {
    case STATE_ICON_POISON:
      strcpy(KEY, XINFO_STR_MH_CPOISON);
      break;
    case STATE_ICON_PARALYSE:
      strcpy(KEY, XINFO_STR_MH_CPARA);
      break;
    case STATE_ICON_SLEEP:
      strcpy(KEY, XINFO_STR_MH_CSLEEP);
      break;
    case STATE_ICON_SILENCE:
      strcpy(KEY, XINFO_STR_MH_CSILENCE);
      break;
    case STATE_ICON_SHOCK:
      strcpy(KEY, XINFO_STR_MH_CSHOCK);
      break;
    default:
      KEY[0] = 0;
      break;
    }
    }
    SHOW_HELP(PLACE->X, PLACE->Y, KEY);
  } else if (KIND >= XINFO_HELP_ITEM && KIND <= XINFO_HELP_ITEM + XINFO_ITEMS - 1) {
    HelpGoToItem(&lbl_8033AD68, UnitGetItemChecked(WINDOW->UNIT, KIND - XINFO_HELP_ITEM), PLACE->X, PLACE->Y);
  } else if (KIND >= XINFO_HELP_SKILL && KIND <= XINFO_HELP_SKILL + XINFO_SKILLS - 1) {
    s32 i = KIND - XINFO_HELP_SKILL;
    // outside of japan the two skills of the class stand further to the right (UnitStatusDrawSkills)
    if (SYSTEM_RECORD.lang != LANGUAGE_JAPANESE && KIND >= XINFO_HELP_SKILL && KIND <= XINFO_HELP_SKILL + 1) {
      SHOW_HELP(K_24 + PLACE->X, PLACE->Y, SkillGetHelp(WINDOW->SKILLS[i]));
    } else {
      SHOW_HELP(PLACE->X, PLACE->Y, SkillGetHelp(WINDOW->SKILLS[i]));
    }
  } else if (KIND == XINFO_HELP_RANKS) {
    if (WINDOW->UNIT->CLASS->KINDS & CLASS_IS_HUMAN) {
      SHOW_HELP(PLACE->X, PLACE->Y, XINFO_STR_MH_WL);
    } else {
      SHOW_HELP(PLACE->X, PLACE->Y - K_9, XINFO_STR_MH_BLV);
    }
  } else if (KIND == XINFO_HELP_PERSON) {
    SHOW_HELP(PLACE->X, PLACE->Y, PersonGetHelp(WINDOW->UNIT->PERSON));
  } else if (KIND == XINFO_HELP_CLASS) {
    SHOW_HELP(PLACE->X, PLACE->Y, ClassGetHelp(WINDOW->UNIT->CLASS));
  } else {
    SHOW_HELP(PLACE->X, PLACE->Y, PLACE->KEY);
  }
}
#pragma pop

/* tu file UnitStatusFindSkills */
#pragma push
#pragma use_lmw_stmw on

Tbl80375488 *SkillSetFind(void *SKILLS, u8 SKILL);

// a skill that takes nothing of the capacity, one the unit was born with
static inline u8 is_inborn(Tbl80375488 *SKILL) {
  u8 INBORN = 0;
  if (SKILL->ICON != 0 && SKILL->COST == 0) {
    INBORN = 1;
  }
  return INBORN;
}

#pragma force_active on
// fills SKILLS: up to two of the class, then the unit's own that its class doesn't have, the inborn ones first. skills without an
// icon are never shown
void UnitStatusFindSkills(Disp8008A00C *WINDOW) {
  Tbl80375488 *CLASS_SKILL_3;
  Disp8008A00C *CLASS_PLACE;
  Disp8008A00C *LEARNED_PLACE;
  Disp8008A00C *INBORN_PLACE;
  Tbl80375488 *LEARNED;
  s32 INBORN_COUNT;
  s32 k;
  s32 j;
  Tbl80375488 *OF_CLASS;
  s32 i;
  s32 ID;
  Tbl80375488 *CLASS_SKILL;
  Tbl80375488 *INBORN;
  s32 LEARNED_ID;

  WINDOW->SKILLS[0] = NULL;
  WINDOW->SKILLS[1] = NULL;
  CLASS_PLACE = WINDOW;
  WINDOW->SKILLS[2] = NULL;
  WINDOW->SKILLS[3] = NULL;
  WINDOW->SKILLS[4] = NULL;
  WINDOW->SKILLS[5] = NULL;
  WINDOW->SKILLS[6] = NULL;
  WINDOW->SKILLS[7] = NULL;
  for (i = 0; i < SKILL_COUNT; i++) {
    OF_CLASS = SkillSetFind(WINDOW->UNIT->CLASS->SKILL_BYTES, i);
    if (OF_CLASS != NULL && OF_CLASS->ICON != 0) {
      CLASS_PLACE->SKILLS[0] = OF_CLASS;
      CLASS_PLACE = (Disp8008A00C *)((u8 *)CLASS_PLACE + sizeof(Tbl80375488 *));
    }
  }
  INBORN_COUNT = 0;
  INBORN_PLACE = WINDOW;
  for (ID = 0; ID < SKILL_COUNT; ID++) {
    INBORN = SkillSetFind(WINDOW->UNIT->SKILLS, ID);
    if (INBORN != NULL && INBORN->ICON != 0) {
      for (j = 0; j < SKILL_COUNT; j++) {
        CLASS_SKILL = SkillSetFind(WINDOW->UNIT->CLASS->SKILL_BYTES, j);
        if (CLASS_SKILL != NULL && (PORT_BPTR(char, INBORN->SID) == PORT_BPTR(char, CLASS_SKILL->SID) || !is_inborn(INBORN))) {
          break;
        }
      }
      if (j == SKILL_COUNT) {
        INBORN_PLACE->SKILLS[2] = INBORN;
        INBORN_PLACE = (Disp8008A00C *)((u8 *)INBORN_PLACE + sizeof(Tbl80375488 *));
        INBORN_COUNT++;
      }
    }
  }
  LEARNED_PLACE = (Disp8008A00C *)((u8 *)WINDOW + INBORN_COUNT * sizeof(Tbl80375488 *));
  for (LEARNED_ID = 0; LEARNED_ID < SKILL_COUNT; LEARNED_ID++) {
    LEARNED = SkillSetFind(WINDOW->UNIT->SKILLS, LEARNED_ID);
    if (LEARNED != NULL && LEARNED->ICON != 0) {
      for (k = 0; k < SKILL_COUNT; k++) {
        CLASS_SKILL_3 = SkillSetFind(WINDOW->UNIT->CLASS->SKILL_BYTES, k);
        if (CLASS_SKILL_3 != NULL && (PORT_BPTR(char, LEARNED->SID) == PORT_BPTR(char, CLASS_SKILL_3->SID) || is_inborn(LEARNED))) {
          break;
        }
      }
      if (k == SKILL_COUNT) {
        LEARNED_PLACE->SKILLS[2] = LEARNED;
        LEARNED_PLACE = (Disp8008A00C *)((u8 *)LEARNED_PLACE + sizeof(Tbl80375488 *));
      }
    }
  }
}
#pragma pop

/* tu file UnitStatusEnd */
#pragma push
#pragma force_active on
// the window closes: the cursor goes to the unit it showed last, and the page is kept for the next time
void UnitStatusEnd(UnitStatusProc *PROC) {
  Disp8008A00C *WINDOW = PROC->W.DISPLAY;

  UnitPutCursorOn(WINDOW->UNIT, 1);
  lbl_8033A708.STATUS_PAGE = WINDOW->PAGE;
  lbl_8033A708.STATUS_UNIT = WINDOW->UNIT;
  if (WINDOW->FACE != NULL) {
    StillFaceClose(WINDOW->FACE);
  }
  if (WINDOW->MODEL != NULL) {
    ActorDelete(WINDOW->MODEL);
  }
  ArenaFree((u8 *)WINDOW);
}
#pragma pop

/* tu file UnitStatusDrawSupports */
#pragma push
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on

#ifdef __MWERKS__
void IconSheetDraw(void *SHEET, s32 X, s32 Y, u8 ICON);
#include "game/gfx/icon_sheet_class.h"
#endif

void UnitStatusDrawSupports_pad(void) {
  MessageGet("\202\310\202\265");
  MessageGet("\203v\203\214\203C\203\204\201[");
  MessageGet("\202b\202o");
  MessageGet("-");
  MessageGet("C");
  MessageGet("B");
  MessageGet("A");
  MessageGet("\223\372\226{\214\352");
  MessageGet("English");
  MessageGet("German");
  MessageGet("French");
  MessageGet("Spanish");
  MessageGet("Italian");
  MessageGet("Dutch");
  MessageGet("");
  MessageGet("D_");
  MessageGet("F_");
  MessageGet("S_");
  MessageGet("I_");
  MessageGet("_D");
  MessageGet("_F");
  MessageGet("_S");
  MessageGet("_I");
  MessageGet("MH_IDO");
  MessageGet("MH_WEIGHT");
  MessageGet("MH_LINK");
  MessageGet("MH_COND");
  MessageGet("MH_Xface");
  MessageGet("MH_LV");
  MessageGet("MH_EX");
  MessageGet("MH_HP");
  MessageGet("MH_STR");
  MessageGet("MH_MPOW");
  MessageGet("MH_TECH");
  MessageGet("MH_QUICK");
  MessageGet("MH_LUCK");
  MessageGet("MH_DEF");
  MessageGet("MH_MDEF");
  MessageGet("MH_ATK");
  MessageGet("MH_CRIT");
  MessageGet("MH_SFX");
  MessageGet("MH_HIT");
  MessageGet("MH_CRIAVO");
  MessageGet("MH_AVO");
  MessageGet("MH_RNG");
  MessageGet("MH_BUILD");
  MessageGet("MH_XTYPE");
  MessageGet("MH_SKILLCP");
  MessageGet("MH_DIV");
  MessageGet("MH_BIO");
  MessageGet("MH_SUP");
  MessageGet("MH_SUPC");
  MessageGet("MH_AS");
  MessageGet("E_Xinfo");
  MessageGet("SFX_SYS_INFO_WINDOW_OPEN1");
  MessageGet("MH_CPOISON");
  MessageGet("MH_CPARA");
  MessageGet("MH_CSLEEP");
  MessageGet("MH_CSILENCE");
  MessageGet("MH_CSHOCK");
  MessageGet("MH_WL");
  MessageGet("MH_BLV");
  MessageGet("SFX_SYS_INFO_WINDOW_MOVE1");
  MessageGet("#P036");
  MessageGet("MD_PAGE");
  MessageGet(" #P02A");
  MessageGet("MD_HLP");
  MessageGet(" #P028");
  MessageGet("MD_RTN");
  MessageGet(" #P035");
  MessageGet("MD_NXTCHA");
  MessageGet(" #P027");
  MessageGet("MD_LNKCHA");
  MessageGet("ML_C");
  MessageGet("ML_B");
  MessageGet("ML_A");
}

#pragma opt_common_subs off
#pragma force_active on
// the third page's list of the units it has a support with: affinity, name and level
void UnitStatusDrawSupports(const Disp8008A00C *WINDOW) {
  Unit802BB9C4Person *PERSON;
  f32 TEXT_Y;
  register f32 NAME_X;
  u8 LANGUAGE;
  register u8 AFFINITY;
  register f32 LEVEL_X;
  int ROW;
  f32 ICON_X;
  f32 TOP;
  const char *LEVEL;
  Unit802BB9C4 *UNIT;
  register f32 Y;
  register f32 ICON_TOP;
  register f32 X;
  s32 i;
  f32 AFFINITY_X;

  X = K_281 + WINDOW->PAGE_X;
  Y = K_93 + WINDOW->PAGE_Y;
  UNIT = WINDOW->UNIT;
  DrawTwigsPanel(PANEL_ALPHA, 0, X, Y, K_264, K_164);
  move_depth(K_MINUS_1);
  TOP = K_10 + Y;
  i = 0;
  ICON_TOP = K_11 + Y;
  ROW = 0;
  for (; i < UnitGetSupportPartnerCount(UNIT); i++) {
    void *PARTNER = UnitGetSupportPartnerUnit(UNIT, i);
    if (PARTNER == NULL) {
      continue;
    }
    PERSON = ((Unit802BB9C4 *)PARTNER)->PERSON;
    AFFINITY = PERSON->AFFINITY;
    use_text();
    LEVEL = NULL;
    switch ((u8)PersonGetYellLevel(UNIT, i)) {
    case 1:
      LEVEL = "ML_C";
      break;
    case 2:
      LEVEL = "ML_B";
      break;
    case 3:
      LEVEL = "ML_A";
      break;
    }
    if (LEVEL == NULL) {
      continue;
    }
    LANGUAGE = SYSTEM_RECORD.lang;
    if (LANGUAGE == LANGUAGE_JAPANESE) {
      AFFINITY_X = K_15;
      NAME_X = K_85;
      LEVEL_X = K_200;
      ICON_X = K_45;
    } else if ((u8)(s8)LANGUAGE == LANGUAGE_FRENCH) {
      AFFINITY_X = K_10;
      NAME_X = K_121;
      LEVEL_X = K_236;
      ICON_X = K_92;
    } else {
      AFFINITY_X = K_15;
      NAME_X = K_121;
      LEVEL_X = K_236;
      ICON_X = K_89;
    }
    TextQueueStyled(X + AFFINITY_X, TEXT_Y = TOP + ROW, TEXT_GREEN, 1, 0, AffinityGetName(AFFINITY), K_1, K_0);
    TextQueueStyled(X + NAME_X, TEXT_Y, TEXT_WHITE, 1, 0, PersonGetName(PERSON), K_1, K_0);
    TextQueueStyled(X + LEVEL_X, TEXT_Y, TEXT_WHITE, 1, 0, MessageGet(LEVEL), K_1, K_0);
    IconSheetDraw(lbl_802FA7E8, X + ICON_X, ICON_TOP + ROW, AffinityGetIcon(AFFINITY));
    ROW += 30;
  }
  move_depth(K_1);
}
#pragma pop

/* tu file UnitStatusDrawBonus */
#pragma push
// puts a bonus into TEXT, with a plus when there is one. gives the TextColor for it
static inline u8 bonus_text(char *TEXT, s32 BONUS) {
  u8 COLOR;
  if (BONUS > 0) {
    sprintf(TEXT, XINFO_STR_PLUS_NUMBER, BONUS);
    COLOR = TEXT_DARK_GREEN;
  } else {
    sprintf(TEXT, XINFO_STR_NUMBER, BONUS);
    COLOR = TEXT_BLACK;
  }
  return COLOR;
}

#pragma opt_common_subs off
#pragma force_active on
// the third page's panel with what the supports nearby add now: attack and defense, below them hit and avoid
void UnitStatusDrawBonus(const Disp8008A00C *WINDOW) {
  f32 X;
  f32 Y;
  s32 LEFT;
  s32 RIGHT;
  s32 TOP;
  s32 BOTTOM;
  s16 WIDTH;
  Bonus8003BA74 BONUS;

  X = K_281 + WINDOW->PAGE_X;
  Y = WINDOW->PAGE_Y;
  UnitGetSupportBonus(&lbl_8033AEAC, &BONUS);
  draw_shared_picture(X, Y, XINFO_PANEL_BONUS);
  move_depth(K_MINUS_1);
  use_text();
  {
    char TEXT[16];
    u8 COLOR = bonus_text(TEXT, BONUS.ATTACK);
    WIDTH = TextWidth(TEXT, -1, K_1);
    LEFT = (s32) (K_125 + X) + 0x10;
    TOP = (s32) (K_14 + Y);
    TextQueueStyled(LEFT - WIDTH / 2, TOP, COLOR, 0, 0, TEXT, K_1, K_0);
  }
  {
    char TEXT[16];
    u8 COLOR = bonus_text(TEXT, BONUS.DEFENSE);
    WIDTH = TextWidth(TEXT, -1, K_1);
    RIGHT = (s32) (K_207 + X) + 0x10;
    TextQueueStyled(RIGHT - WIDTH / 2, TOP, COLOR, 0, 0, TEXT, K_1, K_0);
  }
  {
    char TEXT[16];
    u8 COLOR = bonus_text(TEXT, BONUS.HIT);
    WIDTH = TextWidth(TEXT, -1, K_1);
    BOTTOM = (s32) (K_45 + Y);
    TextQueueStyled(LEFT - WIDTH / 2, BOTTOM, COLOR, 0, 0, TEXT, K_1, K_0);
  }
  {
    char TEXT[16];
    u8 COLOR = bonus_text(TEXT, BONUS.AVOID);
    WIDTH = TextWidth(TEXT, -1, K_1);
    TextQueueStyled(RIGHT - WIDTH / 2, BOTTOM, COLOR, 0, 0, TEXT, K_1, K_0);
  }
  move_depth(K_1);
}
#pragma pop

/* tu file UnitStatusDrawOrder */
#pragma push
u8 UnitTstSkill(void *SKILLS, u8 SKILL);

#pragma force_active on
// the third page's line with the order the unit follows, or for the leader the orders of both armies: "order: halt"
void UnitStatusDrawOrder(Disp8008A00C *WINDOW) {
  u8 *ORDER;
  u8 *OWN_ORDER;
  u8 *PARTNER_ORDER;
  f32 X;
  f32 Y;
  char TEXT[0x20];
  u16 WIDTH;

  Y = K_216 + WINDOW->PAGE_Y;
  X = WINDOW->PAGE_X;
  ORDER = WINDOW->UNIT->ORDER_ARMY;
  OWN_ORDER = BMGetOrder((*(u8 (*)[])&(*(u8 (*)[])&lbl_8033A708)), FACTION_PLAYER);
  PARTNER_ORDER = BMGetOrder((*(u8 (*)[])&(*(u8 (*)[])&lbl_8033A708)), FACTION_BROTHER);
  DrawPanel(PANEL_ALPHA, 0, X, Y, K_274, K_41);
  move_depth(K_MINUS_1);
  use_text();
  if (UnitTstSkill(WINDOW->UNIT->SKILLS, SID_HERO)) {
    if (ArmyOrderIsAllowed(OWN_ORDER)) {
      strcpy(TEXT, MessageGet(XINFO_STR_MD_ORDER));
      if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
        strcat(TEXT, XINFO_STR_WIDE_COLON);
      } else {
        strcat(TEXT, XINFO_STR_COLON);
      }
      strcat(TEXT, ArmyOrderDescribe(OWN_ORDER));
      TextQueueStyled(X + (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE ? K_24 : K_12), K_8 + Y, TEXT_WHITE, 1, 0, TEXT, K_1, K_0);
    }
    if (ArmyOrderIsAllowed(PARTNER_ORDER)) {
      strcpy(TEXT, MessageGet(XINFO_STR_MD_DEMAND));
      if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
        strcat(TEXT, XINFO_STR_WIDE_COLON);
      } else {
        strcat(TEXT, XINFO_STR_COLON);
      }
      strcat(TEXT, ArmyOrderDescribe(PARTNER_ORDER));
      TextQueueStyled(X + (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE ? K_142 : K_134), K_8 + Y, TEXT_WHITE, 1, 0, TEXT, K_1, K_0);
    }
  } else if (ArmyOrderIsAllowed(BMGetOrder((*(u8 (*)[])&(*(u8 (*)[])&lbl_8033A708)), WINDOW->UNIT->GROUP->FACTION))) {
    switch (WINDOW->UNIT->GROUP->FACTION) {
    case FACTION_PLAYER:
      strcpy(TEXT, MessageGet(XINFO_STR_MD_ORDER));
      break;
    case FACTION_BROTHER:
      strcpy(TEXT, MessageGet(XINFO_STR_MD_DEMAND));
      break;
    }
    if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
      strcat(TEXT, XINFO_STR_WIDE_COLON);
    } else {
      strcat(TEXT, XINFO_STR_COLON);
    }
    strcat(TEXT, MessageGet(ArmyGetOrderText(ORDER)));
    WIDTH = TextWidth(TEXT, -1, K_1);
    TextQueueStyled((K_137 + X) - (f32)(WIDTH / 2), K_8 + Y, TEXT_WHITE, 1, 0, TEXT, K_1, K_0);
  }
  move_depth(K_1);
}
#pragma pop

#pragma push
#pragma force_active on

// where the hand can go on each page while the help is open
Page80293038 lbl_80293038[3] = {
  // stats, battle values and items
  {{
    {352.0f, 50.0f, {-1, 2, 11, 1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_IDO},
    {440.0f, 50.0f, {-1, 2, 0, -1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_WEIGHT},
    {352.0f, 76.0f, {0, 3, 13, 1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_LINK},
    {352.0f, 102.0f, {2, 29, 14, 4}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_COND},
    {400.0f, 102.0f, {2, 29, 3, 5}, 0, XINFO_HELP_STATE, {0, 0}, 0},
    {426.0f, 102.0f, {2, 29, 4, 6}, 0, XINFO_HELP_STATE + 1, {0, 0}, 0},
    {452.0f, 102.0f, {2, 29, 5, 7}, 0, XINFO_HELP_STATE + 2, {0, 0}, 0},
    {478.0f, 102.0f, {2, 29, 6, 8}, 0, XINFO_HELP_STATE + 3, {0, 0}, 0},
    {504.0f, 102.0f, {2, 29, 7, -1}, 0, XINFO_HELP_STATE + 4, {0, 0}, 0},
    {250.0f, 104.0f, {-1, 19, 10, 0}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_XFACE},
    {90.0f, 46.0f, {-1, 11, -1, 9}, 0, XINFO_HELP_PERSON, {0, 0}, 0},
    {100.0f, 54.0f, {-1, 12, -1, 0}, 0, XINFO_HELP_CLASS, {0, 0}, 0},
    {100.0f, 76.0f, {11, 14, -1, 13}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_LV},
    {155.0f, 76.0f, {11, 14, 12, 2}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_EX},
    {100.0f, 102.0f, {12, 18, -1, 3}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_HP},
    {18.0f, 180.0f, {14, 16, -1, 19}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_STR},
    {18.0f, 205.0f, {15, 17, -1, 20}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_MPOW},
    {18.0f, 230.0f, {16, 22, -1, 21}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_TECH},
    {149.0f, 155.0f, {14, 19, 15, 29}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_QUICK},
    {149.0f, 180.0f, {18, 20, 15, 29}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_LUCK},
    {149.0f, 205.0f, {19, 21, 16, 29}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_DEF},
    {149.0f, 230.0f, {20, 25, 17, 29}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_MDEF},
    {18.0f, 294.0f, {17, 23, -1, 25}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_ATK},
    {18.0f, 326.0f, {22, 24, -1, 26}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_CRIT},
    {18.0f, 356.0f, {23, -1, -1, 26}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_SFX},
    {103.0f, 294.0f, {21, 26, 22, 27}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_HIT},
    {103.0f, 326.0f, {25, 24, 23, 28}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_CRIAVO},
    {182.0f, 294.0f, {21, 28, 25, 33}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_AVO},
    {182.0f, 326.0f, {27, 24, 26, 33}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_RNG},
    {310.0f, 153.0f, {3, 30, 18, -1}, 30, XINFO_HELP_ITEM, {0, 0}, 0},
    {310.0f, 181.0f, {29, 31, 19, -1}, 31, XINFO_HELP_ITEM + 1, {0, 0}, 0},
    {310.0f, 209.0f, {30, 32, 20, -1}, 32, XINFO_HELP_ITEM + 2, {0, 0}, 0},
    {310.0f, 237.0f, {31, 33, 21, -1}, 33, XINFO_HELP_ITEM + 3, {0, 0}, 0},
    {310.0f, 273.0f, {32, 34, 27, -1}, 34, XINFO_HELP_ITEM + 4, {0, 0}, 0},
    {310.0f, 301.0f, {33, 35, 27, -1}, 35, XINFO_HELP_ITEM + 5, {0, 0}, 0},
    {310.0f, 329.0f, {34, 36, 28, -1}, 36, XINFO_HELP_ITEM + 6, {0, 0}, 0},
    {310.0f, 357.0f, {35, -1, 24, -1}, 0, XINFO_HELP_ITEM + 7, {0, 0}, 0},
  }},
  // build, class, ranks or gauge, and skills
  {{
    {352.0f, 50.0f, {-1, 2, 11, 1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_IDO},
    {440.0f, 50.0f, {-1, 2, 0, -1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_WEIGHT},
    {352.0f, 76.0f, {0, 3, 13, 1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_LINK},
    {352.0f, 102.0f, {2, 19, 14, 4}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_COND},
    {400.0f, 102.0f, {2, 19, 3, 5}, 0, XINFO_HELP_STATE, {0, 0}, 0},
    {426.0f, 102.0f, {2, 19, 4, 6}, 0, XINFO_HELP_STATE + 1, {0, 0}, 0},
    {452.0f, 102.0f, {2, 19, 5, 7}, 0, XINFO_HELP_STATE + 2, {0, 0}, 0},
    {478.0f, 102.0f, {2, 19, 6, 8}, 0, XINFO_HELP_STATE + 3, {0, 0}, 0},
    {504.0f, 102.0f, {2, 19, 7, -1}, 0, XINFO_HELP_STATE + 4, {0, 0}, 0},
    {250.0f, 104.0f, {-1, 18, 10, 0}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_XFACE},
    {90.0f, 46.0f, {-1, 11, -1, 9}, 0, XINFO_HELP_PERSON, {0, 0}, 0},
    {100.0f, 54.0f, {-1, 12, -1, 0}, 0, XINFO_HELP_CLASS, {0, 0}, 0},
    {100.0f, 76.0f, {11, 14, -1, 13}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_LV},
    {155.0f, 76.0f, {11, 14, 12, 2}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_EX},
    {100.0f, 102.0f, {12, 15, -1, 3}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_HP},
    {18.0f, 147.0f, {14, 17, -1, 16}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_BUILD},
    {140.0f, 147.0f, {14, 17, 15, 18}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_XTYPE},
    {18.0f, 288.0f, {15, -1, -1, 18}, 0, XINFO_HELP_RANKS, {0, 0}, 0},
    {290.0f, 226.0f, {19, -1, 16, 21}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_SKILLCP},
    {300.0f, 170.0f, {3, 18, 16, 20}, 20, XINFO_HELP_SKILL, {0, 0}, 0},
    {419.0f, 170.0f, {3, 21, 19, -1}, 21, XINFO_HELP_SKILL + 1, {0, 0}, 0},
    {400.0f, 228.0f, {19, 22, 18, -1}, 22, XINFO_HELP_SKILL + 2, {0, 0}, 0},
    {400.0f, 260.0f, {21, 23, 18, -1}, 23, XINFO_HELP_SKILL + 3, {0, 0}, 0},
    {400.0f, 292.0f, {22, 24, 18, -1}, 24, XINFO_HELP_SKILL + 4, {0, 0}, 0},
    {400.0f, 324.0f, {23, 25, 18, -1}, 25, XINFO_HELP_SKILL + 5, {0, 0}, 0},
    {400.0f, 356.0f, {24, -1, 18, -1}, 18, XINFO_HELP_SKILL + 6, {0, 0}, 0},
    // the rest of the page is empty
  }},
  // affinity, biorhythm and supports
  {{
    {352.0f, 50.0f, {-1, 2, 11, 1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_IDO},
    {440.0f, 50.0f, {-1, 2, 0, -1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_WEIGHT},
    {352.0f, 76.0f, {0, 3, 13, 1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_LINK},
    {352.0f, 102.0f, {2, 17, 14, 4}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_COND},
    {400.0f, 102.0f, {2, 17, 3, 5}, 0, XINFO_HELP_STATE, {0, 0}, 0},
    {426.0f, 102.0f, {2, 17, 4, 6}, 0, XINFO_HELP_STATE + 1, {0, 0}, 0},
    {452.0f, 102.0f, {2, 17, 5, 7}, 0, XINFO_HELP_STATE + 2, {0, 0}, 0},
    {478.0f, 102.0f, {2, 17, 6, 8}, 0, XINFO_HELP_STATE + 3, {0, 0}, 0},
    {504.0f, 102.0f, {2, 17, 7, -1}, 0, XINFO_HELP_STATE + 4, {0, 0}, 0},
    {250.0f, 104.0f, {-1, 17, 10, 0}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_XFACE},
    {90.0f, 46.0f, {-1, 11, -1, 9}, 0, XINFO_HELP_PERSON, {0, 0}, 0},
    {100.0f, 54.0f, {-1, 12, -1, 0}, 0, XINFO_HELP_CLASS, {0, 0}, 0},
    {100.0f, 76.0f, {11, 14, -1, 13}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_LV},
    {155.0f, 76.0f, {11, 14, 12, 2}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_EX},
    {100.0f, 102.0f, {12, 15, -1, 3}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_HP},
    {18.0f, 147.0f, {14, 16, -1, 17}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_DIV},
    {18.0f, 190.0f, {15, 19, -1, 18}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_BIO},
    {300.0f, 156.0f, {3, 18, 15, -1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_SUP},
    {300.0f, 240.0f, {17, -1, 16, -1}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_SUPC},
    {18.0f, 365.0f, {16, -1, -1, 18}, 0, XINFO_HELP_TEXT, {0, 0}, XINFO_STR_MH_AS},
    // the rest of the page is empty
  }},
};
// the script of E_Xinfo. label 1 is another page, 2 another unit and 3 the end: what is there slides out, what comes next slides
// in from the other side
ProcWord lbl_802938E4[47] = {
  0x00002003, (ProcWord)(XINFO_STR_PROC_NAME), 0x00072102, 0x000000C8,
  0x00002004, (ProcWord)(UnitStatusEnd), 0x0000200F, (ProcWord)(UnitStatusInit),
  0x0000100A, 0x0000200F, (ProcWord)(MapViewHold), 0x0000200F,
  (ProcWord)(CtrlInfoHide), 0x00002005, (ProcWord)(UnitStatusDraw), 0x0000200F,
  (ProcWord)(MenuBackdropOpen), 0x00001001, 0x0000201A, (ProcWord)(UnitStatusInput),
  0x00011001, 0x0000200F, (ProcWord)(UnitStatusPageOutInit), 0x0000201A,
  (ProcWord)(UnitStatusPageOut), 0x0000200F, (ProcWord)(UnitStatusChangePage), 0x0000201A,
  (ProcWord)(UnitStatusPageIn), 0x0000100C, 0x00021001, 0x0000200F,
  (ProcWord)(UnitStatusUnitOutInit), 0x0000201A, (ProcWord)(UnitStatusUnitOut), 0x0000200F,
  (ProcWord)(UnitStatusChangeUnit), 0x0000201A, (ProcWord)(UnitStatusUnitIn), 0x0000100C,
  0x00031001, 0x00001104, 0x00072102, 0x000000C8,
  0x0000200F, (ProcWord)(MapViewRelease), 0x00000000,
};
#pragma pop
