#include "m2c/m2c_prelude.h"
#include "game/save/card_sweep_script.h"
#include "game/proto/save_functions.h"
#include "game/proto/proc.h"

// starts the script that repairs the card, PARENT waits for it
void CardSweep(void *UNUSED, void *PARENT) {
  ProcStartBlocking(CARD_SWEEP_SCRIPT, PARENT);
}
