#include "m2c/m2c_prelude.h"
#include "game/screen/finale_script.h"
#include "game/proto/proc.h"

// starts the end of the game, PARENT waits for it
void FinaleStart(sptr PARENT) {
  ProcStartBlocking(FINALE_SCRIPT, (void *)PARENT);
}
