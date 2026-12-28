#include "m2c/m2c_prelude.h"
#include "game/save/save_update_script.h"
#include "game/proto/save_functions.h"
#include "game/proto/proc.h"

// converts the saves of an older version on the memory card, from the debug menu
void SaveUpdateStart(Proc802B0BB8 *PARENT) {
  ProcStartBlocking(SAVE_UPDATE_SCRIPT, PARENT);
}
