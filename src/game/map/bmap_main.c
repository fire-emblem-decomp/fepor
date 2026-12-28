#include "m2c/m2c_prelude.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/bmap_main.h"
#include "game/proto/memory_card.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/map_route.h"
#include "game/proto/event_runner.h"
#include "game/proto/map_sight.h"
#include "game/proto/arena.h"
#include "game/proto/ai_phase.h"
#include "game/proto/chapter_files.h"
#include "game/proto/unit_motion.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/sound/sound_slots.h"
#include "game/map/player_phase_script.h"
#include "game/map/bgm_ctrl_script.h"
#include "game/map/bmap_main_script.h"
#include "game/unit/unit_lists.h"
#include "game/map/map_objects_list.h"
#include "game/save/card_manager.h"
#include "game/proto/unit_stats.h"
#include "game/proto/event_functions_apart.h"
#include "game/proto/sound_manager.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/script_functions.h"
#include "game/port_ledger.h"
#include "game/proto/map_camera.h"
#include "game/proto/unit_breakup.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
PORT_C_ENTRY void fepor_state_milestone(const char *MESSAGE);
#endif
#include "game/system/cache_flags.h"
#include "game/system/game_scenes.h"
#include "game/unit/unit_lookup.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "-";
  P[17] = "C";
  P[18] = "B";
  P[19] = "A";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
  P[23] = "Terminate";
  P[24] = "Skip";
  P[25] = "Opened";
  P[26] = "Mine";
  P[27] = "Fragile";
  P[28] = "Unused";
  P[29] = "Torch";
  P[30] = "Shooter";
  P[31] = "Unused2";
  P[32] = "Pit";
  P[33] = "Rock";
  P[34] = "Tmp";
  P[35] = "DoorOpened";
  P[36] = "RoofOpened";
  P[37] = "TBoxOpened";
  P[38] = "VillageVisited";
  P[39] = "VillageDestroyed";
  P[40] = "FalledPit";
  P[41] = "FalledRock";
  P[42] = "Animated";
  P[43] = "Hide";
  P[44] = "E_BMapBGMCtrl";
  P[45] = "E_BMapBGMWaitOpening";
  P[46] = "E_BMapMain";
  P[47] = "E_TurnToken";
  P[48] = "E_TurnAToken";
  P[49] = "Opening18_2";
  P[50] = "Opening18_3";
  P[51] = "Opening18_4";
  P[52] = "BMAP_FILE";
  P[53] = "BMAP_MEM";
  P[54] = "zmap/always/dispos_c.bin";
  P[55] = "zmap/always/dispos.cmp";
  P[56] = "zmap/common.cmp";
  P[57] = "\202\261\202\314\216\236\223_\202\305\202\314Arena\213\363\202\253\227e\227\312\202\315%dbytes\012";
  P[58] = "BGM_PHASE_PL1";
  P[59] = "BGM_PHASE_PL2";
  P[60] = "BGM_PHASE_CP1";
  P[61] = "BGM_PHASE_CP2";
  P[62] = "BGM_PHASE_3GUN1";
  P[63] = "BGM_PHASE_4GUN1";
  P[64] = "E_TutEvent";
  P[65] = "BGM_LEARN1";
  P[66] = "\226h\211q";
  P[67] = "\221S\226\305";
  P[68] = "\203{\203X";
  P[69] = "BGM_MAP_WIN1";
  P[70] = "gf_complete";
  P[71] = "SFX_FF_ITEM_GET1";
  P[72] = "SFX_FF_ITEM_LOST1";
  P[73] = "PID_IKE";
}
extern ProcWord BGM_WAIT_OPENING_SCRIPT[];
static void tu_pool_lbl_80271FA0(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "-";
  P[17] = "C";
  P[18] = "B";
  P[19] = "A";
  P[20] = "\202\310\202\265";
  P[21] = "\203v\203\214\203C\203\204\201[";
  P[22] = "\202b\202o";
  P[23] = "Terminate";
  P[24] = "Skip";
  P[25] = "Opened";
  P[26] = "Mine";
  P[27] = "Fragile";
  P[28] = "Unused";
  P[29] = "Torch";
  P[30] = "Shooter";
  P[31] = "Unused2";
  P[32] = "Pit";
  P[33] = "Rock";
  P[34] = "Tmp";
  P[35] = "DoorOpened";
  P[36] = "RoofOpened";
  P[37] = "TBoxOpened";
  P[38] = "VillageVisited";
  P[39] = "VillageDestroyed";
  P[40] = "FalledPit";
  P[41] = "FalledRock";
  P[42] = "Animated";
  P[43] = "Hide";
}

// the labels of the map's script BMAP_MAIN_SCRIPT
typedef enum BmapLabel {
  BMAP_AT_PHASE,
  // the chapter is won, or a part of chapter 18
  BMAP_AT_WON,
  BMAP_AT_PART_WON,
  BMAP_AT_GAME_OVER,
  // whoever has the phase moves its units
  BMAP_AT_PLAY,
  BMAP_AT_NEXT_PHASE,
  BMAP_AT_LEAVE
} BmapLabel;

// who plays an army, the CONTROLLERS of the game's state
#define PLAYED_BY_PLAYER 1
#define PLAYED_BY_GAME 2

/* tu file BMapRunPartOpening */
#pragma push
#pragma force_active on
// runs the script that opens the part of chapter 18 the player has reached
void BMapRunPartOpening(Proc802B0BB8 *PARENT) {
  char *SCRIPT;
  switch (lbl_8033A708.SAVE_PLACE) {
  case 5:
    SCRIPT = "Opening18_2";
    break;
  case 6:
    SCRIPT = "Opening18_3";
    break;
  case 7:
    SCRIPT = "Opening18_4";
    break;
  }
  EventRunFunction(SCRIPT, PARENT);
}
#pragma pop

/* tu file BMapFreeMap */
#pragma push
PORT_C_BEGIN
void BMFreeMap(void *STATE, void *PARENT);
PORT_C_END

#pragma force_active on
// gives the map back, under the process
void BMapFreeMap(sptr PROCESS) {
  BMFreeMap((void *)&lbl_8033A708, (void *)PROCESS);
}
#pragma pop

/* tu file BMapFreeHeap */
#pragma push
#pragma force_active on
// frees the heap that was made last
PORT_C_ENTRY void BMapFreeHeap(void) {
  ArenaDestroyLowHeap();
}
#pragma pop

/* tu file BMapMakeHeap */
#pragma push
PORT_C_BEGIN
void UnitsRequestModelsOnMap(void);
void UnitsRequestSmallFaces(void);
PORT_C_END

#pragma force_active on
// after a battle scene: a heap for the map's files again out of all that is free, and its models and faces
PORT_C_ENTRY void BMapMakeHeap(void) {
  ArenaCreateLowHeap("BMAP_FILE", ArenaGetFreeSize());
  ArenaUseHeapByName("BMAP_MEM");
  UnitsRequestModelsOnMap();
  UnitsRequestSmallFaces();
}
#pragma pop

/* tu file BMapFreeFiles */
#pragma push
#ifdef __MWERKS__
u16 CacheGetFlagsOrDisc(void *);
void CacheReleasePath(void *);
#else
#include "game/proto/file_cache.h"
#endif

#pragma opt_common_subs off
#pragma force_active on
// frees what only the map needs: the placement files, the map file and the models
void BMapFreeFiles(void) {
  if (CacheGetFlagsOrDisc("zmap/always/dispos_c.bin") != CACHE_NOT_FOUND) {
    CacheReleasePath("zmap/always/dispos_c.bin");
  }
  if (CacheGetFlagsOrDisc("zmap/always/dispos.cmp") != CACHE_NOT_FOUND) {
    CacheReleasePath("zmap/always/dispos.cmp");
  }
  ChapterFreeFiles();
  CacheReleasePath("zmap/common.cmp");
  ArenaDestroyLowHeap();
  ArenaDestroyLowHeap();
}
#pragma pop

/* tu file BMapLoadFiles */
#pragma push
PORT_C_BEGIN
void *CacheLoad(char *PATH);
void UnitDrawingInit(void *ARG0);
PORT_C_END

#pragma opt_common_subs off
#pragma force_active on
// loads what every map needs and reserves the map's memory
void BMapLoadFiles(void) {
    ArenaCreateLowHeap("BMAP_MEM", 0x180000);
    ChapterLoadFiles((void *)lbl_8033A708.CHAPTER);
    if (CacheGetFlagsOrDisc("zmap/always/dispos.cmp") != CACHE_NOT_FOUND) {
        ModuleLoadWithFlags("zmap/always/dispos.cmp", 8);
    }
    if (CacheGetFlagsOrDisc("zmap/always/dispos_c.bin") != CACHE_NOT_FOUND) {
        ModuleLoad("zmap/always/dispos_c.bin");
    }
    UnitDrawingInit(CacheLoad("zmap/common.cmp"));
    ArenaCreateLowHeap("BMAP_FILE", ArenaGetFreeSize());
    ArenaUseHeapByName("BMAP_MEM");
    UnitsRequestModelsOnMap();
    UnitsRequestSmallFaces();
    MapCameraInit();
    DebugPrint("\202\261\202\314\216\236\223_\202\305\202\314Arena\213\363\202\253\227e\227\312\202\315%dbytes\012", ArenaGetFreeSize());
}
#pragma pop

/* tu file BMapResume */
/* tu file BMapStart */
/* tu file BMapGoto */
/* tu file BMapUpdateSight */
/* tu file BGMCtrlInit */
/* tu file WaitForPhaseMusicEnd */
/* tu file WaitForPhaseMusic */
/* tu file BGMCtrlTick */
/* tu file BGMStopPhaseMusic */
/* tu file SoundReset */
/* tu file BMapEndPart */
/* tu file BMapEndChapter */
/* tu file BMapShowPhase */
/* tu file BMapCursorToHeroOnPhase */
/* tu file BMapCursorToHero */
#pragma push
/* tu file BMapResume */
#pragma push
PORT_C_BEGIN
void UnitsUpdatePlaces(void);
void UnitsLoadModelsOnMap(void);
void BMRestoreMapEvents(void *STATE);
void BMLoadMap(void *STATE, char *NAME);
PORT_C_END
#ifdef __MWERKS__
void BMSetCursor(void *STATE, f32 X, f32 Y);
#endif

static inline SaveSlot801E4640 *save_slot_of(CardMgr *CARD) { return CARD->SAVE; }

#pragma force_active on
// goes on with a suspended map: reads the units, the map and the convoy from the save and starts the map process where a
// phase is played, with its music control as a child
void BMapResume(void *PARENT) {
  void *MAIN;
  MAIN = ProcStartBlocking(BMAP_MAIN_SCRIPT, (Proc802B0BB8 *)PARENT);
  ProcGoto((Proc802B0BB8 *)MAIN, BMAP_AT_PLAY);
  ProcStart(BGM_CTRL_SCRIPT, (Proc802B0BB8 *)MAIN);
  GameSetNextScene(SCENE_MAP);
  BMLoadMap(&lbl_8033A708, lbl_8033A708.NAME);
  SaveLoadGame(save_slot_of(&MEMORY_CARD));
  CardClose(&MEMORY_CARD);
  BMSetCursor(&lbl_8033A708, lbl_8033A708.F52, lbl_8033A708.F53);
  MapCameraJumpAndTurn();
  BMRestoreMapEvents(&lbl_8033A708);
  UnitsLoadModelsOnMap();
  UnitsUpdatePlaces();
  MapCameraJumpAndTurn();
}
#pragma pop

/* tu file BMapStart */
#pragma push
#pragma force_active on
// starts a chapter's map from its beginning, with the music control as a child
void BMapStart(void *PARENT) {
  ProcStartBlocking(BGM_WAIT_OPENING_SCRIPT, ProcStart(BGM_CTRL_SCRIPT, ProcStartBlocking(BMAP_MAIN_SCRIPT, (Proc802B0BB8 *)PARENT)));
  GameSetNextScene(SCENE_MAP);
}
#pragma pop

/* tu file BMapGoto */
#pragma push
#pragma force_active on
// makes the map process go on at one of its labels (BmapLabel)
void BMapGoto(s32 LABEL) {
  ProcGoto(ProcFind(BMAP_MAIN_SCRIPT), LABEL);
}
#pragma pop

/* tu file BMapUpdateSight */
#pragma push
#include "game/map/map_look.h"

#pragma force_active on
// works the grids of the map out again, and under fog of war fades what the units see now
void BMapUpdateSight(Proc802B0BB8 *PROCESS) {
  u8 HAS_FOG;
  MapUpdateUnits(&lbl_802D49F8);
  HAS_FOG = (lbl_80375529 == SIGHT_FOG || lbl_80375529 == SIGHT_DARK_FOG);
  if (HAS_FOG) {
    MapSightChange(PROCESS);
  }
}
#pragma pop

/* tu file BGMCtrlInit */
#pragma push
PORT_C_BEGIN
extern s32 lbl_803754F4;
PORT_C_END

#pragma force_active on
// the music of the map begins at once
void BGMCtrlInit(void) {
  SoundMapMusicOn();
  lbl_803754F4 = 0;
}
#pragma pop

/* tu file WaitForPhaseMusicEnd */
#pragma push
static inline u8 phase_music_plays(void) {
  if (BGMFind("BGM_PHASE_PL1") != -1 || BGMFind("BGM_PHASE_PL2") != -1 ||
      BGMFind("BGM_PHASE_CP1") != -1 || BGMFind("BGM_PHASE_CP2") != -1 ||
      BGMFind("BGM_PHASE_3GUN1") != -1 || BGMFind("BGM_PHASE_4GUN1") != -1) {
    return 1;
  }
  return 0;
}

#pragma force_active on
// the process goes on once no phase tune plays
void WaitForPhaseMusicEnd(sptr PROCESS) {
  if (phase_music_plays() == 0) {
    ProcWake((Proc802B0BB8 *)PROCESS);
  }
}
#pragma pop

/* tu file WaitForPhaseMusic */
#pragma push
#pragma force_active on
// the process goes on once a phase tune plays
void WaitForPhaseMusic(sptr PROCESS) {
  if (phase_music_plays() == 1) {
    ProcWake((Proc802B0BB8 *)PROCESS);
  }
}
#pragma pop

/* tu file BGMCtrlTick */
#pragma push
#pragma opt_common_subs off
#pragma cplusplus on
#include "game/system/database_tables.h"
#ifdef __MWERKS__
extern "C" Tbl803754A4 *BMGetChapterData(void *STATE);
#endif
extern "C" {
PORT_C_ENTRY s32 ForceGetCount(UnitList802D4744 *LIST);
char *BMGetGoalId(void *STATE, s32 INDEX);
#ifdef PORT_GAME_SDK
char *strstr(char *arg0, char *arg1);
int strcmp(const char *, const char *);
#endif
extern s32 lbl_803754F0;
}

static inline u8 is_playing(struct Slot80339F08 *SLOT) {
  u8 RESULT = 0;
  if ((SLOT->FLAGS & 1) && SLOT->is_active()) {
    RESULT = 1;
  }
  return RESULT;
}

#pragma force_active on
// picks the map music each frame: the lesson tune in a tutorial, the chapter's own tune while enemies are left or the goal
// names defending, a rout or a boss, and the victory tune otherwise. it goes quiet under a phase or item tune
extern "C" void BGMCtrlTick(void) {
  Tbl803754A4 *CHAPTER;
  s32 ID;
  s32 CHAPTER_ID;
  u8 F;
  struct Slot80339F08 *SLOT;
  char *TUNE;

  CHAPTER = BMGetChapterData(&lbl_8033A708);
  if ((u8)SoundMapMusicIsOff()) {
    BGMStop("BGM_PHASE_PL1", 400);
    BGMStop("BGM_PHASE_PL2", 400);
    BGMStop("BGM_PHASE_CP1", 400);
    BGMStop("BGM_PHASE_CP2", 400);
    BGMStop("BGM_PHASE_3GUN1", 400);
    BGMStop("BGM_PHASE_4GUN1", 400);
    return;
  }
  if (ProcFindByName("E_TutEvent") != NULL) {
    TUNE = "BGM_LEARN1";
    lbl_803754F4 = 10;
  } else {
    if (lbl_803754F4 > 0) {
      lbl_803754F4--;
      return;
    }
    if (ForceGetCount(lbl_802D4744 + FACTION_ENEMY) >= 1 || (CHAPTER_ID = CHAPTER->ID) == 1 ||
        (CHAPTER_ID >= 9 && CHAPTER_ID <= 31) || CHAPTER_ID == 51 ||
        strstr(BMGetGoalId(&lbl_8033A708, 0), "\226h\211q") != NULL ||
        strstr(BMGetGoalId(&lbl_8033A708, 1), "\226h\211q") != NULL ||
        strstr(BMGetGoalId(&lbl_8033A708, 0), "\221S\226\305") != NULL ||
        strstr(BMGetGoalId(&lbl_8033A708, 1), "\221S\226\305") != NULL ||
        strstr(BMGetGoalId(&lbl_8033A708, 0), "\203{\203X") != NULL ||
        strstr(BMGetGoalId(&lbl_8033A708, 1), "\203{\203X") != NULL) {
      TUNE = PORT_BPTR(char, CHAPTER->MUSIC);
    } else {
      TUNE = "BGM_MAP_WIN1";
    }
  }
  if (!EventFlagGet(&lbl_8033A708.EVENT_FLAGS, "gf_complete")) {
    F = 0;
    SLOT = F ? BGM_SLOTS : BGM_SLOTS;
    if (!is_playing(SLOT)) {
      lbl_803754F0 = 0;
      BGMPlayIn(0, TUNE, 100, 1);
      return;
    }
    if (strcmp(PORT_BPTR(char, SLOT->SOUND->NAME), TUNE) != 0 && SLOT->FADE_TIME > SLOT->FADE_TICKS) {
      SoundStop(SLOT, 1000);
      return;
    }
  }
  ID = BGMFind(TUNE);
  if (ID == -1) {
    return;
  }
  SLOT = &BGM_SLOTS[(u8)ID];
  if (phase_music_plays() == 1 || SFXFind("SFX_FF_ITEM_GET1") != -1 || SFXFind("SFX_FF_ITEM_LOST1") != -1) {
    if (lbl_803754F0 == 0) {
      SoundPause(SLOT, 200);
      lbl_803754F0 = 1;
    }
  } else if (lbl_803754F0 == 1) {
    SoundResume(SLOT, 1000);
    SoundFadeTo((u8 *)SLOT, 100, 1000);
    lbl_803754F0 = 0;
  }
}
#pragma pop

/* tu file BGMStopPhaseMusic */
#pragma push
#pragma force_active on
// fades every phase tune out
void BGMStopPhaseMusic(s32 TIME) {
  (*(void (*)(char *, s32))&(*(void (*)(char *, s32))&BGMStop))("BGM_PHASE_PL1", TIME);
  (*(void (*)(char *, s32))&(*(void (*)(char *, s32))&BGMStop))("BGM_PHASE_PL2", TIME);
  (*(void (*)(char *, s32))&(*(void (*)(char *, s32))&BGMStop))("BGM_PHASE_CP1", TIME);
  (*(void (*)(char *, s32))&(*(void (*)(char *, s32))&BGMStop))("BGM_PHASE_CP2", TIME);
  (*(void (*)(char *, s32))&(*(void (*)(char *, s32))&BGMStop))("BGM_PHASE_3GUN1", TIME);
  (*(void (*)(char *, s32))&(*(void (*)(char *, s32))&BGMStop))("BGM_PHASE_4GUN1", TIME);
}
#pragma pop

/* tu file SoundReset */
#pragma push
#include "game/sound/script_volumes.h"

#pragma force_active on
// silence, with every volume a script may have changed back at 100
void SoundReset(void) {
  SoundStopAll(0);
  BGM_SCRIPT_VOLUME = 100;
  ENV_SCRIPT_VOLUME = 100;
  MAP_REVERB = 0;
}
#pragma pop

/* tu file BMapEndPart */
#pragma push
PORT_C_BEGIN
void FactionMaskForQuery(u8 WHICH, u8 *FACTIONS);
PORT_C_END
#ifdef __MWERKS__
void UnitStatesClear(void *);
#else
PORT_C_ENTRY void UnitStatesClear(Unit802BB9C4Status *STATUS);
#endif
#ifdef __MWERKS__
void BMLogAdd(void *LOG, s8 KIND);
#endif

// what a chapter leaves on a unit and the next one must not see
#define CHAPTER_FLAGS (UNIT_ACTED | UNIT_REACH_MARKED | UNIT_ROARED | UNIT_VORTEX_USED | UNIT_FORCED_SALLY | \
  UNIT_DONT_MOVE_SALLY | UNIT_CLASS_CHANGE_DUE | UNIT_KEEPS_PASSENGER | UNIT_NOT_AVAILABLE | UNIT_AUXILIARY)

// sets down whoever the unit carries, and takes its states, wounds and marks away
static inline void rest_unit(Unit802BB9C4 *UNIT) {
  if ((UNIT->FLAGS & UNIT_CARRIES) && !(UNIT->FLAGS & UNIT_KEEPS_PASSENGER)) {
    Unit802BB9C4 *PASSENGER = UNIT->LINK;
    UnitBreakup(UNIT, UNIT->UX, UNIT->UY);
    if (PASSENGER != NULL) {
      PASSENGER->FLAGS &= ~UNIT_ACTED;
    }
  }
  UNIT->FLAGS &= ~CHAPTER_FLAGS;
  UnitStatesClear(&UNIT->ST);
  UnitSetHP(UNIT, UnitGetMaxHP(UNIT));
  UnitSetBeastForm(UNIT, 0);
  UnitInitGauge(UNIT);
}

#pragma force_active on
// puts the player's army back into order between the parts of chapter 18: carried units are set down, states, wounds and the
// gauges of laguz are reset, and the turn count starts over
void BMapEndPart(void) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;
  FactionMaskForQuery(FACTIONS_PLAYER_ARMY, FACTIONS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      rest_unit(UNIT);
    }
  }
  BMLogAdd(lbl_8033A708.LOG, 1);
  lbl_8033A708.TURN = 1;
  lbl_8033A708.PHASE = FACTION_PLAYER;
}
#pragma pop

/* tu file BMapEndChapter */
#pragma push
PORT_C_BEGIN
void BMSetChapter(void *STATE, u8 CHAPTER);
PORT_C_END
#ifdef __MWERKS__
Unit802BB9C4 *UnitGetByPID(char *KEY);
#else
PORT_C_BEGIN
Unit802BB9C4 *UnitGetByPID(const char *KEY);
PORT_C_END
#endif
PORT_C_BEGIN
void UnitsEndChapter(void);
PORT_C_END

#pragma force_active on
// ends a won chapter: units that had to be deployed and left the map come back to the army, everyone rests as in
// BMapEndPart, and the next chapter becomes the current one
void BMapEndChapter(void) {
  u8 FACTIONS[8];
  u8 FACTIONS_28[8];
  Glb8033A708 *ARMY = &lbl_8033A708;
  s32 i;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *PREVIOUS;

  if (ARMY->OPT.F.TRIAL_MAP) {
    GameSetNextScene(SCENE_TRIAL_RESULT);
    return;
  }
  if (ARMY->CHAPTER == 28) {
    FactionMaskForQuery(FACTIONS_PLAYER_ARMY, FACTIONS_28);
    for (i = 1; i <= UNIT_IDS; i++) {
      UNIT = unit_by_id(i);
      if (UNIT->PERSON != NULL && FACTIONS_28[UNIT->GROUP->FACTION] != 0) {
        rest_unit(UNIT);
      }
    }
    BMLogAdd(lbl_8033A708.LOG, 1);
    lbl_8033A708.TURN = 1;
    lbl_8033A708.PHASE = FACTION_PLAYER;
    BMSetChapter(&lbl_8033A708, ARMY->CHAPTER + 1);
    lbl_8033A708.SAVE_PLACE = 4;
#ifdef FEPOR_RUNTIME
    fepor_chapter_ended(ARMY->LAST_CHAPTER);
#endif
    return;
  }
  UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].last;
  while (UNIT != NULL) {
    PREVIOUS = UNIT->PREV;
    if ((UNIT->FLAGS & UNIT_LEFT) && (UNIT->FLAGS & UNIT_FORCED_SALLY)) {
      UnitTransferToForceFirst(UNIT, FACTION_PLAYER);
    }
    UNIT = PREVIOUS;
  }
  UNIT = UnitGetByPID("PID_IKE");
  if (UNIT != NULL) {
    UnitTransferToForceFirst(UNIT, FACTION_PLAYER);
  }
  FactionMaskForQuery(FACTIONS_PLAYER_ARMY, FACTIONS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      rest_unit(UNIT);
    }
  }
  UnitsEndChapter();
  BMLogAdd(lbl_8033A708.LOG, 0);
  BMSetChapter(&lbl_8033A708, ARMY->CHAPTER + 1);
  lbl_8033A708.SAVE_PLACE = 4;
#ifdef FEPOR_RUNTIME
  fepor_chapter_ended(ARMY->LAST_CHAPTER);
#endif
  if (ARMY->CHAPTER == 32) {
    SystemAddFinishedGame(&SYSTEM_RECORD, lbl_8033A708.GAME_ID);
  }
}
#pragma pop

/* tu file BMapShowPhase */
#pragma push
#pragma force_active on
// shows the banner of the phase, for an army that somebody controls
void BMapShowPhase(void *PROCESS) {
  if (lbl_8033A708.CONTROLLERS[lbl_8033A708.PHASE] != 0) {
    PhaseBannerOpen(PROCESS);
  }
}
#pragma pop

/* tu file BMapCursorToHeroOnPhase */
#pragma push
PORT_C_BEGIN
u8 UnitTstSkill(void *arg0, u8 arg1);
PORT_C_END

#pragma force_active on
// puts the map cursor on the main character when the player's phase begins, unless that option is off
void BMapCursorToHeroOnPhase(void) {
  Unit802BB9C4 *HERO;

  if (lbl_8033A708.PHASE == FACTION_PLAYER && !lbl_8033A708.OPT.F.AUTO_CURSOR_OFF) {
    for (HERO = (Unit802BB9C4 *)lbl_802D4744[lbl_8033A708.PHASE].first; HERO != NULL; HERO = HERO->NEXT) {
      if (UnitTstSkill(HERO->SKILLS, SID_HERO)) {
        break;
      }
    }
    if (HERO != NULL) {
      BMSetCursor(&lbl_8033A708, HERO->X, HERO->Y);
    }
  }
}
#pragma pop

/* tu file BMapCursorToHero */
#pragma push
#pragma force_active on
// puts the map cursor on the main character
void BMapCursorToHero(void) {
  Unit802BB9C4 *UNIT;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = UNIT->NEXT) {
    if (UnitTstSkill(UNIT->SKILLS, SID_HERO)) {
      break;
    }
  }
  if (UNIT != NULL) {
    BMSetCursor(&lbl_8033A708, UNIT->X, UNIT->Y);
  }
}
#pragma pop
#pragma pop

/* tu file BMapSkipEmptyPhase */
#pragma push
#ifdef __MWERKS__
u8 MapIsPlayable(void *, u8, u8);
#else
PORT_C_BEGIN
u8 MapIsPlayable(void *arg0, s8 arg1, s8 arg2);
PORT_C_END
#endif

#pragma force_active on
// skips the phase of an army that has no unit on the map
void BMapSkipEmptyPhase(Proc802B0BB8 *PROCESS) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *NEXT;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[lbl_8033A708.PHASE].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if (MapIsPlayable(&lbl_802D49F8, UNIT->UX, UNIT->UY)) {
      return;
    }
  }
  ProcGoto(PROCESS, BMAP_AT_NEXT_PHASE);
}
#pragma pop

/* tu file BMapNextPhase */
#pragma push
PORT_C_BEGIN
void BMNextPhase(void *);
PORT_C_END

#pragma force_active on
void BMapNextPhase(void) {
  BMNextPhase(&lbl_8033A708);
}
#pragma pop

/* tu file BMapStartComputer */
#pragma push
#pragma force_active on
// starts the units that act on their own. the computer moves the enemy and the third army, and the partner army unless the
// player took it over
void BMapStartComputer(void *PROCESS) {
  u8 *CONTROLLERS = lbl_8033A708.CONTROLLERS;
  u8 *ORDER;

  if (CONTROLLERS[lbl_8033A708.PHASE] != 0) {
    ORDER = (u8 *)BMGetOrder((u8 *)&lbl_8033A708, lbl_8033A708.PHASE);
    switch (lbl_8033A708.PHASE) {
    case FACTION_PLAYER:
      AiPhaseStartOrders(PROCESS);
      break;
    case FACTION_BROTHER:
      if (ORDER != NULL) {
        if (*ORDER == 1) {
          AiPhaseStart(PROCESS);
        } else {
          AiPhaseStartOrders(PROCESS);
        }
      }
      break;
    case FACTION_ENEMY:
    case FACTION_THIRD:
      if (CONTROLLERS[lbl_8033A708.PHASE] == PLAYED_BY_GAME) {
        AiPhaseStart(PROCESS);
      }
      break;
    }
  }
}
#pragma pop

/* tu file BMapStartPlayer */
#pragma push
#pragma force_active on
// starts the player's control of a phase
void BMapStartPlayer(Proc802B0BB8 *PROCESS) {
  PORT_LEDGER("phase");
  if (lbl_8033A708.CONTROLLERS[lbl_8033A708.PHASE] == PLAYED_BY_PLAYER) {
    ProcStartBlocking(lbl_8028E9E8, PROCESS);
#ifdef FEPOR_RUNTIME
    if (lbl_8033A708.PHASE == FACTION_PLAYER) {
      fepor_player_phase(lbl_8033A708.TURN);
    }
#endif
  }
#ifdef FEPOR_RUNTIME
  if (lbl_8033A708.PHASE != FACTION_PLAYER) {
    fepor_state_milestone("fepor: phase changed");
  }
#endif
}
#pragma pop

/* tu file BMapEndPhase */
#pragma push
#pragma force_active on
// ends a phase: every unit can act again and gets its colour back
void BMapEndPhase(void) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;
  FactionMaskForQuery(FACTIONS_ON_MAP, FACTIONS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      UNIT->FLAGS &= ~UNIT_ACTED;
      if (!lbl_8033A708.OPT.F.UNITS_KEEP_DIRECTION && (*(u8 (*)(void *arg0, s8 arg1, s8 arg2))&MapIsPlayable)(&lbl_802D49F8, UNIT->X, UNIT->Y)) {
        MuRotationOpen(UNIT, 0x10, 0, (0.0f));
      }
      UNIT->FLAGS &= ~UNIT_REACH_MARKED;
    }
  }
  MapUpdateUnits(&lbl_802D49F8);
}
#pragma pop

/* tu file BMapUpdateOrderArmies */
#pragma push
#pragma force_active on
// notes again whose orders the units of this phase follow
void BMapUpdateOrderArmies(void) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *UNIT;

  FactionMaskForQuery(FACTIONS_OF_PHASE, FACTIONS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      UnitUpdateOrderArmy(UNIT);
    }
  }
  if (lbl_8033A708.PHASE == FACTION_PLAYER) {
    MapObjectsPhaseNop(&MAP_OBJECTS);
  }
}
#pragma pop

/* tu file BMapInit */
#pragma push
#ifdef __MWERKS__
void ArmyRaiseSupports(void *arg0);
#endif
PORT_C_BEGIN
void BMStartChapterClock(void *arg0);
PORT_C_END
#ifdef __MWERKS__
void FactionMaskSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 *arg8);
#else
#include "game/proto/army.h"
#endif
PORT_C_BEGIN
void UnitClrSkill(u32 *arg0, u8 arg1);
PORT_C_END
#pragma force_active on
// starts a chapter's map: support points for the pairs in the army, except when chapter 18 only goes on, and the marks of
// the last map go
void BMapInit(void) {
  u8 FACTIONS[8];
  s32 i;
  Unit802BB9C4 *NEXT, *UNIT;

  if (lbl_8033A708.CHAPTER != 29 && (lbl_8033A708.CHAPTER != 18 || (s32)lbl_8033A708.SAVE_PLACE >= 8 || (s32)lbl_8033A708.SAVE_PLACE < 5)) {
    ArmyRaiseSupports(&lbl_802D4744[FACTION_PLAYER]);
  }
  BMStartChapterClock(&lbl_8033A708);
  FactionMaskSet(1, 0, 0, 0, 0, 1, 1, 1, FACTIONS);
  for (i = 1; i <= UNIT_IDS; i++) {
    UNIT = unit_by_id(i);
    if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0) {
      UNIT->FLAGS &= ~(UNIT_LEFT | UNIT_BEGAN_CHAPTER);
      UnitClrSkill((u32 *)UNIT->SKILLS, SID_IMMORTAL);
    }
  }
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    UNIT->FLAGS |= UNIT_BEGAN_CHAPTER;
  }
  UnitsLoadModelsOnMap();
}
#pragma pop

/* tu file BMapReturnZero */
#pragma push
#pragma force_active on
// returns 0, nothing uses it
PORT_C_ENTRY s32 BMapReturnZero(void) {
    return 0;
}
#pragma pop
#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord BGM_CTRL_SCRIPT[11] = {
  0x00002003, (ProcWord)"E_BMapBGMCtrl",
  0x0000200F, (ProcWord)&BGMCtrlInit,
  0x0005100A,
  0x00001001,
  0x0000200F, (ProcWord)&BGMCtrlTick,
  0x0001100A,
  0x0000100C,
  0x00000000
};
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord BGM_WAIT_OPENING_SCRIPT[7] = {
  0x00002003, (ProcWord)"E_BMapBGMWaitOpening",
  0x0000201A, (ProcWord)&WaitForPhaseMusic,
  0x0000201A, (ProcWord)&WaitForPhaseMusicEnd,
  0x00000000
};
#pragma pop

#ifdef __MWERKS__
void UnitsBackToWaiting(void);
#else
PORT_C_ENTRY void UnitsBackToWaiting(void);
#endif
PORT_C_BEGIN
PORT_C_ENTRY s32 EventRunTurn(Proc802B0BB8 *arg0);
PORT_C_ENTRY s32 EventRunGameover(Proc802B0BB8 *arg0);
PORT_C_ENTRY s32 EventRunComplete(void *arg0);
PORT_C_ENTRY s32 EventCheckChapterEnd(void);
PORT_C_END
#ifdef __MWERKS__
s32 PhaseStartBless(sptr arg0);
#else
PORT_C_ENTRY s32 PhaseStartBless(sptr arg0);
#endif
#ifdef __MWERKS__
s32 PhaseStartStates(sptr arg0);
#else
PORT_C_ENTRY s32 PhaseStartStates(sptr arg0);
#endif
#ifdef __MWERKS__
s32 PhaseStartGauges(sptr arg0);
#else
PORT_C_ENTRY s32 PhaseStartGauges(sptr arg0);
#endif
#ifdef __MWERKS__
s32 PhaseStartHp(sptr arg0);
#else
PORT_C_ENTRY s32 PhaseStartHp(sptr arg0);
#endif
PORT_C_BEGIN
PORT_C_ENTRY s32 EventRunTurnAfter(Proc802B0BB8 *arg0);
PORT_C_END
#ifdef __MWERKS__
s32 PhaseEndStates(sptr arg0);
#else
PORT_C_ENTRY s32 PhaseEndStates(sptr arg0);
#endif
#ifdef __MWERKS__
void AchievementsOpen(void *arg0);
#else
PORT_C_ENTRY void AchievementsOpen(void *arg0);
#endif
#ifdef __MWERKS__
void GameOverStart(void *ARG0);
#else
PORT_C_ENTRY void GameOverStart(void *ARG0);
#endif
#ifdef __MWERKS__
void UnitDrawingFree(void);
#else
PORT_C_ENTRY void UnitDrawingFree(void);
#endif
#pragma push
#pragma force_active on
// the map from its start to its end. every phase begins with the story events, the banner, renewal and healing tiles, states
// and gauges, then the player or the computer moves
PORT_SECTION(".data") ProcWord BMAP_MAIN_SCRIPT[108] = {
  0x00002003, (ProcWord)"E_BMapMain",
  0x54911001,
  0x0000100A,
  0x0000200F, (ProcWord)&BMapInit,
  0x0000200F, (ProcWord)&vm_MapUpdate,
  0x0000200F, (ProcWord)&UnitsRequestSmallFaces,
  0x0000200F, (ProcWord)&UnitsBackToWaiting,
  0x0000200F, (ProcWord)&BMapCursorToHero,
  // BMAP_AT_PHASE
  0x00001001,
  0x00002025, (ProcWord)"E_TurnToken",
  0x00002012, (ProcWord)&EventRunTurn,
  0x00002012, (ProcWord)&EventRunGameover,
  0x00002012, (ProcWord)&EventRunComplete,
  0x00002012, (ProcWord)&EventCheckChapterEnd,
  0x0000200F, (ProcWord)&BMapSkipEmptyPhase,
  0x0000200F, (ProcWord)&BMapCursorToHeroOnPhase,
  0x0000200F, (ProcWord)&BMapShowPhase,
  0x0000100A,
  0x00001206,
  0x0000200F, (ProcWord)&BMapUpdateOrderArmies,
  0x00002012, (ProcWord)&PhaseStartBless,
  0x00002012, (ProcWord)&PhaseStartStates,
  0x00002012, (ProcWord)&PhaseStartGauges,
  0x00002012, (ProcWord)&PhaseStartHp,
  0x0000100A,
  0x0000200F, (ProcWord)&BMapUpdateSight,
  0x0000200F, (ProcWord)&BMapCursorToHeroOnPhase,
  0x00001206,
  0x00002025, (ProcWord)"E_TurnAToken",
  0x00002012, (ProcWord)&EventRunTurnAfter,
  // BMAP_AT_PLAY
  0x00041001,
  0x0000200F, (ProcWord)&BMapStartPlayer,
  0x0000100A,
  0x0000200F, (ProcWord)&BMapStartComputer,
  0x0000100A,
  0x00002012, (ProcWord)&PhaseEndStates,
  0x0000200F, (ProcWord)&BMapEndPhase,
  // BMAP_AT_NEXT_PHASE
  0x00051001,
  0x0000200F, (ProcWord)&BMapNextPhase,
  0x0000100C,
  // BMAP_AT_WON
  0x00011001,
  0x00002025, (ProcWord)"E_BMapBGMCtrl",
  0x0000200F, (ProcWord)&AchievementsOpen,
  0x0000100A,
  0x0013120B,
  0x0000200F, (ProcWord)&BMapEndChapter,
  0x0000200F, (ProcWord)&SoundReset,
  0x0006100C,
  // BMAP_AT_PART_WON
  0x00021001,
  0x00002025, (ProcWord)"E_BMapBGMCtrl",
  0x0000200F, (ProcWord)&BMapEndPart,
  0x0000200F, (ProcWord)&SoundReset,
  0x0014120B,
  0x0006100C,
  // BMAP_AT_GAME_OVER
  0x00031001,
  0x0000200F, (ProcWord)&MapCameraLock,
  0x0028100A,
  0x00002025, (ProcWord)"E_BMapBGMCtrl",
  0x0000200F, (ProcWord)&GameOverStart,
  0x0000100A,
  0x0019120B,
  // BMAP_AT_LEAVE
  0x00061001,
  0x0000200F, (ProcWord)&BMapFreeMap,
  0x0000100A,
  0x0000200F, (ProcWord)&UnitDrawingFree,
  0x0000200F, (ProcWord)&BMapFreeFiles,
  0x00000000
};
#pragma pop
