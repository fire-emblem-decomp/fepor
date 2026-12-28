#include "m2c/m2c_prelude.h"
#include "game/proto/memory_card.h"
#include "game/system/game_controller_work.h"
#include "game/proto/proc.h"
#include "game/proto/bm_state.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/map_camera.h"
#include "game/proto/bmap_main.h"
#include "game/system/game_controller_script.h"
#include "game/map/game_state.h"
#include "game/save/card_manager.h"
#include "game/system/game_scenes.h"
#pragma force_active off

#pragma push
u8 UnitsAreDeployed(void);

#ifdef __MWERKS__
void BMSetCursor(Glb8033A708 *arg0, f32 farg0, f32 farg1);
#endif

static inline void set_next_scene(s32 SCENE) {
  GameControllerProc *GAME = PROC_VIEW_OF(GameControllerProc, ProcFind(lbl_8028D214));
  GAME->W.SCRIPT_LABEL = SCENE;
}

#pragma force_active on
// the game goes on from the save in the card buffer: reads it and picks the scene by what kind of save it is
void GameContinueFromSave(void) {
  SaveSlot801E4640 *SAVE = MEMORY_CARD.SAVE;

  AramClear();
  TalkLogClear();
  SaveLoadGame(SAVE);
  switch (SAVE->KIND) {
  case SAVE_TRIAL_MAP:
    lbl_8033A708.OPT.F.TRIAL_MAP = 1;
    BMSetChapter(&lbl_8033A708, SAVE->CHAPTER);
    BMClearWins(&lbl_8033A708);
  case SAVE_NEXT_CHAPTER:
    CardClose(&MEMORY_CARD);
    set_next_scene(SCENE_CHAPTER);
    break;
  case SAVE_PART_2:
  case SAVE_PART_3:
  case SAVE_PART_4:
    BMapLoadFiles();
    BMInitChapter();
    SaveLoadGame(SAVE);
    CardClose(&MEMORY_CARD);
    set_next_scene(SCENE_CHAPTER_PART);
    break;
  case SAVE_IN_BASES:
    BMapLoadFiles();
    BMInitChapter();
    SaveLoadGame(SAVE);
    CardClose(&MEMORY_CARD);
    if (!UnitsAreDeployed()) {
      UnitsEndChapter();
      set_next_scene(SCENE_BASES);
      break;
    }
    BMSetCursor(&lbl_8033A708, lbl_8033A708.F52, lbl_8033A708.F53);
    MapCameraJumpAndTurn();
    set_next_scene(SCENE_LOADED_BASES);
    break;
  case SAVE_AT_DEPLOYMENT:
    BMapLoadFiles();
    BMInitChapter();
    SaveLoadGame(SAVE);
    CardClose(&MEMORY_CARD);
    set_next_scene(SCENE_LOADED_DEPLOYMENT);
    break;
  case SAVE_NEW_GAME:
    CardClose(&MEMORY_CARD);
#ifndef __MWERKS__
    // the buffer is gone, the host kept a copy of the slot (port_late_free.h)
    SAVE = MEMORY_CARD.SAVE;
#endif
    SaveLoadGame(SAVE);
    UnitsInitialize();
    set_next_scene(SCENE_CHAPTER);
    break;
  case SAVE_SUSPENDED:
    set_next_scene(SCENE_RESUME);
    break;
  case SAVE_CHAPTER_CLEARED:
    break;
  }
}
#pragma pop
