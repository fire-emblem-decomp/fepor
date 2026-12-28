#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/save_functions.h"
#include "game/proto/system_functions_apart.h"

#include "game/save/stream_name.h"

#include "game/map/game_state.h"
#include "game/save/save_wire.h"
#include "game/proto/map_functions.h"

// reads the state of the game from a save, in the order BMSave writes it
void BMLoad(Glb8033A708 *STATE, Stream8017C2A4 *SAVE) {
  s32 i;

  save_get_s16s(SAVE, STATE->VARS, 8);
  STATE->CHAPTER = StreamGetU8(SAVE);
  STATE->LAST_CHAPTER = STATE->CHAPTER;
  STATE->PHASE = StreamGetU8(SAVE);
  STATE->TURN = StreamGetU16(SAVE);
  for (i = 0; i < 4; i++) {
    STATE->CONTROLLERS[i] = StreamGetU8(SAVE);
  }
  STATE->GOLD = StreamGetU32(SAVE);
  STATE->BEXP = StreamGetU32(SAVE);
  StreamGetBytes((void *)SAVE, 0x30, (void *)(STATE->GOALS));
  STATE->F50 = StreamGetU8(SAVE);
  STATE->F51 = StreamGetU8(SAVE);
  STATE->F52 = StreamGetU8(SAVE);
  STATE->F53 = StreamGetU8(SAVE);
  STATE->SAVE_PLACE = StreamGetU8(SAVE);
  STATE->DEPLOYED = StreamGetU8(SAVE);
  STATE->F56 = StreamGetU8(SAVE);
  STATE->PLAYTHROUGH = StreamGetU8(SAVE);
  STATE->TIME = StreamGetU64(SAVE);
  STATE->F60 = StreamGetU64(SAVE);
  STATE->REPO_PROFIT = StreamGetU32(SAVE);
  STATE->REPO_LOSS = StreamGetU32(SAVE);
  STATE->REPO_EXP = StreamGetU16(SAVE);
  STATE->REPO_SCORE = StreamGetU16(SAVE);
  SkillSetLoad(STATE->LESSONS_LISTED, SAVE);
  SkillSetLoad(STATE->LESSONS_READ_WORDS, SAVE);
  ArmyOrderLoad(STATE->PLAYER_ORDER, (sptr)SAVE);
  ArmyOrderLoad(STATE->BROTHER_ORDER, (sptr)SAVE);
  SettingsLoad(&STATE->OPT, SAVE);
  EventFlagsLoad(&STATE->EVENT_FLAGS, SAVE);
  save_get_log(SAVE, STATE->LOG, 0x28);
  StreamGetBytes((void *)SAVE, 0x18, (void *)(STATE->NAME));
  SAVE->CUR += 8;
}
