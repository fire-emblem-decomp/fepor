#include "m2c/m2c_prelude.h"
#include "game/system/game_controller_work.h"
#include "game/proto/proc.h"
#include "game/system/game_controller_script.h"
#include "game/save/card_manager.h"

// makes the save buffer say that the picked trial map comes next
void GameMakeTrialSave(void) {
  SaveSlot801E4640 *SAVE = MEMORY_CARD.SAVE;
  SAVE->CHAPTER = PROC_VIEW_OF(GameControllerProc, ProcFind(lbl_8028D214))->W.TRIAL_MAP;
  SAVE->KIND = SAVE_TRIAL_MAP;
}
