#include "m2c/m2c_prelude.h"
#include "game/sound/ambience_reach.h"
#include "game/sound/sound_volumes.h"
#ifdef PORT_AURORA
#include "game/port_boot.h"
#endif
#ifdef FEPOR_RUNTIME
#include <stdio.h>
#include "game/port_audio.h"
#include "game/port_map_pace.h"
#endif
#include "game/sound/bgm_quiet_scripts.h"
#include "game/system/proc_commands.h"
#include "game/visitor_and_preview_vtbl.h"
#ifndef __MWERKS__
#include "m2c/port_runtime.h"
#endif
#include "game/gfx/camera_record.h"
#include "game/sound/script_volumes.h"
#include "game/gfx/display_flags.h"
#include "game/sound/bgm_quiet_work.h"
#include "game/sound/sound_entry.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/sally.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/sound.h"
#include "game/proto/disc_file_queue.h"
#include "game/proto/sound_manager.h"
#include "game/sound/sound_manager_strings.h"
#include "game/map/game_state.h"
#include "game/system/game_flags.h"
#include "game/battle/battle_record.h"
#include "game/unit/unit_ids.h"
#pragma force_active off
/* tu file ENVNoisyOff */
/* tu file ENVNoisyOn */
/* tu file ENVSilentOff */
/* tu file ENVSilentOn */
/* tu file ENVQuietOff */
/* tu file ENVQuietOn */
/* tu file BGMQuietOff */
/* tu file BGMQuietOn */
/* tu file ENVNoisyOffStep */
/* tu file ENVNoisyOnStep */
/* tu file ENVSilentOffStep */
/* tu file ENVSilentOnStep */
/* tu file ENVQuietOffStep */
/* tu file ENVQuietOnStep */
/* tu file BGMQuietOffStep */
/* tu file BGMQuietOnStep */
/* tu file SoundSetOutput */
/* tu file SoundGetMapReverb */
/* tu file SoundGetMapSounds */
/* tu file SoundGetBattleMusic */
/* tu file SoundMapMusicIsOff */
/* tu file SoundMapMusicOn */
/* tu file SoundMapMusicOff */
/* tu file SoundGetName */
/* tu file SFXFind */
/* tu file BGMFind */
/* tu file SoundTick */
/* tu file SoundLoad */
/* tu file SoundInit */
/* tu file SoundSetFog */
/* tu file SoundStopAll */
/* tu file SFXStop */
/* tu file SFXPlayAtVec */
/* tu file SFXPlayAt */
/* tu file SFXPlay */
/* tu file ENVStopAll */
/* tu file ENVStop */
/* tu file ENVPlayAt */
/* tu file ENVPlay */
/* tu file BGMResumeAll */
/* tu file BGMPauseAll */
/* tu file BGMStopAll */
/* tu file BGMStop */
/* tu file BGMPlayIn */
/* tu file BGMPlay */
/* tu file SoundFadeTo */
/* tu file SoundResume */
/* tu file SoundPause */
/* tu file SoundStop */
/* tu file SFXTick */
/* tu file ENVTick */
/* tu file BGMTick */
/* tu file SoundPlace */
#pragma push
#pragma push
#pragma cplusplus on
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/sound/sound_slots.h"
#pragma cplusplus off
struct Slot80339F08 BGM_SLOTS[MUSIC_SLOTS];
struct Slot80339F08 ENV_SLOTS[AMBIENCE_SLOTS];
struct Slot80339F08 SFX_SLOTS[EFFECT_SLOTS];
// mwcc lays out .bss in first-use order, and later files use SFX_SLOTS first. the linker strips this
#pragma force_active off
static void keep_order(void) {
  BGM_SLOTS[0].FLAGS = 0;
  ENV_SLOTS[0].FLAGS = 0;
  SFX_SLOTS[0].FLAGS = 0;
}
#pragma pop

// the fades of the two volumes that the event scripts turn down, each a script of five words with one call in it
enum SoundFade {
  FADE_BGM_QUIET_ON,
  FADE_BGM_QUIET_OFF,
  FADE_ENV_QUIET_ON,
  FADE_ENV_QUIET_OFF,
  FADE_ENV_SILENT_ON,
  FADE_ENV_SILENT_OFF,
  FADE_ENV_NOISY_ON,
  FADE_ENV_NOISY_OFF
};
#define FADE_WORDS 5
#ifdef __MWERKS__
#define FADE_SCRIPTS ((ProcWord *)lbl_8029C5C0)
#define FADE_SCRIPT(BASE, FADE) ((BASE) + (FADE) * FADE_WORDS)
#else
// the first script is an object of its own here
#define FADE_SCRIPTS lbl_8029C5D4
#define FADE_SCRIPT(BASE, FADE) ((BASE) + ((FADE) - 1) * FADE_WORDS)
#endif

// what the volumes go to, in percent
#define VOLUME_FULL 100
#define VOLUME_QUIET 70
#define VOLUME_NOISY 120
#define SCRIPT_FADE_TICKS 15

static inline void end_ambience_fades(ProcWord *SCRIPTS) {
  ProcEndScript(FADE_SCRIPT(SCRIPTS, FADE_ENV_QUIET_ON));
  ProcEndScript(FADE_SCRIPT(SCRIPTS, FADE_ENV_QUIET_OFF));
  ProcEndScript(FADE_SCRIPT(SCRIPTS, FADE_ENV_SILENT_ON));
  ProcEndScript(FADE_SCRIPT(SCRIPTS, FADE_ENV_SILENT_OFF));
  ProcEndScript(FADE_SCRIPT(SCRIPTS, FADE_ENV_NOISY_ON));
  ProcEndScript(FADE_SCRIPT(SCRIPTS, FADE_ENV_NOISY_OFF));
}

static inline void start_fade(ProcWord *SCRIPT, f32 TICKS, const u8 *VOLUME) {
  SoundFadeProc *PROC = (SoundFadeProc *)ProcStart(SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  PROC->W.TIME = 0.0f;
  PROC->W.DURATION = TICKS;
  PROC->W.FROM = *VOLUME;
}

/* tu file ENVNoisyOff */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// the event scripts turn the sounds of the map and the music up and down. here these go from louder back to normal
void ENVNoisyOff(void) {
  ProcWord *SCRIPTS = FADE_SCRIPTS;
  end_ambience_fades(SCRIPTS);
  start_fade(FADE_SCRIPT(SCRIPTS, FADE_ENV_NOISY_OFF), SCRIPT_FADE_TICKS, &ENV_SCRIPT_VOLUME);
}
#pragma pop

/* tu file ENVNoisyOn */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// they get louder than normal
void ENVNoisyOn(void) {
  ProcWord *SCRIPTS = FADE_SCRIPTS;
  end_ambience_fades(SCRIPTS);
  start_fade(FADE_SCRIPT(SCRIPTS, FADE_ENV_NOISY_ON), SCRIPT_FADE_TICKS, &ENV_SCRIPT_VOLUME);
}
#pragma pop

/* tu file ENVSilentOff */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// they come back from silence
void ENVSilentOff(void) {
  ProcWord *SCRIPTS = FADE_SCRIPTS;
  end_ambience_fades(SCRIPTS);
  start_fade(FADE_SCRIPT(SCRIPTS, FADE_ENV_SILENT_OFF), SCRIPT_FADE_TICKS, &ENV_SCRIPT_VOLUME);
}
#pragma pop

/* tu file ENVSilentOn */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// they go silent, at once for 0 ticks
void ENVSilentOn(s32 TICKS) {
  ProcWord *SCRIPTS = FADE_SCRIPTS;
  end_ambience_fades(SCRIPTS);
  if (TICKS == 0) {
    ENV_SCRIPT_VOLUME = 0;
    return;
  }
  start_fade(FADE_SCRIPT(SCRIPTS, FADE_ENV_SILENT_ON), TICKS, &ENV_SCRIPT_VOLUME);
}
#pragma pop

/* tu file ENVQuietOff */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// back from quiet to normal
void ENVQuietOff(void) {
  ProcWord *SCRIPTS = FADE_SCRIPTS;
  end_ambience_fades(SCRIPTS);
  start_fade(FADE_SCRIPT(SCRIPTS, FADE_ENV_QUIET_OFF), SCRIPT_FADE_TICKS, &ENV_SCRIPT_VOLUME);
}
#pragma pop

/* tu file ENVQuietOn */
#pragma push
#pragma opt_propagation off
#pragma force_active on
// they get quiet
void ENVQuietOn(void) {
  ProcWord *SCRIPTS = FADE_SCRIPTS;
  end_ambience_fades(SCRIPTS);
  start_fade(FADE_SCRIPT(SCRIPTS, FADE_ENV_QUIET_ON), SCRIPT_FADE_TICKS, &ENV_SCRIPT_VOLUME);
}
#pragma pop

/* tu file BGMQuietOff */
#pragma push
#pragma force_active on
// the music, back from quiet to normal
void BGMQuietOff(void) {
  ProcEndScript(lbl_8029C5C0);
  ProcEndScript(lbl_8029C5D4);
  start_fade(lbl_8029C5D4, SCRIPT_FADE_TICKS, &BGM_SCRIPT_VOLUME);
}
#pragma pop

/* tu file BGMQuietOn */
#pragma push
#pragma force_active on
// it gets quiet
void BGMQuietOn(void) {
  ProcEndScript(lbl_8029C5C0);
  ProcEndScript(lbl_8029C5D4);
  start_fade(lbl_8029C5C0, SCRIPT_FADE_TICKS, &BGM_SCRIPT_VOLUME);
}
#pragma pop

// a step of a fade, or its end right away while an event is skipped
static inline void fade_volume(SoundFadeProc *PROC, u8 *VOLUME, s32 TO) {
  u8 FROM = PROC->W.FROM;

  if (lbl_803753B0 & (EVENT_SKIPPED | 2)) {
    *VOLUME = TO;
    ProcWake(PROC_OF(PROC));
    return;
  }
  PROC->W.TIME += 1.0f;
  *VOLUME = Ease(0, FROM, TO, PROC->W.TIME, PROC->W.DURATION);
  if (PROC->W.TIME >= PROC->W.DURATION) {
    ProcWake(PROC_OF(PROC));
  }
}

/* tu file ENVNoisyOffStep */
#pragma push
#pragma force_active on
// the step of FADE_ENV_NOISY_OFF, the others follow in the order of their scripts from the last to the first
PORT_C_ENTRY void ENVNoisyOffStep(SoundFadeProc *PROC) {
  fade_volume(PROC, &ENV_SCRIPT_VOLUME, VOLUME_FULL);
}
#pragma pop

/* tu file ENVNoisyOnStep */
#pragma push
#pragma force_active on
PORT_C_ENTRY void ENVNoisyOnStep(SoundFadeProc *PROC) {
  fade_volume(PROC, &ENV_SCRIPT_VOLUME, VOLUME_NOISY);
}
#pragma pop

/* tu file ENVSilentOffStep */
#pragma push
#pragma force_active on
PORT_C_ENTRY void ENVSilentOffStep(SoundFadeProc *PROC) {
  fade_volume(PROC, &ENV_SCRIPT_VOLUME, VOLUME_FULL);
}
#pragma pop

/* tu file ENVSilentOnStep */
#pragma push
#pragma force_active on
PORT_C_ENTRY void ENVSilentOnStep(SoundFadeProc *PROC) {
  fade_volume(PROC, &ENV_SCRIPT_VOLUME, 0);
}
#pragma pop

/* tu file ENVQuietOffStep */
#pragma push
#pragma force_active on
PORT_C_ENTRY void ENVQuietOffStep(SoundFadeProc *PROC) {
  fade_volume(PROC, &ENV_SCRIPT_VOLUME, VOLUME_FULL);
}
#pragma pop

/* tu file ENVQuietOnStep */
#pragma push
#pragma force_active on
PORT_C_ENTRY void ENVQuietOnStep(SoundFadeProc *PROC) {
  fade_volume(PROC, &ENV_SCRIPT_VOLUME, VOLUME_QUIET);
}
#pragma pop

/* tu file BGMQuietOffStep */
#pragma push
#pragma force_active on
PORT_C_ENTRY void BGMQuietOffStep(SoundFadeProc *PROC) {
  fade_volume(PROC, &BGM_SCRIPT_VOLUME, VOLUME_FULL);
}
#pragma pop

/* tu file BGMQuietOnStep */
#pragma push
#pragma force_active on
PORT_C_ENTRY void BGMQuietOnStep(SoundFadeProc *PROC) {
  fade_volume(PROC, &BGM_SCRIPT_VOLUME, VOLUME_QUIET);
}
#pragma pop

/* tu file SoundSetOutput */
#pragma push
#pragma force_active on
// the sound setting of the options: 0 mono, 1 stereo, 2 surround
void SoundSetOutput(s32 MODE) {
    SndSetOutput(MODE);
}
#pragma pop

/* tu file SoundGetMapReverb */
#pragma push
#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);
#endif

#pragma force_active on
// how much the sounds on a map echo, NULL for a map without a row in REVTable
Rec80146E90 *SoundGetMapReverb(const char *MAP_NAME) {
  s32 COUNT;
  Rec80146E90 *ROW;
  s32 i;

  PORT_BE32(s32) *TABLE = (PORT_BE32(s32) *)IdentFind2(STR_REV_TABLE);
  COUNT = PORT_RD32(s32, *TABLE++);
  ROW = (Rec80146E90 *)TABLE;
  for (i = 0; i < COUNT; i++, ROW++) {
    if (PORT_BPTR(char, ROW->MAP) != NULL && strcmp(PORT_BPTR(char, ROW->MAP), MAP_NAME) == 0) {
      return ROW;
    }
  }
  return NULL;
}
#pragma pop

/* tu file SoundGetMapSounds */
#pragma push
#pragma use_lmw_stmw on

#pragma force_active on
// the sounds that go on all the time on a map, such as its river. puts their rows of ENVTable in ROWS and returns how many
s32 SoundGetMapSounds(char *MAP_NAME, Rec80146F2C **ROWS) {
  PORT_BE32(s32) *TABLE;
  s32 COUNT;
  Rec80146F2C *ROW;
  s32 FOUND;
  s32 i;

  TABLE = (PORT_BE32(s32) *)IdentFind2(STR_ENV_TABLE);
  COUNT = PORT_RD32(s32, *TABLE++);
  ROW = (Rec80146F2C *)TABLE;
  FOUND = 0;
  for (i = 0; i < COUNT; i++, ROW++) {
    if (PORT_BPTR(char, ROW->MAP) != NULL && strcmp(PORT_BPTR(char, ROW->MAP), MAP_NAME) == 0) {
      *ROWS++ = ROW;
      FOUND++;
    }
  }
  return FOUND;
}
#pragma pop

/* tu file SoundGetBattleMusic */
#pragma push
#pragma opt_common_subs off

#ifdef __MWERKS__
Tbl803754A4 *BMGetChapterData(void *STATE);
u8 EventFlagGet(void *TABLE, char *FLAG);
#else
#include "game/proto/event_functions_apart.h"
#endif

// chapters 51, 52 and 58 are played on the maps of 1, 2 and 8
#define OTHER_CHAPTERS 50
// from here on the other pair of tunes is played
#define SECOND_HALF 19

#define IS_EITHER(ONE, OTHER, PID) (!strcmp(ONE, PID) || !strcmp(OTHER, PID))

#pragma force_active on
// the music of a battle: a boss or a big name brings its own, any other has the tune of the side that strikes first
char *SoundGetBattleMusic(void) {
  Battle8033AEAC *BATTLE = &lbl_8033AEAC;
  char *ONE = BATTLE->sides[0].unit.PERSON->PID;
  char *OTHER = BATTLE->sides[1].unit.PERSON->PID;
  u8 ID = BMGetChapterData(&lbl_8033A708)->ID;
  s32 CHAPTER = ID;

  if ((s32)ID >= OTHER_CHAPTERS) CHAPTER = ID - OTHER_CHAPTERS;
  if (IS_EITHER(ONE, OTHER, STR_PID_GREIL_MAP1)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_ZAWANAR)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_IKANAU)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_HIBUCCHI)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_MAIZIN)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_KAMURA)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_DAKKOWA)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_BARUMA)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_KOTAHU)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_NOSHITHI)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_DANOMIRU)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_MAKKOYAR)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_CHIGU)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_EMAKOU)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_GASIRAMA)) return STR_BGM_BTL_BOSS1;
  // he is an enemy in this chapter only, and fights for the player later
  if (IS_EITHER(ONE, OTHER, STR_PID_MWARIM) && CHAPTER == 16) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_KIMARSI)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_OLIVER)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_SIHARAMU)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_HOMAS)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_KAYACHE)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_KASATAI)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_ENA) && CHAPTER == 22) return STR_BGM_BTL_BOSS2;
  if (IS_EITHER(ONE, OTHER, STR_PID_SIRKUKO)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_PRAGUE)) return STR_BGM_BTL_BOSS2;
  if (IS_EITHER(ONE, OTHER, STR_PID_RIHITORU)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_GURORMERU)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_BEUFORRES)) return STR_BGM_BTL_BOSS2;
  if (IS_EITHER(ONE, OTHER, STR_PID_HAHUXEDO)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_BLACKKNIGHT) || IS_EITHER(ONE, OTHER, STR_PID_BLACKKNIGHT_EV1) || IS_EITHER(ONE, OTHER, STR_PID_BLACKKNIGHT_EV2)) return STR_BGM_BTL_DARK_KNIGHT1;
  if (IS_EITHER(ONE, OTHER, STR_PID_KOYUJO)) return STR_BGM_BTL_BOSS1;
  if (IS_EITHER(ONE, OTHER, STR_PID_BURAISU)) return STR_BGM_BTL_BOSS2;
  if (IS_EITHER(ONE, OTHER, STR_PID_ASHNARD)) return STR_BGM_BTL_LAST_BOSS1_LP;
  if (IS_EITHER(ONE, OTHER, STR_PID_ASHNARD2)) {
    if (!EventFlagGet(&lbl_8033A708.EVENT_FLAGS, STR_FLAG_ASHNARD2_FOUGHT)) return STR_BGM_BTL_LAST_BOSS1;
    return STR_BGM_BTL_LAST_BOSS1_LP;
  }
  if (BATTLE->sides[0].unit.GROUP->FACTION == FACTION_PLAYER) {
    return CHAPTER < SECOND_HALF ? STR_BGM_BTL_PL01 : STR_BGM_BTL_PL02;
  }
  return CHAPTER < SECOND_HALF ? STR_BGM_BTL_CP01 : STR_BGM_BTL_CP02;
}
#undef IS_EITHER
#pragma pop

/* tu file SoundMapMusicIsOff */
#pragma push
#pragma force_active on
// whether an event has ended the music of the map, which then doesn't start again by itself
s32 SoundMapMusicIsOff(void) {
    return SOUND_STATE & SOUND_MAP_MUSIC_OFF;
}
#pragma pop

/* tu file SoundMapMusicOn */
#pragma push
#pragma force_active on
void SoundMapMusicOn(void) {
    SOUND_STATE &= ~SOUND_MAP_MUSIC_OFF;
}
#pragma pop

/* tu file SoundMapMusicOff */
#pragma push
#pragma force_active on
void SoundMapMusicOff(void) {
    SOUND_STATE |= SOUND_MAP_MUSIC_OFF;
}
#pragma pop

/* tu file SoundGetName */
#pragma push
#pragma force_active on
// the name of a sound by its number, which the animations use. the table is sorted. if the number isn't there the console comes
// up, after a second look at every row
sptr SoundGetName(s32 NUMBER) {
  sptr NAME;
  PORT_BE32(s32) *TABLE;
  SoundSfxEntry *ROWS;
  s32 COUNT;
  s32 FIRST;
  s32 LAST;
  s32 MIDDLE;
  s32 i;
  s32 KEY;

  TABLE = (PORT_BE32(s32) *)IdentFind2(STR_SFX_TABLE);
  COUNT = PORT_RD32(s32, *TABLE++);
  ROWS = (SoundSfxEntry *)TABLE;
  FIRST = 0;
  LAST = COUNT - 1;
  while (FIRST <= LAST) {
    MIDDLE = FIRST + ((LAST - FIRST) >> 1);
    KEY = PORT_RD32(s32, ROWS[MIDDLE].KEY);
    if (KEY < NUMBER) {
      FIRST = MIDDLE + 1;
    } else if (KEY > NUMBER) {
      LAST = MIDDLE - 1;
    } else {
      return (sptr)PORT_BPTR(char, ROWS[MIDDLE].NAME);
    }
  }
  NAME = 0;
  for (i = 0; i < COUNT; i++, ROWS++) {
    if ((u32)PORT_RD32(s32, ROWS->KEY) == (u32)NUMBER) {
      NAME = (sptr)PORT_BPTR(char, ROWS->NAME);
      break;
    }
  }
  ConsoleSetHidden(0);
  return NAME;
}
#pragma pop

/* tu file SFXFind */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
// whether the slot has a sound and the sound still plays
static inline u8 is_playing(Slot80339F08 *SLOT) {
  u8 RESULT = 0;
  if ((SLOT->FLAGS & SLOT_USED) && SLOT->is_active()) {
    RESULT = 1;
  }
  return RESULT;
}

// a macro, because each of the three rows of slots has to be read directly to give the original's code
#define DEFINE_FIND(FUNCTION, ROW, ROW_SLOTS) \
static inline s8 FUNCTION(char *LABEL) { \
  Slot80339F08 *SLOT; \
  s32 i; \
  for (i = 0; i < ROW_SLOTS; i++) { \
    SLOT = &ROW[(u8)i]; \
    if (is_playing(SLOT)) { \
      uptr SOUND = (uptr)IdentFind2(LABEL); \
      if (SOUND == (uptr)IdentFind2(PORT_BPTR(char, SLOT->SOUND->NAME))) return i; \
    } \
  } \
  return -1; \
}
DEFINE_FIND(find_effect, SFX_SLOTS, EFFECT_SLOTS)
DEFINE_FIND(find_music, BGM_SLOTS, MUSIC_SLOTS)
DEFINE_FIND(find_ambience, (*(Slot80339F08 (*)[AMBIENCE_SLOTS])&ENV_SLOTS), AMBIENCE_SLOTS)
#undef DEFINE_FIND
}

#pragma force_active on
// the slot an effect plays in, -1 when it doesn't play
extern "C" s8 SFXFind(char *LABEL) {
  Slot80339F08 *SLOT;
  s32 i;
  for (i = 0; i < EFFECT_SLOTS; i++) {
    SLOT = &SFX_SLOTS[(u8)i];
    if (is_playing(SLOT)) {
      uptr SOUND = (uptr)IdentFind2(LABEL);
      if (SOUND == (uptr)IdentFind2(PORT_BPTR(char, SLOT->SOUND->NAME))) {
        return i;
      }
    }
  }
  return -1;
}
#pragma pop

/* tu file BGMFind */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
// the same for music
extern "C" s8 BGMFind(char *LABEL) {
  Slot80339F08 *SLOT;
  s32 i;
  for (i = 0; i < MUSIC_SLOTS; i++) {
    SLOT = &BGM_SLOTS[(u8)i];
    if (is_playing(SLOT)) {
      uptr SOUND = (uptr)IdentFind2(LABEL);
      if (SOUND == (uptr)IdentFind2(PORT_BPTR(char, SLOT->SOUND->NAME))) {
        return i;
      }
    }
  }
  return -1;
}
#pragma pop

/* tu file SoundTick */
#pragma push
#ifdef __MWERKS__
u8 BasesIsOpen(void);
#else
PORT_C_ENTRY s32 BasesIsOpen(void);
#endif

PORT_C_BEGIN
void SFXTick(struct Slot80339F08 *SLOT);
void ENVTick(struct Slot80339F08 *SLOT);
void BGMTick(struct Slot80339F08 *SLOT);
PORT_C_END

// on a map in the fog of war the music steps back behind the sounds around
#define FOG_MUSIC 55
#define FOG_AMBIENCE 135

#pragma force_active on
// moves all sounds on by one tick, called by the sound thread
void SoundTick(void) {
  s32 i;

  for (i = 0; i < MUSIC_SLOTS; i++) {
    BGMTick(&BGM_SLOTS[i]);
  }
  for (i = 0; i < AMBIENCE_SLOTS; i++) {
    ENVTick(&ENV_SLOTS[i]);
  }
  for (i = 0; i < EFFECT_SLOTS; i++) {
    SFXTick(&SFX_SLOTS[i]);
  }
  lbl_80375D99 = BGM_VOLUME;
  lbl_80375D9B = SFX_VOLUME;
  lbl_80375D9D = BGM_SCRIPT_VOLUME;
  lbl_80375D9F = ENV_SCRIPT_VOLUME;
  // the two volumes of the fog go to where they should be, one percent a tick
  if (lbl_80375DA0 > lbl_80375DA2) {
    lbl_80375DA1 = lbl_80375DA0;
    lbl_80375DA0 = lbl_80375DA0 - 1;
    if (lbl_80375DA0 < lbl_80375DA2) {
      lbl_80375DA0 = lbl_80375DA2;
    }
  }
  if (lbl_80375DA0 < lbl_80375DA2) {
    lbl_80375DA1 = lbl_80375DA0;
    lbl_80375DA0 = lbl_80375DA0 + 1;
    if (lbl_80375DA0 > lbl_80375DA2) {
      lbl_80375DA0 = lbl_80375DA2;
    }
  }
  // the two limits here set the volume of the music, but steps of one never get past the target
  if (lbl_80375DA3 > lbl_80375DA5) {
    lbl_80375DA4 = lbl_80375DA3;
    lbl_80375DA3 = lbl_80375DA3 - 1;
    if (lbl_80375DA3 < lbl_80375DA5) {
      lbl_80375DA0 = lbl_80375DA5;
    }
  }
  if (lbl_80375DA3 < lbl_80375DA5) {
    lbl_80375DA4 = lbl_80375DA3;
    lbl_80375DA3 = lbl_80375DA3 + 1;
    if (lbl_80375DA3 > lbl_80375DA5) {
      lbl_80375DA0 = lbl_80375DA5;
    }
  }
  if (SOUND_STATE & SOUND_IN_FOG) {
    if ((lbl_803753B0 & EVENT_SUSPENDED) || BasesIsOpen() || SallyIsOpen()) {
      lbl_80375DA2 = VOLUME_FULL;
      lbl_80375DA5 = VOLUME_FULL;
    } else {
      lbl_80375DA2 = FOG_MUSIC;
      lbl_80375DA5 = FOG_AMBIENCE;
    }
  } else {
    lbl_80375DA2 = VOLUME_FULL;
    lbl_80375DA5 = VOLUME_FULL;
  }
  SndTick();
}
#pragma pop

/* tu file SoundLoad */
#pragma push
#ifdef PORT_GAME_SDK
u32 OSGetSoundMode(void);
#endif

// the records of sound/gcfesnd.bin stand one after the other, the last has the size 0
static inline SoundHead *next_sound(SoundHead *SOUND) {
  if (SOUND->SIZE == 0) return NULL;
  return (SoundHead *)((u8 *)SOUND + SOUND->SIZE);
}

static inline void reset_volumes(void) {
  BGM_VOLUME = VOLUME_FULL;
  SFX_VOLUME = VOLUME_FULL;
  BGM_SCRIPT_VOLUME = VOLUME_FULL;
  ENV_SCRIPT_VOLUME = VOLUME_FULL;
  lbl_80375DA0 = VOLUME_FULL;
  lbl_80375DA1 = VOLUME_FULL;
  lbl_80375DA2 = VOLUME_FULL;
  lbl_80375DA3 = VOLUME_FULL;
  lbl_80375DA4 = VOLUME_FULL;
  lbl_80375DA5 = VOLUME_FULL;
  MAP_REVERB = 0;
}

// as the console is set up
static inline void set_output(void) {
  if (OSGetSoundMode() == 1) {
    SndSetOutput(1);
  } else {
    SndSetOutput(0);
  }
}

#pragma opt_common_subs off
#pragma force_active on
// loads the files of the sound and gives each sound its name
void SoundLoad(void) {
  SoundHead *SOUND;
  SndLoadBanks(STR_SOUND_BANKS);
#ifdef PORT_AURORA
  fepor_boot_phase("sound project loaded");
#endif
  SndPushCommonGroups(0);
#ifdef PORT_AURORA
  fepor_boot_phase("sound samples loaded");
#endif
  SndLoadNothing();
  SndLoadSongs(STR_SOUND_BANKS);
#ifdef PORT_AURORA
  fepor_boot_phase("sound tables loaded");
#endif
  SOUND = (SoundHead *)ModuleLoad(STR_SOUND_BIN);
#ifdef PORT_AURORA
  fepor_boot_phase("sound effects loaded");
#endif
  for (; next_sound(SOUND) != NULL; SOUND = next_sound(SOUND)) {
    IdentAdd(PORT_BPTR(char, SOUND->NAME), SOUND);
  }
  reset_volumes();
  set_output();
}
#pragma pop

/* tu file SoundInit */
#pragma push
#ifdef PORT_GAME_SDK
void *VISetPostRetraceCallback(void (*)(void));
#endif

#ifdef PORT_AURORA
static void audioRetrace(u32 COUNT) {
  (void)COUNT;
  SndRetrace();
}
#endif

#pragma opt_common_subs off
#pragma force_active on
// starts the sound library. the game leaves the files to the sound thread and calls it with 0
void SoundInit(u8 LOADS_FILES) {
  SoundHead *SOUND;

  DiscFileQueueInit();
  SndInit();
#ifdef PORT_AURORA
  VISetPostRetraceCallback(audioRetrace);
#else
  VISetPostRetraceCallback(SndRetrace);
#endif
  if (LOADS_FILES) {
    SndLoadBanks(STR_SOUND_BANKS);
    SndPushCommonGroups(NULL);
    SndLoadNothing();
    SndLoadSongs(STR_SOUND_BANKS);
    for (SOUND = (SoundHead *)ModuleLoad(STR_SOUND_BIN); next_sound(SOUND) != NULL; SOUND = next_sound(SOUND)) {
      IdentAdd(PORT_BPTR(char, SOUND->NAME), SOUND);
    }
    reset_volumes();
    set_output();
  }
}
#pragma pop

/* tu file SoundSetFog */
#pragma push
#pragma force_active on
void SoundSetFog(u8 IN_FOG) {
  if (IN_FOG) {
    SOUND_STATE |= SOUND_IN_FOG;
  } else {
    SOUND_STATE &= ~SOUND_IN_FOG;
  }
}
#pragma pop

/* tu file SoundStopAll */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_dead_assignments off

extern "C" {
static inline u8 is_50_hz(void) {
  u8 RESULT = 0;
  if ((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60)) {
    RESULT = 1;
  }
  return RESULT;
}

// how many milliseconds a tick lasts
static inline f32 tick_length(void) {
  if (is_50_hz()) {
    return 20.0f;
  }
  return 1000.0f / 60.0f;
}

static inline s32 to_ticks(s32 MILLISECONDS, f32 LENGTH) {
  return MILLISECONDS / LENGTH;
}

// the volume of the slot goes to LEVEL
static inline void start_level_fade(Slot80339F08 *SLOT, u8 LEVEL, s16 MILLISECONDS) {
  s16 TICKS;

  TICKS = to_ticks(MILLISECONDS, tick_length());
  if (TICKS <= 0) {
    TICKS = 1;
  }
  SLOT->FADE_FROM = SLOT->LEVEL;
  SLOT->FADE_TO = LEVEL;
  SLOT->FADE_TICKS = TICKS;
  SLOT->FADE_TIME = 0;
}

static inline void stop_slot(Slot80339F08 *SLOT, s16 MILLISECONDS) {
  if (SLOT->FLAGS & SLOT_USED) {
    if (MILLISECONDS <= 0) {
      SLOT->stop();
    } else if (!(SLOT->FLAGS & SLOT_STOPS)) {
      start_level_fade(SLOT, 0, MILLISECONDS);
      SLOT->FLAGS |= SLOT_STOPS;
    }
  }
}

static inline void stop_effect(s8 INDEX, s16 MILLISECONDS) {
  s32 i = INDEX;
  if (i < 0) return;
  stop_slot(&SFX_SLOTS[i], MILLISECONDS);
}
}

#pragma force_active on
extern "C" {
// stops everything, over some milliseconds or at once for 0, and drops the sound banks of the units
void SoundStopAll(s32 MILLISECONDS) {
  Slot80339F08 *SLOT;
  s32 i;
  Slot80339F08 *EFFECT;
  char *PREFIX;
  char *NAME;

  for (i = 0, SLOT = BGM_SLOTS; i < MUSIC_SLOTS; i++, SLOT++) {
    stop_slot(SLOT, (s16)MILLISECONDS);
  }
  for (i = 0, SLOT = (*(Slot80339F08 (*)[AMBIENCE_SLOTS])&ENV_SLOTS); i < AMBIENCE_SLOTS; i++, SLOT++) {
    stop_slot(SLOT, (s16)MILLISECONDS);
  }
  EFFECT = SFX_SLOTS;
  for (SLOT = EFFECT, i = 0; i < EFFECT_SLOTS; i++, SLOT++) {
    stop_slot(SLOT, (s16)MILLISECONDS);
  }
  // the sounds out of those banks can't fade any more
  for (i = 0; i < EFFECT_SLOTS; i++, EFFECT++) {
    if (EFFECT->FLAGS & SLOT_USED) {
      PREFIX = STR_SFX_ARAM;
      NAME = PORT_BPTR(char, EFFECT->SOUND->NAME);
      while (*NAME) {
        if (!*PREFIX) {
          stop_effect(i, 0);
          break;
        }
        if (*PREFIX++ != *NAME++) break;
      }
    }
  }
  SndFreeGroups();
}
}
#pragma pop

/* tu file SFXStop */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_dead_assignments off

#pragma force_active on
extern "C" {
// stops one effect by its slot
void SFXStop(s8 INDEX, s16 MILLISECONDS) {
  if (INDEX < 0) return;
  stop_slot(&SFX_SLOTS[INDEX], MILLISECONDS);
}
}
#pragma pop

/* tu file SFXPlayAtVec */
#pragma push
#include "game/vec3.h"
#pragma force_active on
// plays an effect at a place
void SFXPlayAtVec(void *LABEL, Vec POSITION, s32 LEVEL) {
#ifdef __MWERKS__
  (*(void (*)(void *, f32, f32, f32, s32))&(*(void (*)(void *, f32, f32, f32, s32))&SFXPlayAt))(LABEL, POSITION.x, POSITION.y, POSITION.z, LEVEL);
#else
  SFXPlayAt((const char *)LABEL, LEVEL, POSITION.x, POSITION.y, POSITION.z);
#endif
}
#pragma pop

/* tu file SFXPlayAt */
#pragma push
#pragma force_active on
// the same, and returns its slot or -1
s8 SFXPlayAt(const char *LABEL, s32 LEVEL, f32 X, f32 Y, f32 Z) {
  s8 INDEX;
  struct Slot80339F08 *SLOT;

  INDEX = SFXPlay(LABEL, LEVEL);
  if (INDEX == -1) {
    return -1;
  }
  SLOT = &SFX_SLOTS[(u8)INDEX];
  SLOT->POSITION.x = X;
  SLOT->POSITION.y = Y;
  SLOT->POSITION.z = Z;
  SLOT->FLAGS |= SLOT_HAS_POSITION;
  return INDEX;
}
#pragma pop

/* tu file SFXPlay */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_dead_assignments off

// the tables of the three kinds of sound
#ifdef __MWERKS__
extern "C" {
extern u8 lbl_8029C674[];
extern u8 lbl_8029C6E4[];
extern u8 lbl_8029C754[];
}
#else
extern const Slot80339F08Ops lbl_8029C674;
extern const Slot80339F08Ops lbl_8029C6E4;
extern const Slot80339F08Ops lbl_8029C754;
#endif

extern "C" {
#ifdef __MWERKS__
static inline void construct(Slot80339F08 *SLOT, SlotData80339F08 *SOUND, u8 *TABLE) {
  if (SLOT) {
    Slot80339F08Raw *RAW = (Slot80339F08Raw *)SLOT;
    RAW->VT = VTABLE_ADDRESS_8028EBE0(lbl_8029C7C4);
    SLOT->SOUND = SOUND;
    RAW->VT = TABLE;
  }
}
#else
static inline void construct(Slot80339F08 *SLOT, SlotData80339F08 *SOUND, const Slot80339F08Ops &OPS) {
  SLOT->SOUND = SOUND;
  SLOT->OPS = &OPS;
}
#endif

static inline s8 find_free_effect(void) {
  s32 i;
  for (i = 0; i < EFFECT_SLOTS; i++) {
    if (!(SFX_SLOTS[i].FLAGS & SLOT_USED)) return i;
  }
  return -1;
}

// puts a sound in a slot. the slot starts it when DELAY has run out
static inline void init_slot(Slot80339F08 *SLOT, SlotData80339F08 *SOUND) {
  s32 DELAY;
  u8 SOUND_DELAY;

  switch (SOUND->FLAGS & SOUND_KIND) {
  case SOUND_SAMPLE:
    construct(SLOT, SOUND, lbl_8029C754);
    break;
  case SOUND_SEQUENCE:
    construct(SLOT, SOUND, lbl_8029C6E4);
    break;
  case SOUND_STREAM:
    construct(SLOT, SOUND, lbl_8029C674);
    break;
  }
  SLOT->FLAGS = SLOT_USED;
  SLOT->VOLUME = SOUND->VOLUME;
  SLOT->PAN = SOUND->PAN;
  SLOT->SURROUND = 0;
  SLOT->REVERB = (SOUND->FLAGS & SOUND_IS_MUSIC) ? 0 : SOUND->REVERB;
  SLOT->PITCH = (SOUND->FLAGS & SOUND_IS_MUSIC) ? 0 : PORT_RD16(s16, SOUND->PITCH);
  SLOT->DISTANCE = (SOUND->FLAGS & SOUND_IS_MUSIC) ? (u16)1000 : PORT_RD16(u16, SOUND->DISTANCE);
  SLOT->LEVEL = VOLUME_FULL;
  SLOT->LAST_LEVEL = 0;
  SOUND_DELAY = (SOUND->FLAGS & SOUND_IS_MUSIC) ? 0 : SOUND->DELAY;
  DELAY = SOUND_DELAY + 1;
  if (DELAY > 0xFF) DELAY = 0xFF;
  if (DELAY == 0) DELAY = 1;
  SLOT->DELAY = DELAY;
}
}

#pragma force_active on
extern "C" {
// plays an effect and returns its slot. -1 when all slots are taken, or while an event is skipped
s8 SFXPlay(const char *LABEL, s32 LEVEL) {
  s8 INDEX;
  Slot80339F08 *SLOT;
#ifdef FEPOR_RUNTIME
  fepor_sound_trace("play", LABEL, LEVEL, 0);
#endif

  INDEX = find_free_effect();
  if (INDEX == -1) return -1;
  if (lbl_803753B0 & EVENT_SKIPPED) return -1;
  SLOT = &SFX_SLOTS[(u8)INDEX];
#ifdef __MWERKS__
  init_slot(SLOT, (SlotData80339F08 *)IdentFind2(LABEL));
#else
  SlotData80339F08 *SOUND = (SlotData80339F08 *)IdentFind2(LABEL);
  if (SOUND == NULL) return -1;
#ifdef FEPOR_RUNTIME
  // a skipped phase is silent, as a skipped event is above
  if (fepor_pace_silent(LABEL, LEVEL)) return -1;
#endif
  init_slot(SLOT, SOUND);
#ifdef FEPOR_RUNTIME
  if (getenv("FEPOR_AUDIO_TRACE"))
    fprintf(stderr, "fepor: effect request %llu %s\n", fepor_audio_dump_frames(), LABEL);
#endif
#endif
  SLOT->LEVEL = LEVEL;
  start_level_fade(SLOT, LEVEL, 1);
  return INDEX;
}
}
#pragma pop

/* tu file ENVStopAll */
#pragma push
#pragma cplusplus on
#pragma opt_dead_assignments off
#pragma use_lmw_stmw on

extern "C" {
// the ticks as a halfword from the start, in ENVStopAll and BGMStopAll the original's registers come only from this one
static inline s32 to_short_ticks(s32 MILLISECONDS, f32 LENGTH) {
  return (s16)(MILLISECONDS / LENGTH);
}

static inline void start_level_fade_short(Slot80339F08 *SLOT, u8 LEVEL, s16 MILLISECONDS) {
  s16 TICKS;

  TICKS = to_short_ticks(MILLISECONDS, tick_length());
  if (TICKS <= 0) {
    TICKS = 1;
  }
  SLOT->FADE_FROM = SLOT->LEVEL;
  SLOT->FADE_TO = LEVEL;
  SLOT->FADE_TICKS = TICKS;
  SLOT->FADE_TIME = 0;
}
}

#pragma force_active on
extern "C" {
// stops the sounds of the map
void ENVStopAll(s32 MILLISECONDS) {
  Slot80339F08 *SLOT;
  s32 i;

  for (i = 0; i < AMBIENCE_SLOTS; i++) {
    SLOT = &(*(Slot80339F08 (*)[AMBIENCE_SLOTS])&ENV_SLOTS)[i];
    if (SLOT->FLAGS & SLOT_USED) {
      if ((s16)MILLISECONDS <= 0) {
        SLOT->stop();
      } else if (!(SLOT->FLAGS & SLOT_STOPS)) {
        start_level_fade_short(SLOT, 0, MILLISECONDS);
        SLOT->FLAGS |= SLOT_STOPS;
      }
    }
  }
}
}
#pragma pop

/* tu file ENVStop */
#pragma push
#pragma cplusplus on
#pragma opt_dead_assignments off
#pragma use_lmw_stmw on

#pragma force_active on
extern "C" {
// stops one of them by its name
void ENVStop(char *LABEL, s16 MILLISECONDS) {
  s8 INDEX;
  Slot80339F08 *SLOT;
#ifdef FEPOR_RUNTIME
  fepor_sound_trace("unplace", LABEL, MILLISECONDS, 0);
#endif

  INDEX = find_ambience(LABEL);
  if (INDEX == -1) return;
  SLOT = &(*(Slot80339F08 (*)[AMBIENCE_SLOTS])&ENV_SLOTS)[(u8)INDEX];
  if (MILLISECONDS <= 0) {
    SLOT->stop();
    return;
  }
  if (!(SLOT->FLAGS & SLOT_STOPS)) {
    start_level_fade(SLOT, 0, MILLISECONDS);
    SLOT->FLAGS |= SLOT_STOPS;
  }
}
}
#pragma pop

/* tu file ENVPlayAt */
#pragma push
#pragma force_active on
// starts a sound of the map that is somewhere on it, as a river is
s8 ENVPlayAt(char *LABEL, u8 LEVEL, s16 MILLISECONDS, f32 X, f32 Y, f32 Z) {
  s8 INDEX = ENVPlay(LABEL, LEVEL, MILLISECONDS);
  if (INDEX >= 0) {
    struct Slot80339F08 *SLOT = &ENV_SLOTS[INDEX];
#ifdef FEPOR_RUNTIME
    if (getenv("FEPOR_AUDIO_TRACE"))
      fprintf(stderr, "fepor: positional effect request %llu %s\n", fepor_audio_dump_frames(), LABEL);
#endif
    SLOT->POSITION.x = X;
    SLOT->POSITION.y = Y;
    SLOT->POSITION.z = Z;
    SLOT->FLAGS |= SLOT_HAS_POSITION;
  }
  return INDEX;
}
#pragma pop

/* tu file ENVPlay */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_dead_assignments off

extern "C" {
static inline s8 find_free_ambience(void) {
  s32 i;
  for (i = 0; i < AMBIENCE_SLOTS; i++) {
    if (!((*(Slot80339F08 (*)[AMBIENCE_SLOTS])&ENV_SLOTS)[i].FLAGS & SLOT_USED)) return i;
  }
  return -1;
}
}

#pragma force_active on
extern "C" {
// starts one that is heard everywhere. it comes up to LEVEL
s8 ENVPlay(char *LABEL, u8 LEVEL, s16 MILLISECONDS) {
  s8 INDEX;
  Slot80339F08 *SLOT;
#ifdef FEPOR_RUNTIME
  fepor_sound_trace("place", LABEL, LEVEL, MILLISECONDS);
#endif

  INDEX = find_free_ambience();
  if (INDEX >= 0) {
    SLOT = &(*(Slot80339F08 (*)[AMBIENCE_SLOTS])&ENV_SLOTS)[(u8)INDEX];
    init_slot(SLOT, (SlotData80339F08 *)IdentFind2(LABEL));
    SLOT->LEVEL = 0;
    start_level_fade(SLOT, LEVEL, MILLISECONDS);
    SLOT->PAN = SOUND_CENTER;
    SLOT->SURROUND = SOUND_CENTER;
  }
  return INDEX;
}
}
#pragma pop

/* tu file BGMResumeAll */
#pragma push
#pragma cplusplus on
#pragma opt_dead_assignments off

extern "C" {
static inline void resume_slot(Slot80339F08 *SLOT, s16 TICKS) {
    u8 LEVEL;
    if (TICKS <= 0) {
        TICKS = 1;
    }
    SLOT->resume();
    LEVEL = SLOT->RESUME_LEVEL;
    SLOT->FADE_FROM = 0;
    SLOT->FADE_TO = LEVEL;
    SLOT->FADE_TICKS = TICKS;
    SLOT->FADE_TIME = 0;
}
}
#pragma force_active on
extern "C" {
// the music that was paused goes on, from silence up to where it was
void BGMResumeAll(s32 MILLISECONDS) {
    s32 i;
    Slot80339F08 *SLOT;
    s16 LENGTH = MILLISECONDS;

    for (i = 0; i < MUSIC_SLOTS; i++) {
        SLOT = &BGM_SLOTS[i];
        if ((SLOT->FLAGS & SLOT_USED) && SLOT->is_paused()) {
            resume_slot(SLOT, to_ticks(LENGTH, tick_length()));
        }
    }
}
}
#pragma pop

/* tu file BGMPauseAll */
#pragma push
#pragma cplusplus on
#pragma opt_dead_assignments off

#pragma force_active on
extern "C" {
// pauses all music
void BGMPauseAll(s32 MILLISECONDS) {
  Slot80339F08 *SLOT;
  s32 i;

  for (i = 0; i < MUSIC_SLOTS; i++) {
    SLOT = &BGM_SLOTS[i];
    if ((SLOT->FLAGS & SLOT_USED) && !SLOT->is_paused()) {
      if ((s16)MILLISECONDS <= 0) {
        if (!(SLOT->FLAGS & SLOT_PAUSES)) {
          SLOT->RESUME_LEVEL = SLOT->LEVEL;
        }
        SLOT->pause();
      } else if (!(SLOT->FLAGS & SLOT_PAUSES)) {
        s16 TICKS = to_ticks((s16)MILLISECONDS, tick_length());
        if (TICKS <= 0) {
          TICKS = 1;
        }
        SLOT->RESUME_LEVEL = SLOT->LEVEL;
        SLOT->FADE_FROM = SLOT->LEVEL;
        SLOT->FADE_TO = 0;
        SLOT->FADE_TICKS = TICKS;
        SLOT->FADE_TIME = 0;
        SLOT->FLAGS |= SLOT_PAUSES;
      }
    }
  }
}
}
#pragma pop

/* tu file BGMStopAll */
#pragma push
#pragma cplusplus on
#pragma opt_dead_assignments off
#pragma use_lmw_stmw on

#pragma force_active on
extern "C" {
// stops all music
void BGMStopAll(s32 MILLISECONDS) {
  Slot80339F08 *SLOT;
  s32 i;
#ifdef FEPOR_RUNTIME
  fepor_sound_trace("stopall", "-", MILLISECONDS, 0);
#endif

  for (i = 0; i < MUSIC_SLOTS; i++) {
    SLOT = &BGM_SLOTS[i];
    if (SLOT->FLAGS & SLOT_USED) {
      if ((s16)MILLISECONDS <= 0) {
        SLOT->stop();
      } else if (!(SLOT->FLAGS & SLOT_STOPS)) {
        start_level_fade_short(SLOT, 0, MILLISECONDS);
        SLOT->FLAGS |= SLOT_STOPS;
      }
    }
  }
}
}
#pragma pop

/* tu file BGMStop */
#pragma push
#pragma cplusplus on
#pragma opt_dead_assignments off
#pragma use_lmw_stmw on

#pragma force_active on
extern "C" {
// stops one piece of music by its name
void BGMStop(char *LABEL, s16 MILLISECONDS) {
  s8 INDEX;
  Slot80339F08 *SLOT;
#ifdef FEPOR_RUNTIME
  fepor_sound_trace("stop", LABEL, MILLISECONDS, 0);
#endif

  INDEX = find_music(LABEL);
  if (INDEX == -1) return;
  SLOT = &BGM_SLOTS[(u8)INDEX];
  if (MILLISECONDS <= 0) {
    SLOT->stop();
    return;
  }
  if (!(SLOT->FLAGS & SLOT_STOPS)) {
    start_level_fade(SLOT, 0, MILLISECONDS);
    SLOT->FLAGS |= SLOT_STOPS;
  }
}
}
#pragma pop

/* tu file BGMPlayIn */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_dead_assignments off

#pragma force_active on
extern "C" {
// starts music in a slot in place of what plays there. -1 when it plays already
s8 BGMPlayIn(s32 INDEX, char *LABEL, u8 LEVEL, s16 MILLISECONDS) {
  Slot80339F08 *SLOT;
#ifdef FEPOR_RUNTIME
  fepor_sound_trace("music", LABEL, LEVEL, MILLISECONDS);
#endif

  SLOT = &BGM_SLOTS[(u8)INDEX];
  if (find_music(LABEL) != -1) return -1;
  if (is_playing(SLOT)) SLOT->stop();
  init_slot(SLOT, (SlotData80339F08 *)IdentFind2(LABEL));
  SLOT->LEVEL = 0;
  start_level_fade(SLOT, LEVEL, MILLISECONDS);
  return INDEX;
}
}
#pragma pop

/* tu file BGMPlay */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
static inline s8 find_free_music(void) {
  s32 i;
  for (i = 0; i < MUSIC_SLOTS; i++) {
    if (!(BGM_SLOTS[i].FLAGS & SLOT_USED)) return i;
  }
  return -1;
}
}

#pragma force_active on
extern "C" {
// starts music in a free slot
s8 BGMPlay(char *LABEL, s32 MILLISECONDS) {
  s8 INDEX;
  if (find_music(LABEL) != -1) return -1;
  INDEX = find_free_music();
  if (INDEX == -1) return -1;
  return (*(s8 (*)(u8, char *, s32, s32))&(*(s8 (*)(u8, char *, s32, s32))&BGMPlayIn))(INDEX, LABEL, VOLUME_FULL, MILLISECONDS);
}
}
#pragma pop

/* tu file SoundFadeTo */
#pragma push
#pragma optimization_level 2

static inline u8 is_50_hz_c(void) {
  u8 RESULT = 0;
  if ((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60)) {
    RESULT = 1;
  }
  return RESULT;
}

static inline f32 tick_length_c(void) {
  if (is_50_hz_c()) {
    return 20.0f;
  }
  return 1000.0f / 60.0f;
}

static inline s32 to_ticks_c(s32 MILLISECONDS, f32 LENGTH) {
  return MILLISECONDS / LENGTH;
}

#pragma force_active on
// the volume of one sound goes to a level
void SoundFadeTo(u8 *SOUND, u8 LEVEL, s16 MILLISECONDS) {
  struct Slot80339F08 *SLOT = (struct Slot80339F08 *)SOUND;
  s16 TICKS;

  TICKS = to_ticks_c(MILLISECONDS, tick_length_c());
  if (TICKS <= 0) {
    TICKS = 1;
  }
  SLOT->FADE_FROM = SLOT->LEVEL;
  SLOT->FADE_TO = LEVEL;
  SLOT->FADE_TICKS = TICKS;
  SLOT->FADE_TIME = 0;
}
#pragma pop

/* tu file SoundResume */
#pragma push
#pragma cplusplus on

extern "C" {
static inline void start_resume_fade(Slot80339F08 *SLOT, u8 LEVEL, s16 TICKS) {
  SLOT->FADE_FROM = 0;
  SLOT->FADE_TO = LEVEL;
  SLOT->FADE_TICKS = TICKS;
  SLOT->FADE_TIME = 0;
}
}

#pragma opt_propagation off
#pragma force_active on
extern "C" {
// BGMResumeAll for one
void SoundResume(Slot80339F08 *SLOT, s16 MILLISECONDS) {
  s32 TICKS;
  f32 LENGTH;
  if (SLOT->is_paused()) {
    LENGTH = tick_length();
    TICKS = (s16)(MILLISECONDS / LENGTH);
    if (TICKS <= 0) {
      TICKS = 1;
    }
    SLOT->resume();
    start_resume_fade(SLOT, SLOT->RESUME_LEVEL, TICKS);
  }
}
}
#pragma pop

/* tu file SoundPause */
#pragma push
#pragma cplusplus on

extern "C" {
// tick_length again. the original's registers in SoundPause come from a bool in place of the byte
static inline bool is_50_hz_bool(void) {
  return (lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60);
}

static inline f32 tick_length_bool(void) {
  return is_50_hz_bool() ? 20.0f : 1000.0f / 60.0f;
}
}

#pragma force_active on
extern "C" {
// BGMPauseAll for one
void SoundPause(Slot80339F08 *SLOT, s16 MILLISECONDS) {
  s16 TICKS;

  if (SLOT->is_paused()) return;
  if (MILLISECONDS <= 0) {
    if (!(SLOT->FLAGS & SLOT_PAUSES)) {
      SLOT->RESUME_LEVEL = SLOT->LEVEL;
    }
    SLOT->pause();
    return;
  }
  if (!(SLOT->FLAGS & SLOT_PAUSES)) {
    TICKS = (s32)(MILLISECONDS / tick_length_bool());
    if (TICKS <= 0) TICKS = 1;
    SLOT->RESUME_LEVEL = SLOT->LEVEL;
    SLOT->FADE_FROM = SLOT->LEVEL;
    SLOT->FADE_TO = 0;
    SLOT->FADE_TICKS = TICKS;
    SLOT->FADE_TIME = 0;
    SLOT->FLAGS |= SLOT_PAUSES;
  }
}
}
#pragma pop

/* tu file SoundStop */
#pragma push
#pragma cplusplus on

#pragma opt_propagation off
#pragma force_active on
extern "C" {
// stops one sound
void SoundStop(Slot80339F08 *SLOT, s32 MILLISECONDS) {
  s32 TICKS;
  f32 LENGTH;

  if ((s16)MILLISECONDS <= 0) {
    SLOT->stop();
    return;
  }
  if (!(SLOT->FLAGS & SLOT_STOPS)) {
    LENGTH = tick_length();
    TICKS = (s16)((s16)MILLISECONDS / LENGTH);
    if (TICKS <= 0) {
      TICKS = 1;
    }
    SLOT->FADE_FROM = SLOT->LEVEL;
    SLOT->FADE_TO = 0;
    SLOT->FADE_TICKS = TICKS;
    SLOT->FADE_TIME = 0;
    SLOT->FLAGS |= SLOT_STOPS;
  }
}
}
#pragma pop

/* tu file SFXTick */
#pragma push
#pragma cplusplus on

// a slot has a second table, VOICE
#ifdef __MWERKS__
struct Voice {
  u8 pad0[0x18];
  virtual void play(u8 VOLUME, u8 PAN, u8 REVERB, u16 PITCH);
  virtual void update();
};
#define SOUND_VOICE(SLOT) ((Voice *)(SLOT))
#else
#define SOUND_VOICE(SLOT) (SLOT)
#endif

extern "C" {
s32 SoundPlace(Slot80339F08 *SLOT);

static inline void step_fade(Slot80339F08 *SLOT) {
  if (SLOT->FADE_TIME <= SLOT->FADE_TICKS) {
    SLOT->LEVEL = (f32)SLOT->FADE_FROM + (f32)SLOT->FADE_TIME * ((f32)SLOT->FADE_TO - (f32)SLOT->FADE_FROM) / (f32)SLOT->FADE_TICKS;
    SLOT->FADE_TIME++;
    if (SLOT->FADE_TIME > SLOT->FADE_TICKS && (SLOT->FLAGS & SLOT_PAUSES)) {
      SLOT->pause();
      SLOT->FLAGS &= ~SLOT_PAUSES;
    }
    if (SLOT->FADE_TIME > SLOT->FADE_TICKS && (SLOT->FLAGS & SLOT_STOPS)) {
      SLOT->stop();
      SLOT->FLAGS &= ~SLOT_STOPS;
    }
  }
}

// PERCENT is what the distance leaves of it
static inline void set_effect_volume(Slot80339F08 *SLOT, s32 PERCENT) {
  u8 EFFECTS = SFX_VOLUME * PERCENT / 100;
  SLOT->VOLUME = EFFECTS * (SLOT->LEVEL * SLOT->sound_volume()) / 10000;
}
}

#pragma force_active on
extern "C" {
// a tick of an effect. until its delay is over it only waits, then it starts, and from then on the volume, the side and the
// rest go to the sound library each tick
void SFXTick(Slot80339F08 *SLOT) {
  s32 PERCENT = 100;

  if (!(SLOT->FLAGS & SLOT_USED)) return;
  if (SLOT->DELAY == 0) {
    if (SLOT->FLAGS & SLOT_HAS_POSITION) {
      PERCENT = SoundPlace(SLOT);
    }
    step_fade(SLOT);
    if (SLOT->LEVEL != SLOT->LAST_LEVEL || SFX_VOLUME != lbl_80375D9B || (SLOT->FLAGS & SLOT_HAS_POSITION)) {
      set_effect_volume(SLOT, PERCENT);
      SLOT->LAST_LEVEL = SLOT->LEVEL;
    }
    SOUND_VOICE(SLOT)->update();
    if (!is_playing(SLOT)) {
      SLOT->FLAGS &= ~SLOT_USED;
    }
  } else {
    SLOT->DELAY--;
    if (SLOT->DELAY == 0) {
      if (SLOT->FLAGS & SLOT_HAS_POSITION) {
        PERCENT = SoundPlace(SLOT);
      }
      set_effect_volume(SLOT, PERCENT);
      SOUND_VOICE(SLOT)->play(SLOT->VOLUME, SLOT->PAN, SLOT->REVERB, SLOT->PITCH);
      SOUND_VOICE(SLOT)->update();
    }
  }
}
}
#pragma pop

/* tu file ENVTick */
#pragma push
#pragma cplusplus on

extern "C" {
static inline void set_ambience_volume(Slot80339F08 *SLOT, s32 PERCENT) {
  u8 AMBIENCE = lbl_80375DA3 * (ENV_SCRIPT_VOLUME * PERCENT) / 10000;
  u8 OPTION = BGM_VOLUME;
  SLOT->VOLUME = AMBIENCE * (OPTION * (SLOT->LEVEL * SLOT->sound_volume())) / 1000000;
}
}

#pragma force_active on
extern "C" {
// a tick of a sound of the map. it looks at the fog volume of the music for a change, not at its own
void ENVTick(Slot80339F08 *SLOT) {
  s32 PERCENT = 100;

  if (!(SLOT->FLAGS & SLOT_USED)) return;
  if (SLOT->DELAY == 0) {
    if (SLOT->FLAGS & SLOT_HAS_POSITION) {
      PERCENT = SoundPlace(SLOT);
    }
    step_fade(SLOT);
    if (SLOT->LEVEL != SLOT->LAST_LEVEL || BGM_VOLUME != lbl_80375D99 || ENV_SCRIPT_VOLUME != lbl_80375D9F || lbl_80375DA0 != lbl_80375DA1 ||
        (SLOT->FLAGS & SLOT_HAS_POSITION)) {
      set_ambience_volume(SLOT, PERCENT);
      SLOT->LAST_LEVEL = SLOT->LEVEL;
    }
    SOUND_VOICE(SLOT)->update();
    if (!is_playing(SLOT)) {
      SLOT->FLAGS &= ~SLOT_USED;
    }
  } else {
    SLOT->DELAY--;
    if (SLOT->DELAY == 0) {
      if (SLOT->FLAGS & SLOT_HAS_POSITION) {
        PERCENT = SoundPlace(SLOT);
      }
      set_ambience_volume(SLOT, PERCENT);
      SOUND_VOICE(SLOT)->play(SLOT->VOLUME, SLOT->PAN, SLOT->REVERB, SLOT->PITCH);
      SOUND_VOICE(SLOT)->update();
    }
  }
}
}
#pragma pop

/* tu file BGMTick */
#pragma push
#pragma cplusplus on

extern "C" {
// the first slot has the music of the map, the only one the fog turns down
static inline void set_music_volume(Slot80339F08 *SLOT, s32 PERCENT) {
  if ((u8 *)BGM_SLOTS == (u8 *)SLOT) {
    u8 MUSIC = BGM_SCRIPT_VOLUME * lbl_80375DA0 * PERCENT / 10000;
    u8 OPTION = BGM_VOLUME;
    SLOT->VOLUME = MUSIC * (OPTION * (SLOT->LEVEL * SLOT->sound_volume())) / 1000000;
  } else {
    u8 MUSIC = BGM_SCRIPT_VOLUME * PERCENT / 100;
    u8 OPTION = BGM_VOLUME;
    SLOT->VOLUME = MUSIC * (OPTION * (SLOT->LEVEL * SLOT->sound_volume())) / 1000000;
  }
}
}

#pragma force_active on
extern "C" {
// a tick of music
void BGMTick(Slot80339F08 *SLOT) {
  s32 PERCENT = 100;

  if (!(SLOT->FLAGS & SLOT_USED)) return;
  if (SLOT->DELAY == 0) {
    if (SLOT->FLAGS & SLOT_HAS_POSITION) {
      PERCENT = SoundPlace(SLOT);
    }
    step_fade(SLOT);
    if (SLOT->LEVEL != SLOT->LAST_LEVEL || BGM_VOLUME != lbl_80375D99 || BGM_SCRIPT_VOLUME != lbl_80375D9D || lbl_80375DA0 != lbl_80375DA1 ||
        (SLOT->FLAGS & SLOT_HAS_POSITION)) {
      set_music_volume(SLOT, PERCENT);
      SLOT->LAST_LEVEL = SLOT->LEVEL;
    }
    SOUND_VOICE(SLOT)->update();
    if (!is_playing(SLOT)) {
      SLOT->FLAGS &= ~SLOT_USED;
    }
  } else {
    SLOT->DELAY--;
    if (SLOT->DELAY == 0) {
      if (SLOT->FLAGS & SLOT_HAS_POSITION) {
        PERCENT = SoundPlace(SLOT);
      }
      set_music_volume(SLOT, PERCENT);
      SOUND_VOICE(SLOT)->play(SLOT->VOLUME, SLOT->PAN, SLOT->REVERB, SLOT->PITCH);
      SOUND_VOICE(SLOT)->update();
    }
  }
}
}
#pragma pop

/* tu file SoundPlace */
#pragma push
#pragma cplusplus on

extern "C" {
#ifdef PORT_GAME_SDK
void PSMTXMultVec(const f32 m[3][4], const Vec *src, Vec *dst);
void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
f32 PSVECMag(const Vec *v);
#endif
}

// so many tiles from the middle of the picture a sound is all on one side
#define SIDE_REACH 10.0f

#pragma force_active on
extern "C" {
// places a sound for the camera: which side it comes from, left to right and up to down, from its place against what the camera
// looks at. returns the percent of its volume that are left at its distance from the camera, 0 from DISTANCE tiles on
s32 SoundPlace(Slot80339F08 *SLOT) {
  Vec AWAY;
  Vec SOUND_SEEN;
  Vec TARGET_SEEN;
  Cam80375590 *CAMERA;
  f32 REACH;
  f32 SIDE;
  f32 HEIGHT;
  f32 FAR_AWAY;

  CAMERA = (Cam80375590 *)CameraGet();
  REACH = lbl_80375130;
  if (REACH <= 0.0f) {
    REACH = 1.0f;
  }
  SLOT->REVERB = MAP_REVERB + SLOT->sound_reverb();
  PSMTXMultVec(CAMERA->view, (Vec *)&SLOT->POSITION, &SOUND_SEEN);
  PSMTXMultVec(CAMERA->view, &CAMERA->at, &TARGET_SEEN);
  PSVECSubtract(&SOUND_SEEN, &TARGET_SEEN, &AWAY);
  if (0.0f == PSVECMag(&AWAY)) {
    SLOT->PAN = SOUND_CENTER;
    SLOT->SURROUND = SOUND_CENTER;
  } else {
    f32 EDGE = SIDE_REACH * REACH;
    SIDE = 64.0f * AWAY.x / EDGE;
    HEIGHT = -64.0f * AWAY.y / EDGE;
    if (SIDE < -64.0f) SIDE = -64.0f;
    if (SIDE > 63.0f) SIDE = 63.0f;
    if (HEIGHT < -64.0f) HEIGHT = -64.0f;
    if (HEIGHT > 63.0f) HEIGHT = 63.0f;
    SLOT->PAN = 64.0f + SIDE;
    SLOT->SURROUND = 64.0f + HEIGHT;
  }
  PSVECSubtract((Vec *)&SLOT->POSITION, &CAMERA->pos, &AWAY);
  REACH *= SLOT->sound_distance();
  FAR_AWAY = PSVECMag(&AWAY);
  if (FAR_AWAY > REACH) FAR_AWAY = REACH;
  return Ease(0, 100.0f, 0.0f, FAR_AWAY, REACH);
}
}
#pragma pop
#pragma pop

/* tu file StreamFindChannel */
// the functions of the three kinds of sound, each for a slot in its table: streams from the disc in lbl_8029C674, sequences in
// lbl_8029C6E4 and samples in lbl_8029C754. lbl_8029C7C4 is the table of a slot without a sound
#pragma push
#define SOUND_CHANNEL(SLOT) (((struct Slot80339F08 *)(SLOT))->CHANNEL)
// 0 for a free channel, 2 is set in a pause
#ifdef __MWERKS__
#define STREAM_STATE(CHANNEL) ((*(u32 (*)(s32))&SndStreamGetFlags)(CHANNEL))
#else
#define STREAM_STATE(CHANNEL) SndStreamGetFlags(CHANNEL)
#endif

#pragma force_active on
// a free channel for a stream, or -1
s8 StreamFindChannel(void) {
  s32 i;

  for (i = 0; i < 3; i++) {
    if (STREAM_STATE(i) == 0) {
      return i;
    }
  }
  return -1;
}
#pragma pop

/* tu file StreamSetPan */
#pragma push
#pragma force_active on
void StreamSetPan(void *SLOT, s32 PAN) {
  SndStreamSetPan(SOUND_CHANNEL(SLOT), PAN);
}
#pragma pop

/* tu file StreamSetReverb */
#pragma push
#pragma force_active on
void StreamSetReverb(void *SLOT, s32 REVERB) {
  SndStreamSetReverb(SOUND_CHANNEL(SLOT), REVERB);
}
#pragma pop

/* tu file StreamSetVolume */
#pragma push
#pragma force_active on
void StreamSetVolume(void *SLOT, u8 VOLUME) {
  SndStreamSetVolume(SOUND_CHANNEL(SLOT), VOLUME);
}
#pragma pop

/* tu file StreamSetRate */
#pragma push
#pragma force_active on
void StreamSetRate(void *SLOT, u16 RATE) {
  SndStreamSetRate(SOUND_CHANNEL(SLOT), RATE);
}
#pragma pop

/* tu file StreamStart */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// starts a stream
#ifdef __MWERKS__
void StreamStart(Slot80339F08 *SLOT, s32 VOLUME, s32 PAN) {
  SLOT->CHANNEL = SLOT->find_channel();
  if (SLOT->CHANNEL >= 0) {
    SndStreamStart((void *)SLOT->CHANNEL, SLOT->path());
    (*(void (*)(s32, s32))&(*(void (*)(s32, s32))&SndStreamSetVolume))(SLOT->CHANNEL, VOLUME);
    SndStreamSetPan(SLOT->CHANNEL, PAN);
  }
}
#else
void StreamStart(Slot80339F08 *SLOT, s32 VOLUME, s32 PAN) {
  SLOT->CHANNEL = StreamFindChannel();
  if (SLOT->CHANNEL >= 0) {
    SndStreamStart((void *)(sptr)SLOT->CHANNEL, PORT_BPTR(char, ((SoundStream *)SLOT->SOUND)->PATH));
    SndStreamSetVolume(SLOT->CHANNEL, VOLUME);
    SndStreamSetPan(SLOT->CHANNEL, PAN);
  }
}
#endif
#pragma pop
}
#pragma pop

/* tu file StreamStop */
#pragma push
#pragma force_active on
// stop, pause and resume
void StreamStop(void *SLOT) {
  SndStreamStop(SOUND_CHANNEL(SLOT));
}
#pragma pop

/* tu file StreamPause */
#pragma push
#pragma force_active on
void StreamPause(void *SLOT) {
  SndStreamPause(SOUND_CHANNEL(SLOT));
}
#pragma pop

/* tu file StreamResume */
#pragma push
#pragma force_active on
void StreamResume(void *SLOT) {
  SndStreamResume(SOUND_CHANNEL(SLOT));
}
#pragma pop

/* tu file StreamIsPlaying */
#pragma push
#pragma force_active on
// whether it plays, and whether it is paused
s32 StreamIsPlaying(void *SLOT) {
  return STREAM_STATE(SOUND_CHANNEL(SLOT)) != 0;
}
#pragma pop

/* tu file StreamIsPaused */
#pragma push
#pragma force_active on
u32 StreamIsPaused(void *SLOT) {
  return (STREAM_STATE(SOUND_CHANNEL(SLOT)) >> 1) & 1;
}
#pragma pop

/* tu file SequenceFindChannel */
#pragma push
#pragma force_active on
// a free channel for a sequence, or -1
s8 SequenceFindChannel(void) {
  s32 i;

  for (i = 0; i < 8; i++) {
    if (!SndSequenceIsPlaying(i)) {
      return i;
    }
  }
  return -1;
}
#pragma pop

/* tu file SequenceSetVolume */
#pragma push
#pragma force_active on
void SequenceSetVolume(void *SLOT, u8 VOLUME) {
  SndSequenceSetVolume(SOUND_CHANNEL(SLOT), VOLUME);
}
#pragma pop

/* tu file SequenceStart */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// starts a sequence
#ifdef __MWERKS__
void SequenceStart(Slot80339F08 *SLOT, s32 VOLUME) {
  SLOT->CHANNEL = SLOT->find_channel();
  if (SLOT->CHANNEL >= 0) {
    (*(void (*)(s32, s32))&(*(void (*)(s32, s32))&SndSequenceSetVolume))(SLOT->CHANNEL, VOLUME);
    SndSequenceStart(SLOT->CHANNEL, SLOT->sample());
  }
}
#else
void SequenceStart(Slot80339F08 *SLOT, s32 VOLUME) {
  SLOT->CHANNEL = SequenceFindChannel();
  if (SLOT->CHANNEL >= 0) {
    SndSequenceSetVolume(SLOT->CHANNEL, VOLUME);
    const u32 SONG = PORT_RD32(s32, ((SoundEffect *)SLOT->SOUND)->SAMPLE);
#ifdef FEPOR_RUNTIME
    if (getenv("FEPOR_AUDIO_TRACE"))
      fprintf(stderr, "fepor: music request %llu %s %x\n", fepor_audio_dump_frames(),
              PORT_BPTR(char, SLOT->SOUND->NAME), SONG);
#endif
    SndSequenceStart(SLOT->CHANNEL, SONG);
  }
}
#endif
#pragma pop
}
#pragma pop

/* tu file SequenceStop */
#pragma push
#pragma force_active on
// stop, pause and resume
void SequenceStop(void *SLOT) {
  SndSequenceStop(SOUND_CHANNEL(SLOT));
}
#pragma pop

/* tu file SequencePause */
#pragma push
#pragma force_active on
void SequencePause(void *SLOT) {
  SndSequencePause(SOUND_CHANNEL(SLOT));
}
#pragma pop

/* tu file SequenceResume */
#pragma push
#pragma force_active on
void SequenceResume(void *SLOT) {
  SndSequenceResume(SOUND_CHANNEL(SLOT));
}
#pragma pop

/* tu file SequenceIsPlaying */
#pragma push
#pragma force_active on
// whether it plays. the answer stays in the register of the call
void SequenceIsPlaying(void *SLOT) {
  SndSequenceIsPlaying(SOUND_CHANNEL(SLOT));
}
#pragma pop

/* tu file SampleFindChannel */
#pragma push
#pragma force_active on
// a sample gets its channel when it starts
s32 SampleFindChannel(void) {
    return 0;
}
#pragma pop

/* tu file SampleSetPan */
#pragma push
#pragma force_active on
void SampleSetPan(void *SLOT, u8 PAN) {
  if (SOUND_CHANNEL(SLOT) >= 0) {
    SndEffectSetPan(SOUND_CHANNEL(SLOT), PAN);
  }
}
#pragma pop

/* tu file SampleSetSurround */
#pragma push
#pragma force_active on
void SampleSetSurround(void *SLOT, u8 SURROUND) {
  if (SOUND_CHANNEL(SLOT) >= 0) {
    SndEffectSetSurround(SOUND_CHANNEL(SLOT), SURROUND);
  }
}
#pragma pop

/* tu file SampleSetVolume */
#pragma push
#pragma force_active on
void SampleSetVolume(void *SLOT, s32 VOLUME) {
  if (SOUND_CHANNEL(SLOT) >= 0) {
    SndEffectSetVolume(SOUND_CHANNEL(SLOT), VOLUME);
  }
}
#pragma pop

/* tu file SampleSetPitch */
#pragma push
#pragma force_active on
void SampleSetPitch(void *SLOT, s32 PITCH) {
  if (SOUND_CHANNEL(SLOT) >= 0) {
    SndEffectSetPitch(SOUND_CHANNEL(SLOT), PITCH);
  }
}
#pragma pop

/* tu file SampleSetReverb */
#pragma push
#pragma force_active on
void SampleSetReverb(void *SLOT, u8 REVERB) {
  if (SOUND_CHANNEL(SLOT) >= 0) {
    SndEffectSetReverb(SOUND_CHANNEL(SLOT), REVERB);
  }
}
#pragma pop

/* tu file SampleSetChorus */
#pragma push
#pragma force_active on
void SampleSetChorus(void *SLOT, u8 CHORUS) {
  if (SOUND_CHANNEL(SLOT) >= 0) {
    SndEffectSetChorus(SOUND_CHANNEL(SLOT), CHORUS);
  }
}
#pragma pop

/* tu file SampleSetLowPass */
#pragma push
#pragma force_active on
// in hertz
void SampleSetLowPass(void *SLOT, s16 LOW_PASS) {
  if (SOUND_CHANNEL(SLOT) >= 0) {
    SndEffectSetLowPass(SOUND_CHANNEL(SLOT), LOW_PASS);
  }
}
#pragma pop

/* tu file SampleStart */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" {
#pragma push
#pragma force_active on
// starts a sample. the library picks the channel
#ifdef __MWERKS__
void SampleStart(Slot80339F08 *SLOT, s32 VOLUME, s32 PAN, s32 REVERB, s32 PITCH) {
  SLOT->CHANNEL = (*(s8 (*)(u16, s32, s32, s32))&SndEffectStart)(SLOT->sample(), 0, VOLUME, PAN);
  if (SLOT->CHANNEL >= 0) {
    (*(void (*)(s32, s32))&(*(void (*)(s32, s32))&SndEffectSetReverb))(SLOT->CHANNEL, REVERB);
    (*(void (*)(s32, s16))&(*(void (*)(s32, s16))&SndEffectSetPitch))(SLOT->CHANNEL, PITCH);
  }
}
#else
void SampleStart(Slot80339F08 *SLOT, s32 VOLUME, s32 PAN, s32 REVERB, s32 PITCH) {
  s32 CHANNEL = SndEffectStart((u16)PORT_RD32(s32, ((SoundEffect *)SLOT->SOUND)->SAMPLE), 0, VOLUME, PAN);
  SLOT->CHANNEL = CHANNEL;
  if (SLOT->CHANNEL >= 0) {
    SndEffectSetReverb(SLOT->CHANNEL, REVERB);
    SndEffectSetPitch(SLOT->CHANNEL, (s16)PITCH);
  }
}
#endif
#pragma pop
}
#pragma pop

/* tu file SampleStop */
#pragma push
#pragma force_active on
void SampleStop(void *SLOT) {
  if (SOUND_CHANNEL(SLOT) >= 0) {
    SndEffectStop(SOUND_CHANNEL(SLOT));
  }
}
#pragma pop

/* tu file SampleIsPlaying */
#pragma push
#pragma force_active on
// whether it plays
s32 SampleIsPlaying(void *SLOT) {
  s8 CHANNEL = SOUND_CHANNEL(SLOT);
  if (CHANNEL < 0) {
    return 0;
  }
  return SndEffectIsPlaying(CHANNEL);
}
#pragma pop

/* tu file SoundStart */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
// the two functions of Voice, which every kind of sound shares. the ticks of the three rows of slots call them
#ifdef __MWERKS__
void SoundStart(Slot80339F08 *SLOT) {
  SLOT->start();
}
#else
void SoundStart(Slot80339F08 *SLOT, u8 VOLUME, u8 PAN, u8 REVERB, u16 PITCH) {
  SLOT->play(VOLUME, PAN, REVERB, PITCH);
}
#endif
#pragma pop
}
#pragma pop

/* tu file SoundNoStart */
#pragma push
#pragma force_active on
// from here on what a kind of sound doesn't have: start, and below it pitch, reverb, surround, pan, volume, stop, resume and
// pause
PORT_C_ENTRY void SoundNoStart(void) {

}
#pragma pop

/* tu file SoundUpdate */
#pragma push
#pragma cplusplus on
extern "C" {
#pragma push
#pragma force_active on
void SoundUpdate(Slot80339F08 *SLOT) {
#ifdef __MWERKS__
  SLOT->set_volume(SLOT->VOLUME);
  SLOT->set_pan(SLOT->PAN);
  SLOT->set_surround(SLOT->SURROUND);
  SLOT->set_reverb(SLOT->REVERB);
  SLOT->set_pitch(SLOT->PITCH);
#else
  SLOT->update();
#endif
}
#pragma pop
}
#pragma pop

#undef SOUND_CHANNEL
#undef STREAM_STATE

/* tu file SoundNoPitch */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoPitch(void) {

}
#pragma pop

/* tu file SoundNoReverb */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoReverb(void) {

}
#pragma pop

/* tu file SoundNoSurround */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoSurround(void) {

}
#pragma pop

/* tu file SoundNoPan */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoPan(void) {

}
#pragma pop

/* tu file SoundNoVolume */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoVolume(void) {

}
#pragma pop

/* tu file SoundNoStop */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoStop(void) {

}
#pragma pop

/* tu file SoundNoResume */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoResume(void) {

}
#pragma pop

/* tu file SoundNotPaused */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 SoundNotPaused(void) {
    return 0;
}
#pragma pop

/* tu file SoundNoPause */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoPause(void) {

}
#pragma pop

/* tu file SoundGetVolume */
#pragma push
#pragma force_active on
// what the record of the sound says. music has only the volume and the pan
PORT_C_ENTRY u8 SoundGetVolume(const struct Slot80339F08 *SLOT) {
    return SLOT->SOUND->VOLUME;
}
#pragma pop

/* tu file SoundGetDistance */
#pragma push
#pragma force_active on
PORT_C_ENTRY u16 SoundGetDistance(const struct Slot80339F08 *SLOT) {
  const SlotData80339F08 *SOUND = SLOT->SOUND;
  return (SOUND->FLAGS & SOUND_IS_MUSIC) ? 1000 : PORT_RD16(u16, SOUND->DISTANCE);
}
#pragma pop

/* tu file SoundGetReverb */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 SoundGetReverb(const struct Slot80339F08 *SLOT) {
  const SlotData80339F08 *SOUND = SLOT->SOUND;
  return (SOUND->FLAGS & SOUND_IS_MUSIC) ? 0 : SOUND->REVERB;
}
#pragma pop

/* tu file SoundNopAfterReverb */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNopAfterReverb(void) {

}
#pragma pop

/* tu file SoundNoChorus */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoChorus(void) {

}
#pragma pop

/* tu file SoundNoLowPass */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoLowPass(void) {

}
#pragma pop

/* tu file SoundNopAfterLowPass */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNopAfterLowPass(void) {

}
#pragma pop

/* tu file SoundNopBeforePan */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNopBeforePan(void) {

}
#pragma pop

/* tu file SoundGetPan */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 SoundGetPan(const struct Slot80339F08 *SLOT) {
    return SLOT->SOUND->PAN;
}
#pragma pop

/* tu file SoundGetDelay */
#pragma push
#pragma force_active on
PORT_C_ENTRY u8 SoundGetDelay(const struct Slot80339F08 *SLOT) {
  const SlotData80339F08 *SOUND = SLOT->SOUND;
  return (SOUND->FLAGS & SOUND_IS_MUSIC) ? 0 : SOUND->DELAY;
}
#pragma pop

/* tu file SoundGetSample */
#pragma push
#pragma force_active on
// the number in the sound library, for samples and sequences
PORT_C_ENTRY s32 SoundGetSample(const struct Slot80339F08 *SLOT) {
    return PORT_RD32(s32, ((SoundEffect *)SLOT->SOUND)->SAMPLE);
}
#pragma pop

/* tu file SoundGetPath */
#pragma push
#pragma force_active on
// the file of a stream
PORT_C_ENTRY void *SoundGetPath(const struct Slot80339F08 *SLOT) {
    return PORT_BPTR(char, ((SoundStream *)SLOT->SOUND)->PATH);
}
#pragma pop

/* tu file SoundNoStreamReverb */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoStreamReverb(void) {

}
#pragma pop

/* tu file SoundNoRate */
#pragma push
#pragma force_active on
PORT_C_ENTRY void SoundNoRate(void) {

}
#pragma pop

/* tu file SoundNoChannel */
#pragma push
#pragma force_active on
// no channel
PORT_C_ENTRY s32 SoundNoChannel(void) {
    return -1;
}
#pragma pop

/* tu file SoundSlotsInit */
#pragma push
PORT_C_BEGIN
void BGMSlotInit(void *);
void ENVSlotInit(void *);
void SFXSlotInit(void *);
PORT_C_END
#ifdef __MWERKS__
void __construct_array(void *, void *, void *, u32, u32);
#endif

#pragma force_active on
// runs before main: makes all slots
PORT_C_ENTRY void SoundSlotsInit(void) {
#ifdef __MWERKS__
  __construct_array(BGM_SLOTS, BGMSlotInit, 0, sizeof(struct Slot80339F08), MUSIC_SLOTS);
  __construct_array(ENV_SLOTS, ENVSlotInit, 0, sizeof(struct Slot80339F08), AMBIENCE_SLOTS);
  __construct_array(SFX_SLOTS, SFXSlotInit, 0, sizeof(struct Slot80339F08), EFFECT_SLOTS);
#else
  port_rt_construct_array(BGM_SLOTS, BGMSlotInit, NULL, sizeof(struct Slot80339F08), MUSIC_SLOTS);
  port_rt_construct_array(ENV_SLOTS, ENVSlotInit, NULL, sizeof(struct Slot80339F08), AMBIENCE_SLOTS);
  port_rt_construct_array(SFX_SLOTS, SFXSlotInit, NULL, sizeof(struct Slot80339F08), EFFECT_SLOTS);
#endif
}
#pragma pop

#pragma push
#pragma force_active on
PORT_CTOR_ENTRY static void *const SoundSlotsInit__ctor = (void *)SoundSlotsInit;
#pragma pop
#ifndef __MWERKS__
// what a kind of sound does, the host's form of the original's tables
struct Slot80339F08Ops {
  u8 (*IS_ACTIVE)(Slot80339F08 *);
  void (*PLAY)(Slot80339F08 *, u8, u8, u8, u16);
  void (*STOP)(void *);
  void (*PAUSE)(void *);
  void (*RESUME)(void *);
  void (*SET_PAN)(Slot80339F08 *, u8);
  void (*SET_SURROUND)(Slot80339F08 *, u8);
  void (*SET_VOLUME)(Slot80339F08 *, u8);
  void (*SET_PITCH)(Slot80339F08 *, s16);
  void (*SET_REVERB)(Slot80339F08 *, u8);
  u8 (*IS_PAUSED)(Slot80339F08 *);
};

static u8 inactive_sound(Slot80339F08 *) { return 0; }
static u8 sample_active(Slot80339F08 *SLOT) { return SampleIsPlaying(SLOT) != 0; }
static u8 sequence_active(Slot80339F08 *SLOT) { return SLOT->CHANNEL >= 0 && SndSequenceIsPlaying(SLOT->CHANNEL); }
static u8 stream_active(Slot80339F08 *SLOT) { return SLOT->CHANNEL >= 0 && StreamIsPlaying(SLOT) != 0; }
static u8 stream_paused(Slot80339F08 *SLOT) { return SLOT->CHANNEL >= 0 && StreamIsPaused(SLOT) != 0; }

static void play_inactive_sound(Slot80339F08 *, u8, u8, u8, u16) { SoundNoStart(); }
static void play_sample(Slot80339F08 *SLOT, u8 VOLUME, u8 PAN, u8 REVERB, u16 PITCH) { SampleStart(SLOT, VOLUME, PAN, REVERB, PITCH); }
static void play_sequence(Slot80339F08 *SLOT, u8 VOLUME, u8, u8, u16) { SequenceStart(SLOT, VOLUME); }
static void play_stream(Slot80339F08 *SLOT, u8 VOLUME, u8 PAN, u8, u16) { StreamStart(SLOT, VOLUME, PAN); }

static void ignore_sound_stop(void *) { SoundNoStop(); }
static void ignore_sound_pause(void *) { SoundNoPause(); }
static void ignore_sound_resume(void *) { SoundNoResume(); }
static void ignore_sound_byte(Slot80339F08 *, u8) { SoundNoSurround(); }
static void ignore_sound_pitch(Slot80339F08 *, s16) { SoundNoPitch(); }
static void sample_pan(Slot80339F08 *SLOT, u8 PAN) { SampleSetPan(SLOT, PAN); }
static void sample_surround(Slot80339F08 *SLOT, u8 SURROUND) { SampleSetSurround(SLOT, SURROUND); }
static void sample_volume(Slot80339F08 *SLOT, u8 VOLUME) { SampleSetVolume(SLOT, VOLUME); }
static void sample_pitch(Slot80339F08 *SLOT, s16 PITCH) { SampleSetPitch(SLOT, PITCH); }
static void sample_reverb(Slot80339F08 *SLOT, u8 REVERB) { SampleSetReverb(SLOT, REVERB); }
static void sequence_volume(Slot80339F08 *SLOT, u8 VOLUME) { SequenceSetVolume(SLOT, VOLUME); }
static void stream_pan(Slot80339F08 *SLOT, u8 PAN) { StreamSetPan(SLOT, PAN); }
static void stream_volume(Slot80339F08 *SLOT, u8 VOLUME) { StreamSetVolume(SLOT, VOLUME); }

static const Slot80339F08Ops EMPTY_SOUND = {
  inactive_sound, play_inactive_sound, ignore_sound_stop, ignore_sound_pause, ignore_sound_resume,
  ignore_sound_byte, ignore_sound_byte, ignore_sound_byte, ignore_sound_pitch, ignore_sound_byte, inactive_sound
};
const Slot80339F08Ops lbl_8029C754 = {
  sample_active, play_sample, SampleStop, ignore_sound_pause, ignore_sound_resume,
  sample_pan, sample_surround, sample_volume, sample_pitch, sample_reverb, inactive_sound
};
const Slot80339F08Ops lbl_8029C6E4 = {
  sequence_active, play_sequence, SequenceStop, SequencePause, SequenceResume,
  ignore_sound_byte, ignore_sound_byte, sequence_volume, ignore_sound_pitch, ignore_sound_byte, inactive_sound
};
const Slot80339F08Ops lbl_8029C674 = {
  stream_active, play_stream, StreamStop, StreamPause, StreamResume,
  stream_pan, ignore_sound_byte, stream_volume, ignore_sound_pitch, ignore_sound_byte, stream_paused
};

static const Slot80339F08Ops &sound_ops(const Slot80339F08 *SLOT) {
  return SLOT->OPS ? *SLOT->OPS : EMPTY_SOUND;
}

void port_sound_slot_reset(void *OBJECT) {
  Slot80339F08 *SLOT = (Slot80339F08 *)OBJECT;
  SLOT->OPS = &EMPTY_SOUND;
  SLOT->CHANNEL = -1;
}

u8 Slot80339F08::is_active() { return sound_ops(this).IS_ACTIVE(this); }
void Slot80339F08::stop() { sound_ops(this).STOP(this); }
void Slot80339F08::pause() { sound_ops(this).PAUSE(this); }
void Slot80339F08::resume() { sound_ops(this).RESUME(this); }
void Slot80339F08::set_pan(u8 VALUE) { sound_ops(this).SET_PAN(this, VALUE); }
void Slot80339F08::set_volume(u8 VALUE) { sound_ops(this).SET_VOLUME(this, VALUE); }
u8 Slot80339F08::sound_volume() { return SOUND->VOLUME; }
u16 Slot80339F08::sound_distance() { return (SOUND->FLAGS & SOUND_IS_MUSIC) ? 1000 : PORT_RD16(u16, SOUND->DISTANCE); }
u8 Slot80339F08::sound_reverb() { return (SOUND->FLAGS & SOUND_IS_MUSIC) ? 0 : SOUND->REVERB; }
u8 Slot80339F08::is_paused() { return sound_ops(this).IS_PAUSED(this); }

void Slot80339F08::play(u8 VOLUME, u8 PAN, u8 REVERB, u16 PITCH) {
  sound_ops(this).PLAY(this, VOLUME, PAN, REVERB, PITCH);
}

void Slot80339F08::update() {
  const Slot80339F08Ops &CURRENT = sound_ops(this);
  CURRENT.SET_VOLUME(this, VOLUME);
  CURRENT.SET_PAN(this, PAN);
  CURRENT.SET_SURROUND(this, SURROUND);
  CURRENT.SET_REVERB(this, REVERB);
  CURRENT.SET_PITCH(this, PITCH);
}
#endif
