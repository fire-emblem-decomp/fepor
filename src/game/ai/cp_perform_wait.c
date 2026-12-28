#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/ai/cp_perform_work.h"
#include "game/proto/proc.h"
#include "game/system/proc_record.h"

// waits for the action to finish
void CpPerformWait(void *PROC) {
    u8 (*CHECK)();
    u8 FINISHED;

    CHECK = ((MapAction80298838Proc *)PROC)->W.CHECK;
    if (CHECK != NULL) {
        FINISHED = CHECK();
    } else {
        FINISHED = 1;
    }
    if (FINISHED == 1) {
        ProcWake(PROC);
    }
}
