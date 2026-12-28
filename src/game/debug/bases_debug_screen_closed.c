#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"

// goes on once the screen has closed
void BasesDebugScreenClosed(Proc802B0BB8 *PROCESS) {
    ProcWake(PROCESS);
}
