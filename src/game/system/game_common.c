#include "m2c/m2c_prelude.h"
#include "game/proto/icon_sheet.h"

// the names in this file are parts of the game's first string pool
#ifdef __MWERKS__
#define STRING_AT_802708E0(N) (lbl_802708E0 + (N))
#else
PORT_C_BEGIN
extern char lbl_8027098B[];
PORT_C_END
#define STRING_AT_802708E0(N) ((u8 *)(lbl_8027098B + ((N) - 0xAB)))
#endif
#include "game/proto/game_common.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/item_functions.h"
#include "game/proto/text_draw.h"
#include "game/proto/file_cache.h"
#include "game/proto/GCamera.h"
#include "game/proto/face.h"
#include "game/proto/menu_frames.h"
#include "game/proto/event_scripts_init.h"
#include "game/proto/arena.h"
#include "game/proto/ai_phase.h"
#include "game/proto/sound_manager.h"
#include "game/proto/staff_effects.h"
#include "game/proto/face_files.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#pragma force_active off

/* tu file GameLoadCommonFiles */
#pragma push
#ifdef __MWERKS__
void IconSheetLoad(void *arg0);
#endif

#ifdef PORT_GAME_SDK
s32 snprintf(char *, u32, const char *, ...);
#endif
extern u8 lbl_802708E0[];
#include "game/system/language_names.h"
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif
#include "game/sound/script_volumes.h"

#pragma force_active on
// loads what every part of the game needs, once: the pack system.cmp with FE8Data.bin (people, classes, items), the camera, the
// lights, the icons and the texts of the language
void GameLoadCommonFiles(void) {
  char PATH[0x40];

  // the heap is a megabyte larger while it holds system.cmp packed and unpacked
  ArenaExtendLowHeap(0x100000);
  CacheLoad((char *)(STRING_AT_802708E0(0xB4))); // "system.cmp"
  ArenaExtendLowHeap(-0x100000);
  EventScriptsInit();
  CameraCreate(0x200);
  LightsClear();
  FogClear();
  DatabaseLoad((char *)(STRING_AT_802708E0(0xBF))); // "FE8Data.bin"
  AiDataLoad();
  ItemEffectsRegister();
  StaffEffectsRegister();
  FaceDataLoad();
  FacesClear();
  FacesInit();
  CacheSweep();
  FontsLoad();
  WindowTexturesLoad();
  IconSheetLoad(lbl_802FA7E8);
  IconSheetLoad(lbl_802FA830);
  ModuleLoad((const char *)(STRING_AT_802708E0(0xCB))); // "s/rect.bin"
  ModuleLoad((const char *)(STRING_AT_802708E0(0xD6))); // "window/rectdesc.bin"
  snprintf(PATH, sizeof(PATH), (char *)STRING_AT_802708E0(0xEA), lbl_8028D1FC[(u8)SYSTEM_RECORD.lang]); // "mess/%scommon.m"
  ModuleLoad(PATH);
  SoundStopAll(0);
  BGM_SCRIPT_VOLUME = 100;
  ENV_SCRIPT_VOLUME = 100;
  MAP_REVERB = 0;
  SoundMapMusicOn();
  lbl_8033A708.SCREEN_BRIGHTNESS = 0x40;
}
#pragma pop

/* tu file GameResetSettings */
#pragma push
#pragma force_active on
// clears the settings of the last game
void GameResetSettings(void) {
#ifdef __MWERKS__
  void *P = &lbl_8033A708.OPT;
  SettingsReset(P);
  SettingsApply(P);
#else
  SettingsReset(&lbl_8033A708.SETTINGS);
  SettingsApply(&lbl_8033A708.SETTINGS);
#endif
}
#pragma pop

/* tu file GameCountPlayTime */
#pragma push
#pragma force_active on
// adds the last tick to the time played, on every tick
void GameCountPlayTime(void) {
  lbl_8033A708.TIME += GameGetTickLength();
  lbl_8033A708.F60 += GameGetTickLength();
}
#pragma pop

/* tu file SystemWasReset */
#pragma push
u32 OSGetResetCode(void);

#pragma force_active on
// whether the console was reset, not switched on
u8 SystemWasReset(s32 UNUSED) {
  if ((OSGetResetCode() >> 31) == 0) {
    return 0;
  }
  return !(OSGetResetCode() & 0x10000);
}
#pragma pop

/* tu file ChapterSkipsSaveMenu */
#pragma push
#pragma force_active on
// after the chapter with id 29 the next one follows without the save menu
s32 ChapterSkipsSaveMenu(void) {
  return lbl_8033A708.CHAPTER == 0x1D;
}
#pragma pop

/* tu file BattleHeapDestroy */
#pragma push
#pragma force_active on
// gives up the heap that BattleHeapCreate makes for the battle preview
void BattleHeapDestroy(void) {
  ArenaDestroyLowHeap();
}
#pragma pop

/* tu file BattleHeapCreate */
#pragma push
#pragma force_active on
// makes the heap for the files of the battle preview, 11 mb
void BattleHeapCreate(void) {
  ArenaCreateLowHeap((const char *)(STRING_AT_802708E0(0xfa)), 0xb00000); // "BATTLE_FILE"
}
#pragma pop
