#include "m2c/m2c_prelude.h"
#include "game/system/ease_types.h"
#include "game/save/system_record.h"
#include "game/map/game_state.h"
#include "game/map/mu_effect_work.h"
#include "game/map/phase_banner_work.h"
#include "game/system/pad_record.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/port_fast_waits.h"
#include "game/port_map_pace.h"
#include "game/sound/sound_slots.h"
#include "game/unit/unit_ids.h"
#include "game/proto/proc.h"
#include "game/proto/player_phase.h"
#include "game/proto/bmap_main.h"
#include "game/proto/mu_effect.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/bm_state.h"
#pragma force_active off

// the banner that opens the phase of an army (E_PhaseChange), an effect with its words on a black strip, and the tune with it

#ifdef __MWERKS__
extern char lbl_80277C50[];
#define STRING_AT_80277C50(N, HOST) (lbl_80277C50 + (N))
#else
#include "game/system/process_name_strings.h"
#define STRING_AT_80277C50(N, HOST) (lbl_80277CB9 + (HOST))
#endif
#define STR_BGM_MAP_WIN1 STRING_AT_80277C50(0x77, 14)
#define STR_BGM_PHASE_PL1 STRING_AT_80277C50(0x84, 27)
#define STR_BGM_PHASE_PL2 STRING_AT_80277C50(0x92, 41)
#define STR_BGM_PHASE_CP1 STRING_AT_80277C50(0xA0, 55)
#define STR_BGM_PHASE_CP2 STRING_AT_80277C50(0xAE, 69)
#define STR_BGM_PHASE_3GUN1 STRING_AT_80277C50(0xBC, 83)
#define STR_BGM_PHASE_4GUN1 STRING_AT_80277C50(0xCC, 99)
#define STR_EID_PHASEPLAYER STRING_AT_80277C50(0xDC, 115)
#define STR_EID_PHASEENEMY STRING_AT_80277C50(0xEC, 131)
#define STR_EID_PHASEOTHER STRING_AT_80277C50(0xFB, 146)
#define STR_EID_PHASEPARTNER STRING_AT_80277C50(0x10A, 161)
#define STR_GR STRING_AT_80277C50(0x11B, 178)
#define STR_FR STRING_AT_80277C50(0x11F, 182)
#define STR_SP STRING_AT_80277C50(0x123, 186)
#define STR_IT STRING_AT_80277C50(0x127, 190)

static const f32 lbl_80377FF0 = 256.0f;
static const f32 lbl_80377FF4 = 0.0f;
static const f32 lbl_80377FF8 = 255.0f;
#define K_256 lbl_80377FF0
#define K_0 lbl_80377FF4
#define K_255 lbl_80377FF8

#pragma push
#pragma force_active on
// the banner goes out
void PhaseBannerFadeOut(PhaseChangeProc *PROC) {
  PROC->W.TIMER--;
  PROC->W.OFFSET = EaseOut(2, K_256, K_0, PROC->W.DURATION, PROC->W.TIMER);
  PROC->W.ALPHA = EaseStraight(K_0, K_255, PROC->W.DURATION, PROC->W.TIMER);
  if (PROC->W.TIMER <= 0) {
    ProcWake(PROC_OF(PROC));
  }
}

// it stays for a moment, a ends it early
void PhaseBannerWait(PhaseChangeProc *PROC) {
  s32 HELD;
  void *EFFECT;

  PROC->W.TIMEOUT = (s32)(PROC->W.TIMEOUT - 1);
  if ((s32)PROC->W.TIMEOUT == 0) {
    ProcWake(PROC_OF(PROC));
    return;
  }
  HELD = PLAYER_PAD->held;
  if (HELD & (PLAYER_PAD->prev ^ HELD) & PAD_KEY_A) {
    EFFECT = PROC->W.EFFECT;
    if (EFFECT != NULL) {
      MuEffectFadeOut(EFFECT);
    }
    ProcWake(PROC_OF(PROC));
  }
}

// it comes in
void PhaseBannerFadeIn(PhaseChangeProc *PROC) {
  PROC->W.TIMER++;
  PROC->W.OFFSET = EaseOut(2, -256.0f, K_0, (f32)PROC->W.DURATION, (f32)PROC->W.TIMER);
  PROC->W.ALPHA = (s32)EaseStraight(K_0, K_255, (f32)PROC->W.DURATION, (f32)PROC->W.TIMER);
  if (PROC->W.TIMER >= PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

#pragma push
#ifdef PORT_GAME_SDK
char *strcat(char *, const char *);
char *strcpy(char *, const char *);
#endif

// the effect with the words for the army whose phase begins, in the player's language
static inline char *banner_effect(char *NAME) {
  switch (lbl_8033A708.PHASE) {
  case FACTION_PLAYER:
    strcpy(NAME, STR_EID_PHASEPLAYER);
    break;
  case FACTION_ENEMY:
    strcpy(NAME, STR_EID_PHASEENEMY);
    break;
  case FACTION_THIRD:
    strcpy(NAME, STR_EID_PHASEOTHER);
    break;
  case FACTION_BROTHER:
    strcpy(NAME, STR_EID_PHASEPARTNER);
    break;
  default:
    return NULL;
  }
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_GERMAN:
    strcat(NAME, STR_GR);
    break;
  case LANGUAGE_FRENCH:
    strcat(NAME, STR_FR);
    break;
  case LANGUAGE_SPANISH:
    strcat(NAME, STR_SP);
    break;
  case LANGUAGE_ITALIAN:
    strcat(NAME, STR_IT);
    break;
  }
  return NAME;
}

s8 BGMFind(char *LABEL);
s8 BGMPlayIn(u8 INDEX, char *LABEL, s32 LEVEL, s32 MILLISECONDS);
void PhaseBannerEffectGone(void *EFFECT);
void PhaseBannerDraw(PhaseChangeProc *PROC);

// the tunes change after chapter 18. the trial maps, from 50 on, have the first ones again
#define HAS_FIRST_TUNES(CHAPTER) ((s32)(CHAPTER)->ID <= 18 || (s32)(CHAPTER)->ID >= 50)

#pragma force_active on
void PhaseBannerInit(PhaseChangeProc *PROC) {
  char NAME[0x40];
  s32 i;
  Tbl803754A4 *CHAPTER;
  char *TUNE;

  CHAPTER = (Tbl803754A4 *)BMGetChapterData(&lbl_8033A708);
  PROC->W.TIMER = 0;
  PROC->W.ALPHA = 0;
  TUNE = NULL;
  PROC->W.OFFSET = K_0;
  PROC->W.F3C = K_0;
  PROC->W.DURATION = PORT_HOLD_TICKS(15);
  PROC->W.TIMEOUT = PORT_HOLD_TICKS(30);
  // the tune of a chapter that is as good as won goes on
  if (!PORT_PHASE_SKIPPED() && BGMFind(STR_BGM_MAP_WIN1) == -1) {
    switch (lbl_8033A708.PHASE) {
    case FACTION_PLAYER:
      if (HAS_FIRST_TUNES(CHAPTER)) {
        TUNE = STR_BGM_PHASE_PL1;
      } else {
        TUNE = STR_BGM_PHASE_PL2;
      }
      break;
    case FACTION_ENEMY:
      if (HAS_FIRST_TUNES(CHAPTER)) {
        TUNE = STR_BGM_PHASE_CP1;
      } else {
        TUNE = STR_BGM_PHASE_CP2;
      }
      break;
    case FACTION_THIRD:
      TUNE = STR_BGM_PHASE_3GUN1;
      break;
    case FACTION_BROTHER:
      TUNE = STR_BGM_PHASE_4GUN1;
      break;
    }
    if (TUNE != NULL) {
      for (i = 1; i < MUSIC_SLOTS; i++) {
        if (!(BGM_SLOTS[(u8)i].FLAGS & SLOT_USED)) {
          BGMPlayIn(i, TUNE, 100, 1);
          break;
        }
      }
    }
  }
  PROC->W.EFFECT = MuEffectStart(banner_effect(NAME), (uptr)PROC);
  ((MuEffectProc *)PROC->W.EFFECT)->W.DATA->DEPTH = K_0;
  ((MuEffectProc *)PROC->W.EFFECT)->W.DATA->ID = 0x63;
  MuEffectSetPointer(PROC->W.EFFECT, 0, PROC);
  ((MuEffectProc *)PROC->W.EFFECT)->W.DATA->ON_CLOSE = PhaseBannerEffectGone;
  AutoCall((void *)PhaseBannerDraw, (sptr)PROC);
}

// the effect has ended by itself
void PhaseBannerEffectGone(void *EFFECT) {
  void *PARENT = ((MuEffectProc *)EFFECT)->W.DATA->ARGS[0].POINTER;
  ((PhaseChangeProc *)PARENT)->W.EFFECT = NULL;
}

void PhaseBannerWaitFiles(PhaseChangeProc *PROC) {
  char NAME[0x40];

  if (MuEffectIsLoaded(banner_effect(NAME)) != 0) {
    ProcWake(PROC_OF(PROC));
  }
}

// the first step: the tune of the last phase fades out and the files of the effect are loaded
void PhaseBannerLoad(void) {
  char NAME[0x40];

  BGMStopPhaseMusic(250);
  BMapEndDeathMusic();
  MuEffectPreloadWithFlags(banner_effect(NAME), 0);
}
#pragma pop

#pragma push
#ifdef __MWERKS__
void Gfx2DStateBegin(void);
void Gfx2DStateTransform(f32 X, f32 Y, f32 Z, f32 SCALE);
void Gfx2DStateTexture(Gfx2DWords8 *TEXTURE, u16 FLAGS);
void Gfx2DStateAlpha(u8 ALPHA);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 TYPE);
void Gfx2DSetDrawDepth(f32 DEPTH);
void Gfx2DSetRect(f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);
void Gfx2DSetOtherCorners(void);
void Gfx2DSetCornerColors(void *FIRST, void *SECOND, void *THIRD, void *FOURTH);
void Gfx2DEndDraw(void);
void Gfx2DStateReset(void);
#define SET_CORNERS(A, B, C, D) Gfx2DSetCornerColors(&A, &B, &C, &D)
#else
#include "game/proto/Prim2D.h"
#define SET_CORNERS(A, B, C, D) \
  Gfx2DSetCornerColors(port_gxcolor_from_word(A), port_gxcolor_from_word(B), port_gxcolor_from_word(C), port_gxcolor_from_word(D))
#endif
// solid black
extern s32 lbl_80377FE0;
extern s32 lbl_80377FE4;
extern s32 lbl_80377FE8;
extern s32 lbl_80377FEC;
// clear black
extern s32 lbl_8037A988;
extern s32 lbl_8037A98C;
extern s32 lbl_8037A990;
extern s32 lbl_8037A994;

#pragma force_active on
// the black strip behind the words, solid in the middle and clear at the top and the bottom
void PhaseBannerDraw(PhaseChangeProc *PROC) {
  s32 UPPER_1;
  s32 UPPER_2;
  s32 UPPER_3;
  s32 UPPER_4;
  s32 LOWER_1;
  s32 LOWER_2;
  s32 LOWER_3;
  s32 LOWER_4;
  s32 ALPHA;

  ALPHA = PROC->W.ALPHA;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, 1.0f, 1.0f);
  Gfx2DStateTexture(NULL, 0x12);
  Gfx2DStateAlpha((u8)ALPHA);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(3);
  Gfx2DSetDrawDepth(1.0f);
  Gfx2DSetRect(0.0f, -80.0f, 640.0f, 240.0f);
  Gfx2DSetOtherCorners();
  UPPER_4 = lbl_80377FE4;
  UPPER_3 = lbl_80377FE0;
  UPPER_2 = lbl_8037A98C;
  UPPER_1 = lbl_8037A988;
  SET_CORNERS(UPPER_1, UPPER_2, UPPER_3, UPPER_4);
  Gfx2DEndDraw();
  Gfx2DBeginDraw(3);
  Gfx2DSetDrawDepth(1.0f);
  Gfx2DSetRect(0.0f, 160.0f, 640.0f, 240.0f);
  Gfx2DSetOtherCorners();
  LOWER_4 = lbl_8037A994;
  LOWER_3 = lbl_8037A990;
  LOWER_2 = lbl_80377FEC;
  LOWER_1 = lbl_80377FE8;
  SET_CORNERS(LOWER_1, LOWER_2, LOWER_3, LOWER_4);
  Gfx2DEndDraw();
  Gfx2DStateReset();
}
#pragma pop
