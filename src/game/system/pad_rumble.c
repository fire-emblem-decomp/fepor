#include "m2c/m2c_prelude.h"
#include "game/port_map_pace.h"
#include "game/port_rumble.h"
#include "game/system/pad_record.h"
#include "game/proto/system_functions.h"
#include "game/map/game_state.h"
#ifdef PORT_GAME_SDK
void PADControlMotor(s32, u32);
#endif

// lets a controller rumble for some updates, unless the player turned that off
void PadRumble(void *PAD, u8 UPDATES) {
  Pad802F9918 *CONTROLLER = (Pad802F9918 *)PAD;
  if (!PORT_UNSEEN() && PORT_RUMBLE_WANTED() && lbl_8033A708.OPT.F.RUMBLE_OFF != 1) {
    PADControlMotor(CONTROLLER->chan, 1);
    CONTROLLER->rumble = UPDATES;
    PORT_RUMBLE_STARTED(UPDATES);
  }
}
