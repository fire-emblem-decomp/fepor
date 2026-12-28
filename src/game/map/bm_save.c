#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/stream_write.h"

#include "game/map/game_state.h"
#include "game/save/save_wire.h"

// writes the state of the game into a save, the block "BMST". the cursor goes in as whole tiles
void BMSave(Glb8033A708 *STATE, void *SAVE) {
  int i;

  save_put_s16s(SAVE, STATE->VARS, 8);
  StreamPutU8(SAVE, STATE->CHAPTER);
  StreamPutU8(SAVE, STATE->PHASE);
  StreamPutU16(SAVE, STATE->TURN);
  for (i = 0; i < 4; i++) {
    StreamPutU8(SAVE, STATE->CONTROLLERS[i]);
  }
  StreamPutU32(SAVE, STATE->GOLD);
  StreamPutU32(SAVE, STATE->BEXP);
  StreamPutBytes((void *)SAVE, 0x30, (void *)(STATE->GOALS));
  StreamPutU8(SAVE, STATE->F50);
  StreamPutU8(SAVE, STATE->F51);
  StreamPutU8(SAVE, (s32)STATE->GRID_X);
  StreamPutU8(SAVE, (s32)STATE->GRID_Y);
  StreamPutU8(SAVE, STATE->SAVE_PLACE);
  StreamPutU8(SAVE, STATE->DEPLOYED);
  StreamPutU8(SAVE, STATE->F56);
  StreamPutU8(SAVE, STATE->PLAYTHROUGH);
  StreamPutU64(SAVE, STATE->TIME);
  StreamPutU64(SAVE, STATE->F60);
  StreamPutU32(SAVE, STATE->REPO_PROFIT);
  StreamPutU32(SAVE, STATE->REPO_LOSS);
  StreamPutU16(SAVE, STATE->REPO_EXP);
  StreamPutU16(SAVE, STATE->REPO_SCORE);
  SkillSetSave(STATE->LESSONS_LISTED, SAVE);
  SkillSetSave(STATE->LESSONS_READ_WORDS, SAVE);
  ArmyOrderSave(STATE->PLAYER_ORDER, (sptr)SAVE);
  ArmyOrderSave(STATE->BROTHER_ORDER, (sptr)SAVE);
  SettingsSave(&STATE->OPT, SAVE);
  EventFlagsSave(&STATE->EVENT_FLAGS, SAVE);
  save_put_log(SAVE, STATE->LOG, 0x28);
  StreamPutText(SAVE, 0x18, STATE->NAME);
  StreamFill(SAVE, 8, 0);
}
