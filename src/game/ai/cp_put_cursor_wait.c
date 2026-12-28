#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/proto/map_cursor.h"
#include "game/ai/cp_put_cursor_work.h"
#include "game/system/pad_record.h"

// keeps the cursor on the target for 45 ticks, or until a or start is held
void CpPutCursorWait(CpPutCursorProc *PROC) {
    if ((PLAYER_PAD->held & (PAD_KEY_A | PAD_KEY_START)) || (PROC->W.TICK > 45)) {
        ProcWake(PROC_OF(PROC));
        return;
    }
    MapCursorTick();
    PROC->W.TICK++;
}
