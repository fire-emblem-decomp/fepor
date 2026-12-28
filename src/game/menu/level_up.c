#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/system/proc_record.h"
#include "game/event/face_work.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/menu/level_up_work.h"
#include "game/gfx/texture_palette.h"
#include "game/proto/level_up.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/class_get_name.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/unit_action.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/rect_xywh.h"
#include "game/unit/unit_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/system/pad_record.h"
#include "game/save/system_record.h"
#include "game/sound/sound_slots.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/battle_functions.h"
#include "game/proto/menu_functions.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\223\372\226{\214\352";
  P[5] = "English";
  P[6] = "German";
  P[7] = "French";
  P[8] = "Spanish";
  P[9] = "Italian";
  P[10] = "Dutch";
  P[11] = "";
  P[12] = "D_";
  P[13] = "F_";
  P[14] = "S_";
  P[15] = "I_";
  P[16] = "_D";
  P[17] = "_F";
  P[18] = "_S";
  P[19] = "_I";
  P[20] = "MP_HP";
  P[21] = "MP_STR";
  P[22] = "MP_MPOW";
  P[23] = "MP_TECH";
  P[24] = "MP_QUICK";
  P[25] = "MP_LUCK";
  P[26] = "MP_DEF";
  P[27] = "MP_MDEF";
  P[28] = "MP_BUILD";
  P[29] = "MP_IDO";
  P[30] = "E_LevelUp";
  P[31] = "E_ClsChg";
  P[32] = "SFX_SYS_CLASS_CHANGE1";
  P[33] = "SFX_SYS_PARAMETER_UP1";
  P[34] = "EID_STATUSUP";
  P[35] = "SFX_SYS_LV_UP1";
  P[36] = "EID_LEVELUP";
  P[37] = "EID_LEVELUP_GR";
  P[38] = "EID_LEVELUP_FR";
  P[39] = "EID_LEVELUP_SP";
  P[40] = "EID_LEVELUP_IT";
  P[41] = "BasesProc";
  P[42] = "SFX_FF_LEVEL_UP1";
  P[43] = "%d";
  P[44] = "MP_LV";
  P[45] = "window/level.tpl";
  P[46] = "PID_IKE";
  P[47] = "FID_L_IKE2";
  P[48] = "PID_VOKE";
  P[49] = "FID_L_VOKE2";
}
void ClassChangePanelUpdate(void *arg0);
void ClassChangePanelInit(void *arg0);
void LevelUpEnd(void *arg0);
void LevelUpUpdate(void *arg0);
void LevelUpShowWords(void *arg0);
void LevelUpLoadEffects(void);
void LevelPanelWaitLoaded(void *arg0);
extern void * lbl_802A1A50[];
static void tu_pool_lbl_80285D38(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\223\372\226{\214\352";
  P[5] = "English";
  P[6] = "German";
  P[7] = "French";
  P[8] = "Spanish";
  P[9] = "Italian";
  P[10] = "Dutch";
  P[11] = "";
  P[12] = "D_";
  P[13] = "F_";
  P[14] = "S_";
  P[15] = "I_";
  P[16] = "_D";
  P[17] = "_F";
  P[18] = "_S";
  P[19] = "_I";
}
#pragma pool_data off

static void SEED_801B59A4(f32 *P) {
  P[0] = 445.0f;
  P[1] = 0.0f;
  P[2] = 255.0f;
  P[3] = 15.0f;
  P[4] = 465.0f;
  P[5] = 10.0f;
  P[6] = 17.0f;
  P[7] = 37.0f;
  P[8] = 1.0f;
  P[9] = 51.0f;
  P[10] = 35.0f;
  P[11] = 14.0f;
  P[12] = 160.0f;
  P[13] = 2.0f;
  P[14] = 8.0f;
  P[15] = 608.0f;
  P[16] = 480.0f;
  P[17] = -1.0f;
}
static const u32 lbl_803794E0__raw = 0x43BE0000;

/* tu file ClassChangePanelOpen */
#pragma push
// tu pragma pool_data off

#pragma force_active on
// opens the class change panel for a unit whose class is about to change
void ClassChangePanelOpen(sptr UNIT, void *PARENT) {
  LevelPanelProc *PROCESS = PROC_VIEW_OF(LevelPanelProc, ProcStartBlocking(lbl_802A1AF0, (void *)PARENT));
  PROCESS->W.PANEL = (LevelPanelData *)ArenaAlloc(sizeof(LevelPanelData), "", 0);
  PROCESS->W.PANEL->UNIT = (Unit802BB9C4 *)UNIT;
  PROCESS->W.PANEL->CLASS_CHANGE = 1;
}
#pragma pop

/* tu file LevelUpOpen */
#pragma push
#pragma force_active on
// opens the level up panel. the unit still has its old level and stats
void LevelUpOpen(Unit802BB9C4 *UNIT, void *PARENT) {
  LevelPanelProc *PROCESS = PROC_VIEW_OF(LevelPanelProc, ProcStartBlocking(lbl_802A1AAC, (void *)PARENT));
  PROCESS->W.PANEL = (LevelPanelData *)ArenaAlloc(sizeof(LevelPanelData), "", 0);
  PROCESS->W.PANEL->UNIT = UNIT;
  PROCESS->W.PANEL->CLASS_CHANGE = 0;
}
#pragma pop

/* tu file ClassChangePanelEnd */
#pragma push
void CacheRelease(void *);

#pragma force_active on
// the end of the class change panel
void ClassChangePanelEnd(void *PROCESS) {
  LevelPanelData *PANEL = ((LevelPanelProc *)PROCESS)->W.PANEL;
  if (PANEL->TEXTURE) {
    CacheRelease(PANEL->TEXTURE);
  }
  ArenaFree((u8 *)PANEL);
}
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") void * lbl_802A1A50[10] = {(void *)"MP_HP", (void *)"MP_STR", (void *)"MP_MPOW", (void *)"MP_TECH", (void *)"MP_QUICK", (void *)"MP_LUCK", (void *)"MP_DEF", (void *)"MP_MDEF", (void *)"MP_BUILD", (void *)"MP_IDO"};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") s16 lbl_802A1A78[10] = {20, 20, 20, 20, 162, 162, 162, 162, 20, 162};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") s16 lbl_802A1A8C[10] = {24, 56, 88, 120, 24, 56, 88, 120, 153, 153};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") u8 lbl_802A1AA0[12] = {0, 1, 2, 3, 8, 4, 5, 6, 7, 9, 0, 0};
#pragma pop

s32 vm__pldone(void);
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_802A1AAC[17] = {0x00002003, (ProcWord)"E_LevelUp", 0x0000100A, 0x0000200F, (ProcWord)&LevelUpLoadEffects, 0x00002015, (ProcWord)&vm__pldone, 0x0000200F, (ProcWord)&LevelUpShowWords, 0x00002004, (ProcWord)&LevelUpEnd, 0x0000201A, (ProcWord)&LevelPanelWaitLoaded, 0x0078100A, 0x0000201A, (ProcWord)&LevelUpUpdate, 0x00000000};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_802A1AF0[12] = {0x00002003, (ProcWord)"E_ClsChg", 0x0000100A, 0x0000200F, (ProcWord)&ClassChangePanelInit, 0x00002004, (ProcWord)&ClassChangePanelEnd, 0x0000201A, (ProcWord)&LevelPanelWaitLoaded, 0x0000201A, (ProcWord)&ClassChangePanelUpdate, 0x00000000};
#pragma pop

/* tu file ClassChangePanelUpdate */
/* tu file ClassChangePanelInit */
/* tu file LevelUpEnd */
/* tu file LevelUpUpdate */
/* tu file LevelUpShowWords */
/* tu file LevelUpLoadEffects */
#pragma push
/* tu file ClassChangePanelUpdate */
#pragma push
#pragma use_lmw_stmw on

#include "game/gxcolor.h"

void MuEffectSetPosition(void *arg0, f32 farg0, f32 farg1, f32 farg2);
void *MuEffectStartFlat(char *arg0, void *arg1);

Proc802B0BB8 *StillFaceOpen(void *arg0, s32 arg1);
void StillFaceDraw(s32 arg0, s32 arg1, s32 arg2, FaceProc *arg3);
void FaceClose(FaceProc *arg0);

#ifdef __MWERKS__
void TextQueueStyled(s16 arg0, s16 arg1, s32 arg2, u8 arg3, u8 arg4, void *fmt, f32 farg0, f32 farg1, ...);
#else
PORT_C_BEGIN
void TextQueueStyled(s16 arg0, s16 arg1, s32 arg2, u8 arg3, u8 arg4, const char *fmt, f32 farg0, f32 farg1, ...);
PORT_C_END
#endif
f32 Ease(s32, f32, f32, f32, f32);
s32 TextWidth(char *arg0, s32 arg1, f32 farg0);

static inline s32 tick(LevelPanelData *PANEL, s32 LIMIT) { PANEL->TIMER++; return PANEL->TIMER > LIMIT ? LIMIT : PANEL->TIMER; }
// draws a part of window/level.tpl, ALIGN 0 puts its left or top edge at the point
static inline void draw_part(void *PANEL, s32 COLOR_INDEX, s32 PART, f32 ALIGN_X, f32 X, f32 ALIGN_Y, f32 Y, s32 MIRROR, f32 SCALE_X, f32 SCALE_Y, u8 ALPHA) {
  GXColor COLOR;
  ResFixA *SIZE;
  f32 SW;
  f32 SH;
  f32 LEFT;
  f32 TOP;
  COLOR = *TextColorGet(COLOR_INDEX);
  SIZE = PORT_PTR(ResFixA, TexturesGet(((LevelPanelData *)PANEL)->TEXTURE, PART)->a);
  SW = SIZE->width;
  SH = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(((LevelPanelData *)PANEL)->TEXTURE, PART, 0x11);
  Gfx2DStateEnd();
  LEFT = ALIGN_X * (0.5f * SW) + X;
  TOP = ALIGN_Y * (0.5f * SH) + Y;
  Gfx2DBeginDraw(1);
  if (MIRROR) {
    Gfx2DSetCorner1(LEFT, TOP, SW, 0.0f);
    Gfx2DSetCorner2(SW * SCALE_X + LEFT, SH * SCALE_Y + TOP, 0.0f, SH);
  } else {
    Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2(SW * SCALE_X + LEFT, SH * SCALE_Y + TOP, SW, SH);
  }
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

#pragma force_active on
// the class change panel, one tick: moves it on and draws it
void ClassChangePanelUpdate(void *PROCESS) {
  extern void LevelPanelDraw(LevelPanelData *PANEL, f32 BAR_LEFT, f32 BAR_TOP, f32 LEFT, f32 TOP);
  s32 ROW;
  LevelPanelData *PANEL;
  u8 FACE_ALPHA;
  u8 PANEL_ALPHA;
  s32 SOUND_PLAYED;
  f32 FACE_X;
  s32 PRESSED;
  FaceProc *FACE;
  char *NAME;
  s16 NAME_WIDTH;

  PANEL = (LevelPanelData *)((LevelPanelProc *)PROCESS)->W.PANEL;
  FACE_ALPHA = 0xFF;
  PANEL_ALPHA = 0xFF;
  SOUND_PLAYED = 0;
  FACE_X = (445.0f);
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if (PANEL->STATE >= LEVEL_PANEL_AFTER_LEVEL && (PRESSED & 0x1000)) {
    PANEL->FLAGS |= LEVEL_PANEL_SKIP;
  }

  switch (PANEL->STATE) {
  case LEVEL_PANEL_BEGIN:
    PANEL->STATE = LEVEL_PANEL_DARKEN;
    PANEL->TIMER = 0;
  case LEVEL_PANEL_DARKEN:
    FACE_ALPHA = 0;
    PANEL_ALPHA = Ease(0, (0.0f), (255.0f), tick(PANEL, 15), (15.0f));
    if (PANEL->TIMER >= 20) {
      PANEL->STATE = LEVEL_PANEL_SLIDE_IN;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_SLIDE_IN:
    PANEL->TIMER++;
    FACE_X = Ease(4, (465.0f), (445.0f), PANEL->TIMER, (10.0f));
    Ease(4, (17.0f), (37.0f), PANEL->TIMER, (10.0f));
    FACE_ALPHA = Ease(0, (0.0f), (255.0f), PANEL->TIMER, (10.0f));
    if (PANEL->TIMER >= 10) {
      PANEL->STATE = LEVEL_PANEL_WAIT;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_WAIT:
    PANEL->TIMER++;
    if (PANEL->TIMER >= 30) {
      PANEL->STATE = LEVEL_PANEL_CLASS_CLOSES;
      PANEL->TIMER = 0;
      SFXPlay("SFX_SYS_CLASS_CHANGE1", 100);
    }
    break;
  case LEVEL_PANEL_CLASS_CLOSES:
    PANEL->TIMER++;
    PANEL->BAR_OPEN = Ease(0, (1.0f), (0.0f), PANEL->TIMER, (10.0f));
    if (PANEL->TIMER >= 10) {
      PANEL->STATE = LEVEL_PANEL_CLASS_CHANGES;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_CLASS_CHANGES:
    PANEL->STATE = LEVEL_PANEL_LEVEL;
    PANEL->TIMER = 0;
    PANEL->LEVEL = 1;
    {
      const char *CLASS_KEY = PORT_PTR(char, PANEL->CLASS->COUNTERPART);
      PANEL->CLASS = CLASS_KEY != NULL ? (Unit802BB9C4Class *)IdentFind(CLASS_KEY) : NULL;
    }
    break;
  case LEVEL_PANEL_LEVEL:
    PANEL->TIMER++;
    PANEL->BAR_OPEN = Ease(0, (0.0f), (1.0f), PANEL->TIMER, (10.0f));
    if (PANEL->TIMER >= 10) {
      PANEL->STATE = LEVEL_PANEL_AFTER_LEVEL;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_AFTER_LEVEL:
    PANEL->TIMER++;
    if (PANEL->TIMER >= 20) {
      PANEL->STATE = LEVEL_PANEL_NEXT_GAIN;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_NEXT_GAIN:
  scan:
    // the next stat that gained something. with start pressed all of them are done in one tick
    for (;;) {
      s32 i = PANEL->STAT;
      u8 ROW_AT = lbl_802A1AA0[i];
      if (i >= 10) {
        PANEL->STATE = LEVEL_PANEL_ALL_SHOWN;
        goto end;
      }
      if (PANEL->BONUS[ROW_AT]) {
        PANEL->STATE = LEVEL_PANEL_SHOW_GAIN;
        PANEL->TIMER = 0;
        if (PANEL->FLAGS & LEVEL_PANEL_SKIP) {
          goto open;
        }
        goto end;
      }
      PANEL->STAT = i + 1;
    }
  case LEVEL_PANEL_SHOW_GAIN:
  open:
    ROW = lbl_802A1AA0[PANEL->STAT];
    if (!SOUND_PLAYED) {
      SFXPlay("SFX_SYS_PARAMETER_UP1", 100);
    }
    if (PANEL->FLAGS & LEVEL_PANEL_SKIP) {
      SOUND_PLAYED = 1;
    }
    FACE = MuEffectStartFlat("EID_STATUSUP", PROCESS);
    MuEffectSetPosition(FACE, (51.0f) + ((35.0f) + lbl_802A1A78[ROW]), (14.0f) + ((160.0f) + lbl_802A1A8C[ROW]), (0.0f));
    PANEL->SLOTS[ROW].SHOWN = 5;
    PANEL->STATE = LEVEL_PANEL_AFTER_GAIN;
    PANEL->TIMER = 0;
    PANEL->SCALE[ROW] = (2.0f);
    if (PANEL->FLAGS & LEVEL_PANEL_SKIP) {
      PANEL->STATE = LEVEL_PANEL_NEXT_GAIN;
      PANEL->STAT++;
      PANEL->TIMER = 0;
      goto scan;
    }
    break;
  case LEVEL_PANEL_AFTER_GAIN:
    PANEL->TIMER++;
    if (PANEL->TIMER >= 20 || (PANEL->FLAGS & LEVEL_PANEL_SKIP)) {
      PANEL->STATE = LEVEL_PANEL_NEXT_GAIN;
      PANEL->STAT++;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_ALL_SHOWN:
    PANEL->TIMER++;
    if (PANEL->TIMER >= 160 || (PANEL->TIMER >= 20 && (PRESSED & 0x1000))) {
      PANEL->STATE = LEVEL_PANEL_SLIDE_OUT;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_SLIDE_OUT:
    PANEL->TIMER++;
    FACE_X = Ease(4, (445.0f), (465.0f), PANEL->TIMER, (10.0f));
    Ease(4, (37.0f), (17.0f), PANEL->TIMER, (10.0f));
    FACE_ALPHA = Ease(0, (255.0f), (0.0f), PANEL->TIMER, (10.0f));
    if (PANEL->TIMER >= 10) {
      PANEL->STATE = LEVEL_PANEL_BRIGHTEN;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_BRIGHTEN:
    FACE_ALPHA = 0;
    PANEL_ALPHA = Ease(0, (255.0f), (0.0f), tick(PANEL, 15), (15.0f));
    if (PANEL->TIMER >= 20) {
      ProcWake(PROCESS);
    }
    break;
  }

end:
  // the dark ground, the portrait with its name plate, then the panel itself
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), (8.0f), (1.0f));
  Gfx2DStateAlpha(PANEL_ALPHA);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(0.0f, (0.0f), (0.0f), (0.0f));
  Gfx2DSetCorner2(608.0f, (480.0f), (0.0f), (0.0f));
  Gfx2DSetColor(0, 0, 0, 0x80);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateAlpha(FACE_ALPHA);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateEnd();
  FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(PANEL->PORTRAIT_KEY, 0));
  StillFaceDraw(FACE_X, (*(const f32 *)&lbl_803794E0__raw), 0xFF, FACE);
  FaceClose(FACE);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-10.0f));
  Gfx2DStateEnd();
  draw_part(PANEL, 1, 7, (0.0f), FACE_X - (168.0f), (0.0f), (332.0f), 0, (1.0f), (1.0f), 0xFF);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  NAME = PersonGetName(((Unit802BB9C4 *)PANEL->UNIT)->PERSON);
  NAME_WIDTH = TextWidth(NAME, -1, (1.0f));
  TextQueueStyled((FACE_X - (2.0f)) - NAME_WIDTH / 2, (*(const f32 *)&lbl_803794E0__raw), 1, 1, 0, NAME, (1.0f), (0.0f));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(12.0f);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateAlpha(PANEL_ALPHA);
  Gfx2DStateEnd();
  LevelPanelDraw((LevelPanelData *)PANEL, (31.0f), (106.0f), (35.0f), (160.0f));
}
#pragma pop

/* tu file ClassChangePanelInit */
#pragma push
#pragma force_active on
// fills the panel, its texture comes later
void ClassChangePanelInit(void *PROCESS) {
  extern void LevelPanelReadUnit(LevelPanelData *PANEL);
    LevelPanelData *PANEL = ((LevelPanelProc *)PROCESS)->W.PANEL;
    LevelPanelReadUnit((LevelPanelData *)PANEL);
    PANEL->TEXTURE = NULL;
}
#pragma pop

/* tu file LevelUpEnd */
#pragma push
#pragma force_active on
// the end of the level up panel, the music is back at full volume
void LevelUpEnd(void *PROCESS) {
  LevelPanelData *PANEL = ((LevelPanelProc *)PROCESS)->W.PANEL;
  SoundFadeTo((u8 *)&BGM_SLOTS[PANEL->SOUND_VARIANT], 0x64, 0x3E8);
  if (PANEL->TEXTURE) {
    CacheRelease(PANEL->TEXTURE);
  }
  ArenaFree((u8 *)PANEL);
}
#pragma pop

/* tu file LevelUpUpdate */
#pragma push
#pragma use_lmw_stmw on

static inline s32 tick__3(LevelPanelData *PANEL, s32 LIMIT) { PANEL->TIMER++; return PANEL->TIMER > LIMIT ? LIMIT : PANEL->TIMER; }

#pragma force_active on
// the level up panel, one tick: moves it on and draws it
void LevelUpUpdate(void *PROCESS) {
  extern void LevelPanelDraw(LevelPanelData *PANEL, f32 BAR_LEFT, f32 BAR_TOP, f32 LEFT, f32 TOP);
  s32 ROW;
  LevelPanelData *PANEL;
  u8 FACE_ALPHA;
  u8 PANEL_ALPHA;
  s32 SOUND_PLAYED;
  f32 FACE_X;
  s32 PRESSED;
  FaceProc *FACE;
  char *NAME;
  s16 NAME_WIDTH;

  PANEL = (LevelPanelData *)((LevelPanelProc *)PROCESS)->W.PANEL;
  FACE_ALPHA = 0xFF;
  PANEL_ALPHA = 0xFF;
  SOUND_PLAYED = 0;
  FACE_X = (445.0f);
  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if (PANEL->STATE >= LEVEL_PANEL_AFTER_LEVEL && (PRESSED & 0x1000)) {
    PANEL->FLAGS |= LEVEL_PANEL_SKIP;
  }

  switch (PANEL->STATE) {
  case LEVEL_PANEL_BEGIN:
    PANEL->STATE = LEVEL_PANEL_DARKEN;
    PANEL->TIMER = 0;
  case LEVEL_PANEL_DARKEN:
    FACE_ALPHA = 0;
    PANEL_ALPHA = Ease(0, (0.0f), (255.0f), tick__3(PANEL, 15), (15.0f));
    if (PANEL->TIMER == 15) {
      SoundFadeTo((u8 *)&BGM_SLOTS[PANEL->SOUND_VARIANT], 100, 1000);
    }
    if (PANEL->TIMER >= 20) {
      PANEL->STATE = LEVEL_PANEL_SLIDE_IN;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_SLIDE_IN:
    PANEL->TIMER++;
    FACE_X = Ease(4, (465.0f), (445.0f), PANEL->TIMER, (10.0f));
    Ease(4, (70.0f), (90.0f), PANEL->TIMER, (10.0f));
    FACE_ALPHA = Ease(0, (0.0f), (255.0f), PANEL->TIMER, (10.0f));
    if (PANEL->TIMER >= 10) {
      PANEL->STATE = LEVEL_PANEL_WAIT;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_WAIT:
    PANEL->TIMER++;
    if (PANEL->TIMER >= 30) {
      PANEL->STATE = LEVEL_PANEL_LEVEL;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_LEVEL:
    SFXPlay("SFX_SYS_LV_UP1", 100);
    MuEffectSetPosition(MuEffectStartFlat("EID_STATUSUP", PROCESS), (266.0f), (129.0f), (0.0f));
    PANEL->LEVEL_SCALE = (2.0f);
    PANEL->STATE = LEVEL_PANEL_AFTER_LEVEL;
    PANEL->TIMER = 0;
    PANEL->LEVEL++;
  case LEVEL_PANEL_AFTER_LEVEL:
    PANEL->TIMER++;
    if (PANEL->TIMER >= 35) {
      PANEL->STATE = LEVEL_PANEL_NEXT_GAIN;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_NEXT_GAIN:
  scan:
    // the next stat that gained something. with start pressed all of them are done in one tick
    for (;;) {
      s32 i = PANEL->STAT;
      s32 ROW_AT = lbl_802A1AA0[i];
      if (i >= 10) {
        PANEL->STATE = LEVEL_PANEL_ALL_SHOWN;
        goto end;
      }
      if (ROW_AT < 8 && PANEL->BONUS[ROW_AT]) {
        PANEL->STATE = LEVEL_PANEL_SHOW_GAIN;
        PANEL->TIMER = 0;
        if (PANEL->FLAGS & LEVEL_PANEL_SKIP) {
          goto open;
        }
        goto end;
      }
      PANEL->STAT++;
    }
  case LEVEL_PANEL_SHOW_GAIN:
  open:
    ROW = lbl_802A1AA0[PANEL->STAT];
    if (!SOUND_PLAYED) {
      SFXPlay("SFX_SYS_PARAMETER_UP1", 100);
    }
    if (PANEL->FLAGS & LEVEL_PANEL_SKIP) {
      SOUND_PLAYED = 1;
    }
    FACE = MuEffectStartFlat("EID_STATUSUP", PROCESS);
    MuEffectSetPosition(FACE, (51.0f) + ((35.0f) + lbl_802A1A78[ROW]), (14.0f) + ((160.0f) + lbl_802A1A8C[ROW]), (0.0f));
    PANEL->SLOTS[ROW].SHOWN = 5;
    PANEL->STATE = LEVEL_PANEL_AFTER_GAIN;
    PANEL->TIMER = 0;
    PANEL->SCALE[ROW] = (2.0f);
    if (PANEL->FLAGS & LEVEL_PANEL_SKIP) {
      PANEL->STATE = LEVEL_PANEL_NEXT_GAIN;
      PANEL->STAT++;
      PANEL->TIMER = 0;
      goto scan;
    }
    break;
  case LEVEL_PANEL_AFTER_GAIN:
    PANEL->TIMER++;
    if (PANEL->TIMER >= 20 || (PANEL->FLAGS & LEVEL_PANEL_SKIP)) {
      PANEL->STATE = LEVEL_PANEL_NEXT_GAIN;
      PANEL->STAT++;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_ALL_SHOWN:
    PANEL->TIMER++;
    if (PANEL->TIMER >= 160 || (PANEL->TIMER >= 20 && (PRESSED & 0x1000))) {
      PANEL->STATE = LEVEL_PANEL_SLIDE_OUT;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_SLIDE_OUT:
    PANEL->TIMER++;
    FACE_X = Ease(4, (445.0f), (465.0f), PANEL->TIMER, (10.0f));
    Ease(4, (90.0f), (70.0f), PANEL->TIMER, (10.0f));
    FACE_ALPHA = Ease(0, (255.0f), (0.0f), PANEL->TIMER, (10.0f));
    if (PANEL->TIMER >= 10) {
      PANEL->STATE = LEVEL_PANEL_BRIGHTEN;
      PANEL->TIMER = 0;
    }
    break;
  case LEVEL_PANEL_BRIGHTEN:
    FACE_ALPHA = 0;
    PANEL_ALPHA = Ease(0, (255.0f), (0.0f), tick__3(PANEL, 15), (15.0f));
    if (PANEL->TIMER >= 20) {
      ProcWake(PROCESS);
    }
    break;
  }

end:
  // the dark ground, the portrait with its name plate, then the panel itself
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), (8.0f), (1.0f));
  Gfx2DStateAlpha(PANEL_ALPHA);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(0.0f, (0.0f), (0.0f), (0.0f));
  Gfx2DSetCorner2(608.0f, (480.0f), (0.0f), (0.0f));
  Gfx2DSetColor(0, 0, 0, 0x80);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateAlpha(FACE_ALPHA);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateEnd();
  FACE = PROC_VIEW_OF(FaceProc, StillFaceOpen(PANEL->PORTRAIT_KEY, 0));
  StillFaceDraw(FACE_X, (*(const f32 *)&lbl_803794E0__raw), 0xFF, FACE);
  FaceClose(FACE);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-10.0f));
  Gfx2DStateEnd();
  draw_part(PANEL, 1, 7, (0.0f), FACE_X - (168.0f), (0.0f), (332.0f), 0, (1.0f), (1.0f), 0xFF);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateTexture(NULL, 0x13);
  Gfx2DStateEnd();
  NAME = PersonGetName(((Unit802BB9C4 *)PANEL->UNIT)->PERSON);
  NAME_WIDTH = TextWidth(NAME, -1, (1.0f));
  TextQueueStyled((FACE_X - (2.0f)) - NAME_WIDTH / 2, (*(const f32 *)&lbl_803794E0__raw), 1, 1, 0, NAME, (1.0f), (0.0f));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(12.0f);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateAlpha(PANEL_ALPHA);
  Gfx2DStateEnd();
  LevelPanelDraw((LevelPanelData *)PANEL, (31.0f), (106.0f), (35.0f), (160.0f));
}
#pragma pop

/* tu file LevelUpShowWords */
#pragma push
void *MuEffectStart(const char *name, void *n);

static inline const char *level_up_effect(void) {
  const char *NAME;

  switch (SYSTEM_RECORD.lang) {
  case 0:
    NAME = "EID_LEVELUP";
    break;
  case 2:
    NAME = "EID_LEVELUP_GR";
    break;
  case 3:
    NAME = "EID_LEVELUP_FR";
    break;
  case 4:
    NAME = "EID_LEVELUP_SP";
    break;
  case 5:
    NAME = "EID_LEVELUP_IT";
    break;
  case 1:
  default:
    NAME = "EID_LEVELUP";
    break;
  }
  return NAME;
}

#pragma force_active on
// begins the level up: the words over the unit on the map, or in the middle of a battle scene or the base, and quieter music
void LevelUpShowWords(void *PROCESS) {
  extern void LevelPanelReadUnit(LevelPanelData *PANEL);
  LevelPanelData *PANEL = ((LevelPanelProc *)PROCESS)->W.PANEL;

  LevelPanelReadUnit((LevelPanelData *)PANEL);
  if (BattleSceneIsRunning()) {
    MuEffectSetPosition(MuEffectStartFlat((char *)level_up_effect(), PROCESS), (304.0f), (224.0f), (0.0f));
  } else if (ProcFindByName("BasesProc") != NULL) {
    MuEffectSetPosition(MuEffectStartFlat((char *)level_up_effect(), PROCESS), (304.0f), (224.0f), (0.0f));
  } else {
    void *EFFECT = MuEffectStart(level_up_effect(), PROCESS);
    MuEffectSetPosition(EFFECT, PANEL->UNIT->MODEL_X, PANEL->UNIT->MODEL_Y, PANEL->UNIT->MODEL_Z);
  }
  SFXPlay("SFX_FF_LEVEL_UP1", 100);
  SoundFadeTo((u8 *)(BGM_SLOTS + PANEL->SOUND_VARIANT), 0x32, 0xFA);
  PANEL->TEXTURE = NULL;
}
#pragma pop

/* tu file LevelUpLoadEffects */
#pragma push
void MuEffectPreload(const char *);

#pragma force_active on
// loads the effects of the panel
void LevelUpLoadEffects(void) {
  const char *NAME;

  switch (SYSTEM_RECORD.lang) {
  case 0:
    NAME = "EID_LEVELUP";
    break;
  case 2:
    NAME = "EID_LEVELUP_GR";
    break;
  case 3:
    NAME = "EID_LEVELUP_FR";
    break;
  case 4:
    NAME = "EID_LEVELUP_SP";
    break;
  case 5:
    NAME = "EID_LEVELUP_IT";
    break;
  case 1:
  default:
    NAME = "EID_LEVELUP";
    break;
  }
  MuEffectPreload(NAME);
  MuEffectPreload("EID_STATUSUP");
}
#pragma pop
#pragma pop

/* tu file LevelPanelDraw */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off

#include "game/menu/level_up_clip.h"

s32 TextHeight(char *, s32, f32);

#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
u32 OSGetTick(void);
f64 sin(f64);
int sprintf(char *, const char *, ...);
#endif

extern s8 lbl_803764F0;

#ifdef PORT_AURORA
#define PANEL_MS(TICKS) OSTicksToMilliseconds(TICKS)
#else
#define PANEL_MS(TICKS) ((TICKS) / (*(u32 *)0x800000F8 / 4 / 1000))
#endif

static inline f32 bar_open(LevelPanelData *PANEL) {
  return PANEL->BAR_OPEN;
}

static inline void draw_part_a(LevelPanelData *PANEL, s32 COLOR_INDEX, s32 PART, f32 ALIGN_X, f32 X, f32 ALIGN_Y, f32 Y, s32 MIRROR, f32 SCALE_X, f32 SCALE_Y, u8 ALPHA) {
  GXColor COLOR;
  ResFixA *SIZE;
  f32 SW;
  f32 SH;
  f32 LEFT;
  f32 TOP;
  COLOR = *TextColorGet(COLOR_INDEX);
  SIZE = PORT_PTR(ResFixA, TexturesGet(PANEL->TEXTURE, PART)->a);
  SW = SIZE->width;
  SH = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(PANEL->TEXTURE, PART, 0x11);
  Gfx2DStateEnd();
  LEFT = ALIGN_X * (0.5f * SW) + X;
  TOP = ALIGN_Y * (0.5f * SH) + Y;
  Gfx2DBeginDraw(1);
  if (MIRROR) {
    Gfx2DSetCorner1(LEFT, TOP, SW, 0.0f);
    Gfx2DSetCorner2(SW * SCALE_X + LEFT, SH * SCALE_Y + TOP, 0.0f, SH);
  } else {
    Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2(SW * SCALE_X + LEFT, SH * SCALE_Y + TOP, SW, SH);
  }
  Gfx2DSetColor((u32)(u8)(COLOR.r), COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

static inline void draw_part_width(LevelPanelData *PANEL, s32 COLOR_INDEX, s32 PART, f32 ALIGN_X, f32 X, f32 ALIGN_Y, f32 Y, s32 MIRROR, f32 SCALE_X, f32 SCALE_Y, u8 ALPHA, f32 *OUT_WIDTH) {
  GXColor COLOR;
  ResFixA *SIZE;
  f32 SH;
  f32 LEFT;
  f32 TOP;
  COLOR = *TextColorGet(COLOR_INDEX);
  SIZE = PORT_PTR(ResFixA, TexturesGet(PANEL->TEXTURE, PART)->a);
  (*OUT_WIDTH) = SIZE->width;
  SH = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(PANEL->TEXTURE, PART, 0x11);
  Gfx2DStateEnd();
  LEFT = ALIGN_X * (0.5f * (*OUT_WIDTH)) + X;
  TOP = ALIGN_Y * (0.5f * SH) + Y;
  Gfx2DBeginDraw(1);
  if (MIRROR) {
    Gfx2DSetCorner1(LEFT, TOP, (*OUT_WIDTH), 0.0f);
    Gfx2DSetCorner2((*OUT_WIDTH) * SCALE_X + LEFT, SH * SCALE_Y + TOP, 0.0f, SH);
  } else {
    Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2((*OUT_WIDTH) * SCALE_X + LEFT, SH * SCALE_Y + TOP, (*OUT_WIDTH), SH);
  }
  Gfx2DSetColor((u32)(u8)(COLOR.r), COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

static inline void draw_part__5(LevelPanelData *PANEL, s32 COLOR_INDEX, s32 PART, f32 ALIGN_X, f32 X, f32 ALIGN_Y, f32 Y, s32 MIRROR, f32 SCALE_X, f32 SCALE_Y, u8 ALPHA) {
  GXColor COLOR;
  ResFixA *SIZE;
  f32 SW;
  f32 SH;
  f32 LEFT;
  f32 TOP;
  COLOR = *TextColorGet(COLOR_INDEX);
  SIZE = PORT_PTR(ResFixA, TexturesGet(PANEL->TEXTURE, PART)->a);
  SW = SIZE->width;
  SH = SIZE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(PANEL->TEXTURE, PART, 0x11);
  Gfx2DStateEnd();
  LEFT = ALIGN_X * (0.5f * SW) + X;
  TOP = ALIGN_Y * (0.5f * SH) + Y;
  Gfx2DBeginDraw(1);
  if (MIRROR) {
    Gfx2DSetCorner1(LEFT, TOP, SW, 0.0f);
    Gfx2DSetCorner2(SW * SCALE_X + LEFT, SH * SCALE_Y + TOP, 0.0f, SH);
  } else {
    Gfx2DSetCorner1(LEFT, TOP, 0.0f, 0.0f);
    Gfx2DSetCorner2(SW * SCALE_X + LEFT, SH * SCALE_Y + TOP, SW, SH);
  }
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, ALPHA);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
}

static inline void draw_part_c(LevelPanelData *PANEL, s32 COLOR_INDEX, s32 PART, f32 ALIGN_X, f32 X, f32 ALIGN_Y, f32 Y, s32 MIRROR, f32 SCALE_X, f32 SCALE_Y, u8 ALPHA) {
  draw_part__5(PANEL, COLOR_INDEX, PART, ALIGN_X, X, ALIGN_Y, Y, MIRROR, SCALE_X, SCALE_Y, ALPHA);
}

static inline void draw_part_b(LevelPanelData *PANEL, s32 COLOR_INDEX, s32 PART, f32 ALIGN_X, f32 X, f32 ALIGN_Y, f32 Y, s32 MIRROR, f32 SCALE_X, f32 SCALE_Y, u8 ALPHA) {
  draw_part_a(PANEL, COLOR_INDEX, PART, ALIGN_X, X, ALIGN_Y, Y, MIRROR, SCALE_X, SCALE_Y, ALPHA);
}

#pragma always_inline on
// the names and values of the stats. a gain that has been shown counts in the value and stands beside it
static inline void draw_rows(LevelPanelData *PANEL, s32 COUNT, f32 LEFT, f32 TOP, char *NUMBER, s32 *i, s16 *GROW_X, s16 *GROW_Y, char * *UNUSED_NAME, f32 *X, f32 *Y) {

  for ((*i) = 0; (*i) < COUNT; (*i)++) {
    if (PANEL->SLOTS[(*i)].SHOWN == 0) {
      Gfx2DStateBegin();
      Gfx2DStateTexture(NULL, 0x13);
      Gfx2DStateEnd();
      sprintf(NUMBER, "%d", PANEL->BASE[(*i)]);
      TextQueueStyled(LEFT + lbl_802A1A78[(*i)], TOP + lbl_802A1A8C[(*i)], 6, 1, 0, MessageGet((*(char *(*)[])&(*(char *(*)[])&lbl_802A1A50))[(*i)]), (1.0f), 0.0f);
      TextQueueStyled((40.0f) + (LEFT + lbl_802A1A78[(*i)]) + (PANEL->BASE[(*i)] < 10 ? 10 : 0), TOP + lbl_802A1A8C[(*i)], 1, 1, 0, NUMBER, (1.0f), 0.0f);
    } else {
      s32 GAIN;
      Gfx2DStateBegin();
      Gfx2DStateTexture(NULL, 0x13);
      Gfx2DStateEnd();
      sprintf(NUMBER, "%d", PANEL->BASE[(*i)] + PANEL->BONUS[(*i)]);
      TextQueueStyled(LEFT + lbl_802A1A78[(*i)], TOP + lbl_802A1A8C[(*i)], 6, 1, 0, MessageGet((*(char *(*)[])&(*(char *(*)[])&lbl_802A1A50))[(*i)]), (1.0f), 0.0f);
      TextQueueStyled((40.0f) + (LEFT + lbl_802A1A78[(*i)]) + (PANEL->BASE[(*i)] + PANEL->BONUS[(*i)] < 10 ? 10 : 0), TOP + lbl_802A1A8C[(*i)], 1, 1, 0, NUMBER, (1.0f), 0.0f);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth((-10.0f));
      Gfx2DStateEnd();
      (*GROW_X) = TextWidth(NUMBER, -1, PANEL->SCALE[(*i)]) - TextWidth(NUMBER, -1, (1.0f));
      (*GROW_Y) = TextHeight(NUMBER, -1, PANEL->SCALE[(*i)]) - TextHeight(NUMBER, -1, (1.0f));
      TextQueueStyled((40.0f) + (LEFT + lbl_802A1A78[(*i)]) + (PANEL->BASE[(*i)] + PANEL->BONUS[(*i)] < 10 ? 10 : 0) - (*GROW_X) / 2, TOP + lbl_802A1A8C[(*i)] - (*GROW_Y) / 2, 1, 1, 0, NUMBER, PANEL->SCALE[(*i)], 0.0f);
      if (PANEL->SCALE[(*i)] > (1.0f)) {
        PANEL->SCALE[(*i)] -= (0.0500000007f);
        if (PANEL->SCALE[(*i)] < (1.0f)) {
          PANEL->SCALE[(*i)] = (1.0f);
        }
      }
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(10.0f);
      Gfx2DStateEnd();
      GAIN = PANEL->BONUS[(*i)];
      (*Y) = (4.0f) + (TOP + lbl_802A1A8C[(*i)]);
      (*X) = (68.0f) + (LEFT + lbl_802A1A78[(*i)]);
      // a plus and the gain, digits of 14 by 20 from the texture
      if (GAIN > 0) {
        s16 PART_X;
        s16 PART_Y;
        s16 DIGIT_U;
        Gfx2DStateBegin();
        Gfx2DStatePicture(PANEL->TEXTURE, 5, 0x11);
        Gfx2DStateEnd();
        PART_X = (*X);
        PART_Y = (*Y);
        Gfx2DBeginDraw(1);
        Gfx2DSetCorner1(PART_X, PART_Y, 0.0f, 0.0f);
        Gfx2DSetCorner2(PART_X + 0xE, PART_Y + 0x14, (14.0f), (20.0f));
        Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
        DIGIT_U = (GAIN + 1) * 0xE;
        PART_X = (14.0f) + (*X);
        PART_Y = (*Y);
        Gfx2DBeginDraw(1);
        Gfx2DSetCorner1(PART_X, PART_Y, DIGIT_U, 0.0f);
        Gfx2DSetCorner2(PART_X + 0xE, PART_Y + 0x14, DIGIT_U + 0xE, (20.0f));
        Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
        Gfx2DSetOtherCorners();
        Gfx2DEndDraw();
      }
    }
  }
}

#pragma force_active on
// draws the panel, the bar with class and level at BAR_LEFT and the stats below it at LEFT
void LevelPanelDraw(LevelPanelData *PANEL, f32 BAR_LEFT, f32 BAR_TOP, f32 LEFT, f32 TOP) {
  char NUMBER[0x8];
  f32 BAR_WIDTH;
  f32 OPEN2;
  f32 OPEN;
  s32 COUNT;
  s32 i;
  u8 ALPHA;
  s16 GROW_X;
  s16 GROW_Y;
  u32 BOB;
  s32 NOW;
  f32 WAVE;
  f32 PHASE;
  f32 LEVEL_X;
  f32 LINE_Y;
  char *NAME;
  f32 ROW_X;
  f32 ROW_Y;

  if (!lbl_803764F0) {
    lbl_803764F0 = 1;
  }

  // build and movement only change with the class
  COUNT = 10;
  if (PANEL->CLASS_CHANGE == 0) {
    COUNT = 8;
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-3.0f));
  Gfx2DStateEnd();
  if (PANEL->CLASS_CHANGE == 0) {
    OPEN = bar_open(PANEL);
    draw_part_a(PANEL, 1, 1, 0.0f, BAR_LEFT, (1.0f) - OPEN, BAR_TOP, 0, (1.0f), OPEN, 0xFF);
    OPEN = bar_open(PANEL);
    draw_part_a(PANEL, 1, 1, 0.0f, (144.0f) + BAR_LEFT, (1.0f) - OPEN, BAR_TOP, 1, (1.0f), OPEN, 0xFF);
    draw_part_b(PANEL, 1, 3, 0.0f, LEFT, 0.0f, TOP, 0, (1.0f), (1.0f), 0xFF);
  } else {
    OPEN = bar_open(PANEL);
    draw_part_a(PANEL, 1, 2, 0.0f, BAR_LEFT, (1.0f) - OPEN, BAR_TOP, 0, (1.0f), OPEN, 0xFF);
    OPEN2 = PANEL->BAR_OPEN;
    draw_part_width(PANEL, 1, 2, 0.0f, (144.0f) + BAR_LEFT, (1.0f) - OPEN2, BAR_TOP, 1, (1.0f), OPEN2, 0xFF, &BAR_WIDTH);
    draw_part_b(PANEL, 1, 4, 0.0f, LEFT, 0.0f, TOP, 0, (1.0f), (1.0f), 0xFF);
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateEnd();

  // the rows that gained something glow, 1.5 seconds for each turn
  PHASE = (f32)(PANEL_MS(OSGetTime()) % 1500) / (1500.0f);
  WAVE = sin((6.28318405f) * PHASE);
  ALPHA = 0.5f * ((50.0f) * ((1.0f) + WAVE)) + (25.0f);
  for (i = 0; i < COUNT; i++) {
    if (PANEL->SLOTS[i].SHOWN != 0) {
      draw_part_c(PANEL, 0x18, 6, 0.0f, (LEFT + lbl_802A1A78[i]) - (8.0f), 0.0f, (9.0f) + (TOP + lbl_802A1A8C[i]), 0, (1.0f), (1.0f), ALPHA);
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth((-1.0f));
  Gfx2DStateEnd();

  // class and level, cut off at the edge of a bar that is not fully open
  if (PANEL->BAR_OPEN >= (0.150000006f)) {
    lbl_803764F4.x = BAR_LEFT;
    lbl_803764F4.y = (12.0f) * ((1.0f) - PANEL->BAR_OPEN) + ((16.0f) + BAR_TOP);
    lbl_803764F4.w = 0x120;
    lbl_803764F4.h = (22.0f) * PANEL->BAR_OPEN;
    if (PANEL->CLASS_CHANGE == 1) {
      Gfx2DStateBegin();
#ifdef __MWERKS__
      Gfx2DStateSetCall(Gfx2DCallSetScissor, &lbl_803764F4);
#else
      port_gfx2d_state_action(port_gfx2d_801B88F8, &lbl_803764F4);
#endif
      Gfx2DStateEnd();
    }
    Gfx2DStateBegin();
    Gfx2DStateTexture(NULL, 0x13);
    Gfx2DStateEnd();
    sprintf(NUMBER, "%d", PANEL->LEVEL);
    TextQueueStyled((40.0f) + BAR_LEFT, LINE_Y = (12.0f) + BAR_TOP, 1, 1, 0, (char *)ClassGetName(PANEL->CLASS), (1.0f), 0.0f);
    TextQueueStyled((190.0f) + BAR_LEFT, LINE_Y, 6, 1, 0, MessageGet("MP_LV"), (1.0f), 0.0f);
    LEVEL_X = (225.0f) + BAR_LEFT;
    TextQueueStyled(LEVEL_X + (PANEL->LEVEL < 10 ? 10 : 0), LINE_Y, 1, 1, 0, NUMBER, (1.0f), 0.0f);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-10.0f));
    Gfx2DStateEnd();
    GROW_X = TextWidth(NUMBER, -1, PANEL->LEVEL_SCALE) - TextWidth(NUMBER, -1, (1.0f));
    GROW_Y = TextHeight(NUMBER, -1, PANEL->LEVEL_SCALE) - TextHeight(NUMBER, -1, (1.0f));
    TextQueueStyled(LEVEL_X + (PANEL->LEVEL < 10 ? 10 : 0) - GROW_X / 2, LINE_Y - GROW_Y / 2, 1, 1, 0, NUMBER, PANEL->LEVEL_SCALE, 0.0f);
    if (PANEL->LEVEL_SCALE > (1.0f)) {
      PANEL->LEVEL_SCALE -= (0.0500000007f);
      if (PANEL->LEVEL_SCALE < (1.0f)) {
        PANEL->LEVEL_SCALE = (1.0f);
      }
    }
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(10.0f);
    Gfx2DStateEnd();
    if (PANEL->CLASS_CHANGE == 1) {
      Gfx2DStateBegin();
      Gfx2DStateClearCall();
      Gfx2DStateEnd();
    }
  }
  draw_rows(PANEL, COUNT, LEFT, TOP, NUMBER, &i, &GROW_X, &GROW_Y, &NAME, &ROW_X, &ROW_Y);

  // the arrows beside the gains go up fast and down slowly
  NOW = PANEL_MS(OSGetTick());
  BOB = NOW;
  BOB %= 450;
  for (i = 0; i < COUNT; i++) {
    if (BOB <= 150) {
      PANEL->SLOTS[i].Y = Ease(0, 0.0f, (-8.0f), BOB, (150.0f));
    } else {
      PANEL->SLOTS[i].Y = Ease(0, (-8.0f), 0.0f, BOB - 150, (300.0f));
    }
  }
  PANEL->F60++;
  if (PANEL->F60 > 16) {
    PANEL->F60 = 0;
  }
  for (i = 0; i < COUNT; i++) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-1.0f));
    Gfx2DStateEnd();
    if (PANEL->SLOTS[i].SHOWN != 0) {
      draw_part__5(PANEL, 1, 0, 0.0f, PANEL->SLOTS[i].X + ((100.0f) + (LEFT + lbl_802A1A78[i])) - (3.0f), 0.0f, PANEL->SLOTS[i].Y + ((6.0f) + (TOP + lbl_802A1A8C[i])), 0, (1.0f), (1.0f), 0xFF);
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(COUNT);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(5.0f);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file LevelPanelWaitLoaded */
#pragma push
#pragma opt_common_subs off

u8 CacheIsReady(char *);
void CachePreload(char *);
void *FaceGetData(void *);
u8 FaceIsLoaded(void *);

#pragma force_active on
// waits until the texture and the portrait are loaded
void LevelPanelWaitLoaded(void *PROCESS) {
  LevelPanelData *PANEL;

  PANEL = ((LevelPanelProc *)PROCESS)->W.PANEL;
  if (!CacheIsReady("window/level.tpl")) {
    CachePreload("window/level.tpl");
  } else if (FaceIsLoaded(FaceGetData(PANEL->PORTRAIT_KEY))) {
    TexturesLoadSlot(&PANEL->TEXTURE, "window/level.tpl");
    ProcWake(PROCESS);
  }
}
#pragma pop

/* tu file LevelPanelReadUnit */
#pragma push
#ifdef PORT_GAME_SDK
void *memset(void *, s32, u32);
#endif
void FaceRequest(u8 *arg0, s32 arg1);

#pragma force_active on
// fills the panel with the unit's old stats and their gains, which BattleLogReadGrowth reads from the battle log, and starts loading
void LevelPanelReadUnit(LevelPanelData *PANEL) {
  Unit802BB9C4 *UNIT;
  Rec801B9630 GAINS;

  UNIT = PANEL->UNIT;
  PANEL->FLAGS = 0;
  PANEL->STATE = 0;
  PANEL->STAT = 0;
  PANEL->TIMER = 0;
  PANEL->CLASS = UNIT->CLASS;
  PANEL->BAR_OPEN = (1.0f);
  PANEL->F60 = 0;
  memset(PANEL->SLOTS, 0, 0xA0);
  CachePreload("window/level.tpl");
  PANEL->LEVEL = UNIT->SLEVEL;
  PANEL->BASE[0] = UnitGetBaseMaxHP((Unit802BB9C4 *)UNIT);
  PANEL->BASE[1] = UnitGetBaseStr((Unit802BB9C4 *)UNIT);
  PANEL->BASE[2] = UnitGetBaseMpow((Unit802BB9C4 *)UNIT);
  PANEL->BASE[3] = UnitGetBaseTech((Unit802BB9C4 *)UNIT);
  PANEL->BASE[4] = UnitGetBaseQuick((Unit802BB9C4 *)UNIT);
  PANEL->BASE[5] = UnitGetBaseLuck(UNIT);
  PANEL->BASE[6] = UnitGetBaseDef((Unit802BB9C4 *)UNIT);
  PANEL->BASE[7] = UnitGetBaseMdef((Unit802BB9C4 *)UNIT);
  PANEL->BASE[8] = UnitGetBuild((Unit802BB9C4 *)UNIT);
  PANEL->BASE[9] = UnitGetMove((Unit802BB9C4 *)UNIT);
  BattleLogReadGrowth(&GAINS);
  PANEL->BONUS[0] = GAINS.GAINS[0];
  PANEL->BONUS[1] = GAINS.GAINS[1];
  PANEL->BONUS[2] = GAINS.GAINS[2];
  PANEL->BONUS[3] = GAINS.GAINS[3];
  PANEL->BONUS[4] = GAINS.GAINS[4];
  PANEL->BONUS[5] = GAINS.GAINS[5];
  PANEL->BONUS[6] = GAINS.GAINS[6];
  PANEL->BONUS[7] = GAINS.GAINS[7];
  PANEL->BONUS[8] = GAINS.GAINS[8];
  PANEL->BONUS[9] = GAINS.GAINS[9];
  PANEL->LEVEL_SCALE = (1.0f);
  PANEL->SCALE[0] = (1.0f);
  PANEL->SCALE[1] = (1.0f);
  PANEL->SCALE[2] = (1.0f);
  PANEL->SCALE[3] = (1.0f);
  PANEL->SCALE[4] = (1.0f);
  PANEL->SCALE[5] = (1.0f);
  PANEL->SCALE[6] = (1.0f);
  PANEL->SCALE[7] = (1.0f);
  PANEL->SCALE[8] = (1.0f);
  PANEL->SCALE[9] = (1.0f);

  // two persons have another portrait for their new class
  if ((u8)UnitIsOrHas(PANEL->UNIT, "PID_IKE") && PANEL->CLASS_CHANGE == 1) {
    PANEL->PORTRAIT_KEY = "FID_L_IKE2";
  } else if ((u8)UnitIsOrHas(PANEL->UNIT, "PID_VOKE") && PANEL->CLASS_CHANGE == 1) {
    PANEL->PORTRAIT_KEY = "FID_L_VOKE2";
  } else {
    PANEL->PORTRAIT_KEY = UnitGetLargePortrait(PANEL->UNIT);
  }
  FaceRequest(FaceGetData(PANEL->PORTRAIT_KEY), 0);
  if (BattleSceneIsRunning()) {
    PANEL->SOUND_VARIANT = 1;
  } else {
    PANEL->SOUND_VARIANT = 0;
  }
}
#pragma pop
