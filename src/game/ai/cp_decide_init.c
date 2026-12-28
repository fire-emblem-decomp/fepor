#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/ai/cp_decide_work.h"

// starts with the first round over the units
void CpDecideInit(void *PROC) {
    ((AiDecideProc *)PROC)->W.PASS = 0;
}
