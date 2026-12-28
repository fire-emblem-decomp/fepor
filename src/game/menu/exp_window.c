#include "m2c/m2c_prelude.h"
#include "game/menu/exp_window_strings.h"
#include "game/menu/exp_window_work.h"
#include "game/port_fast_waits.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/unit_action.h"
#include "game/proto/file_cache.h"
#include "game/proto/sound_manager.h"
#include "game/save/system_record.h"
#include "game/sound/sound_slots.h"
#include "game/battle/battle_record.h"
#include "game/proto/mu_effect.h"
#pragma force_active off

/* tu file ClassChangeShowWords */
#pragma push
#ifdef __MWERKS__
extern u8 lbl_80285EE0[];
#endif
extern const f32 lbl_80379588;
extern const f32 lbl_8037958C;
extern const f32 lbl_80379590;

#pragma force_active on
// the words of a class change, with its sound and quieter music
void ClassChangeShowWords(void *PROCESS) {
    void *EFFECT;

    if (lbl_8033AEAC.flagsS & BATTLE_CLASS_CHANGE_DUE) {
        switch ((s32) SYSTEM_RECORD.lang) {
        case 0:
            EFFECT = POOL_STRING80285EE0(0x130, lbl_80286006 + 0xa);
            break;
        case 2:
            EFFECT = POOL_STRING80285EE0(0x13D, lbl_80286006 + 0x17);
            break;
        case 3:
            EFFECT = POOL_STRING80285EE0(0x14D, lbl_80286006 + EV_EXP_BEFORE);
            break;
        case 4:
            EFFECT = POOL_STRING80285EE0(0x15D, lbl_80286006 + 0x37);
            break;
        case 5:
            EFFECT = POOL_STRING80285EE0(0x16D, lbl_80286006 + 0x47);
            break;
        default:
            EFFECT = POOL_STRING80285EE0(0x130, lbl_80286006 + 0xa);
            break;
        }
        MuEffectSetPosition(MuEffectStartFlatBlocking(EFFECT, PROCESS), lbl_80379588, lbl_8037958C, lbl_80379590);
        SFXPlay((char *)(POOL_STRING80285EE0(0x17D, lbl_80286006 + 0x57)), 0x64);
        SoundFadeTo((u8 *)(BGM_SLOTS + ((ExpWindowProc *)PROCESS)->W.SOUND_VARIANT), 0x32U, 0xFA);
    }
}
#pragma pop

/* tu file ExpWindowEnd */
#pragma push
#pragma force_active on
// the end of the bar. after a class change the music is back at full volume
void ExpWindowEnd(void *PROCESS) {
  if (((ExpWindowProc *)PROCESS)->W.TEXTURE != NULL) {
    TexturesRelease(((ExpWindowProc *)PROCESS)->W.TEXTURE);
  }
  if (lbl_8033AEAC.flagsS & BATTLE_CLASS_CHANGE_DUE) {
    SoundFadeTo((u8 *)&BGM_SLOTS[((ExpWindowProc *)PROCESS)->W.SOUND_VARIANT], 0x64, 0x3E8);
  }
}
#pragma pop

/* tu file ExpWindowFadeOut */
#pragma push
extern const f32 lbl_80379594;
extern const f32 lbl_80379598;
f32 EaseStraight(f32 a, f32 b, f32 c, f32 d);

#pragma force_active on
// the bar fades out
void ExpWindowFadeOut(void *PROCESS) {
  ((ExpWindowProc *)PROCESS)->W.ELAPSED = ((ExpWindowProc *)PROCESS)->W.ELAPSED + 1;
  ((ExpWindowProc *)PROCESS)->W.ALPHA = EaseStraight(lbl_80379594, lbl_80379590, lbl_80379598, ((ExpWindowProc *)PROCESS)->W.ELAPSED);
  if (((ExpWindowProc *)PROCESS)->W.ELAPSED == 8) {
    ProcWake(PROCESS);
  }
}
#pragma pop

/* tu file ExpWindowFadeOutInit */
#pragma push
#pragma force_active on
// starts the count for the fade out
void ExpWindowFadeOutInit(void *PROCESS) {
    ((ExpWindowProc *)PROCESS)->W.ELAPSED = 0;
}
#pragma pop

/* tu file ExpWindowFill */
#pragma push
#pragma force_active on
// the bar fills, one point a tick with a sound every second one
PORT_C_ENTRY void ExpWindowFill(ExpWindowProc *BAR) {
  BAR->W.ELAPSED++;
  PORT_EXP_AHEAD(BAR->W.ELAPSED, BAR->W.EXPERIENCE_GAIN);
  BAR->W.EXP = EaseStraight(BAR->W.START_EXP, BAR->W.START_EXP + BAR->W.EXPERIENCE_GAIN, BAR->W.EXPERIENCE_GAIN, BAR->W.ELAPSED);
  if (BAR->W.ELAPSED & 1) {
    SFXPlay((char *)POOL_STRING80285EE0(0x18E, lbl_80286006 + 0x68), 100);
  }
  if (BAR->W.ELAPSED == BAR->W.EXPERIENCE_GAIN) {
    ProcWake(PROC_OF(BAR));
  }
}
#pragma pop

/* tu file ExpWindowFillInit */
#pragma push
#pragma force_active on
// starts the count for the filling
void ExpWindowFillInit(void *PROCESS) {
    ((ExpWindowProc *)PROCESS)->W.ELAPSED = 0;
}
#pragma pop

/* tu file ExpWindowFadeIn */
#pragma push
extern const f32 lbl_803795B0;

#pragma force_active on
// the bar fades in
void ExpWindowFadeIn(void *PROCESS) {
  ((ExpWindowProc *)PROCESS)->W.ELAPSED = ((ExpWindowProc *)PROCESS)->W.ELAPSED + 1;
  ((ExpWindowProc *)PROCESS)->W.ALPHA = EaseStraight(lbl_80379590, lbl_803795B0, lbl_80379598, ((ExpWindowProc *)PROCESS)->W.ELAPSED);
  if (((ExpWindowProc *)PROCESS)->W.ELAPSED == 8) {
    ProcWake(PROCESS);
  }
}
#pragma pop

/* tu file ExpWindowLoadTexture */
#pragma push
void *AutoCall(void *arg0, void *arg1);

#pragma force_active on
// takes the texture, one for each language, and starts drawing
void ExpWindowLoadTexture(u8 *PROCESS) {
  extern void ExpWindowDraw(ExpWindowProc *PROCESS);
  char *PATH;

  switch (SYSTEM_RECORD.lang) {
  case 0:
    PATH = (char *)POOL_STRING80285EE0(0x1A0, lbl_80286006 + 0x7A);
    break;
  case 2:
    PATH = (char *)POOL_STRING80285EE0(0x1B1, lbl_80286006 + 0x8B);
    break;
  case 3:
    PATH = (char *)POOL_STRING80285EE0(0x1C5, lbl_80286006 + 0x9F);
    break;
  case 4:
    PATH = (char *)POOL_STRING80285EE0(0x1D9, lbl_80286006 + 0xB3);
    break;
  case 5:
    PATH = (char *)POOL_STRING80285EE0(0x1ED, lbl_80286006 + 0xC7);
    break;
  default:
    PATH = (char *)POOL_STRING80285EE0(0x201, lbl_80286006 + 0xDB);
    break;
  }
  ((ExpWindowProc *)PROCESS)->W.TEXTURE = TexturesLoad(PATH);
  AutoCall(ExpWindowDraw, PROCESS);
}
#pragma pop

/* tu file ExpWindowInit */
#pragma push
void BattleLogReset(Battle8033AEACLog *arg0);
void BattleLogReadStatGains(void *out);

// the player's unit of the fight, null when there is none
static inline Unit802BB9C4 *player_unit(void) {
  Unit802BB9C4 *UNIT = lbl_8033AEAC.sides[0].original;
  if (UNIT != NULL) {
    if (UNIT->GROUP->FACTION == FACTION_PLAYER || UNIT->GROUP->FACTION == FACTION_ABSENT) {
      return UNIT;
    }
  }
  UNIT = lbl_8033AEAC.sides[1].original;
  if (UNIT != NULL) {
    if (UNIT->GROUP->FACTION == FACTION_PLAYER || UNIT->GROUP->FACTION == FACTION_ABSENT) {
      return UNIT;
    }
  }
  return NULL;
}

// how many levels the battle log has
static inline s8 count_levels(Battle8033AEACLog *LOG, u8 EVENT) {
  s16 POSITION = LOG->pos;
  s8 COUNT = 0;
  BattleLogReset(LOG);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_LEVEL_UP:
      COUNT++;
      break;
    case 0:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = POSITION;
  return COUNT;
}

static inline s16 exp_before(Battle8033AEACLog *LOG, u8 EVENT) {
  s16 POSITION = LOG->pos;
  s16 VALUE = 0;
  BattleLogReset(LOG);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_EXP_BEFORE:
      VALUE = (s8)LOG->events[LOG->pos].ARGUMENT;
      break;
    case 0:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = POSITION;
  return VALUE;
}

static inline s16 exp_gained(Battle8033AEACLog *LOG, u8 EVENT) {
  s16 POSITION = LOG->pos;
  s16 VALUE = 0;
  BattleLogReset(LOG);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_EXP_GAINED:
      VALUE = (s8)LOG->events[LOG->pos].ARGUMENT;
      break;
    case 0:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = POSITION;
  return VALUE;
}

#pragma force_active on
// reads the experience from the battle log and starts loading. without a gain the script goes to label 0x63
PORT_C_ENTRY void ExpWindowInit(ExpWindowProc *BAR) {
  Battle8033AEACLog *LOG;
  char *PATH;
  BAR->W.UNIT = player_unit();
  LOG = &lbl_8033AEAC.log;
  BAR->W.LEVEL_COUNT = count_levels(LOG, EV_LEVEL_UP);
  BAR->W.START_EXP = exp_before(LOG, EV_EXP_BEFORE);
  BAR->W.EXPERIENCE_GAIN = exp_gained(LOG, EV_EXP_GAINED);
  BattleLogReadStatGains(BAR->W.BONUSES);
  if (BAR->W.EXPERIENCE_GAIN == 0) {
    ProcGoto(PROC_OF(BAR), 0x63);
    return;
  }
  BAR->W.EXP = BAR->W.START_EXP;
  BAR->W.ELAPSED = 0;
  BAR->W.ALPHA = 0;
  BAR->W.TEXTURE = NULL;
  if (BattleSceneIsRunning()) {
    BAR->W.SOUND_VARIANT = 1;
  } else {
    BAR->W.SOUND_VARIANT = 0;
  }
  switch (SYSTEM_RECORD.lang) {
  case 0:
    PATH = (char *)POOL_STRING80285EE0(0x1A0, lbl_80286006 + 0x7A);
    break;
  case 2:
    PATH = (char *)POOL_STRING80285EE0(0x1B1, lbl_80286006 + 0x8B);
    break;
  case 3:
    PATH = (char *)POOL_STRING80285EE0(0x1C5, lbl_80286006 + 0x9F);
    break;
  case 4:
    PATH = (char *)POOL_STRING80285EE0(0x1D9, lbl_80286006 + 0xB3);
    break;
  case 5:
    PATH = (char *)POOL_STRING80285EE0(0x1ED, lbl_80286006 + 0xC7);
    break;
  case 1:
  default:
    PATH = (char *)POOL_STRING80285EE0(0x201, lbl_80286006 + 0xDB);
    break;
  }
  CachePreload(PATH);
}
#pragma pop

/* tu file ExpWindowDraw */
#pragma push
s32 Gfx2DDrawNumber(s32 x, s32 y, s32 u, s32 v, s32 w, s32 h, s32 step, s32 num, s32 right);

extern const f32 lbl_803795B4;
extern const f32 lbl_803795B8;
extern const f32 lbl_803795BC;
extern const f32 lbl_803795C0;
extern const f32 lbl_803795C4;
extern const f32 lbl_803795C8;
extern const f32 lbl_803795CC;
extern const f32 lbl_803795D0;
extern const f32 lbl_803795D4;
extern const f32 lbl_803795D8;
extern const f32 lbl_803795DC;

#pragma force_active on
// draws the number, the filled part of 175 pixels and the frame
void ExpWindowDraw(ExpWindowProc *BAR) {
  s32 POINTS;
  s32 WIDTH;

  POINTS = BAR->W.EXP % 100;
  Gfx2DStateBegin();
  Gfx2DStateTransform(lbl_803795B4, lbl_803795B8, lbl_803795BC, lbl_803795C0);
  Gfx2DStatePicture(BAR->W.TEXTURE, 2, 0x11);
  Gfx2DStateAlpha(BAR->W.ALPHA);
  Gfx2DStateEnd();
  Gfx2DDrawNumber(0, 0, 0, 0, 0x13, 0x14, 0xF, POINTS, 0);
  WIDTH = (POINTS * 0xAF) / 100;
  if (POINTS > 0 && WIDTH < 2) {
    WIDTH = 2;
  }
  if (WIDTH > 0) {
    Gfx2DStateBegin();
    Gfx2DStateTransform(lbl_803795C4, lbl_803795C8, lbl_803795BC, lbl_803795C0);
    Gfx2DStatePicture(BAR->W.TEXTURE, 1, 0x11);
    Gfx2DStateAlpha(BAR->W.ALPHA);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(2);
    Gfx2DSetPiece(lbl_80379590, lbl_80379590, lbl_80379590, lbl_80379590, WIDTH, lbl_803795CC);
    Gfx2DSetOtherCorners();
    Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    Gfx2DEndDraw();
  }
  Gfx2DStateBegin();
  Gfx2DStateTransform(lbl_803795D0, lbl_803795D4, lbl_803795BC, lbl_803795C0);
  Gfx2DStatePicture(BAR->W.TEXTURE, 0, 0x11);
  Gfx2DStateAlpha(BAR->W.ALPHA);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(2);
  Gfx2DSetPiece(lbl_80379590, lbl_80379590, lbl_80379590, lbl_80379590, lbl_803795D8, lbl_803795DC);
  Gfx2DSetOtherCorners();
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
  Gfx2DEndDraw();
  Gfx2DStateReset();
}
#pragma pop
