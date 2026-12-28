#include "m2c/m2c_prelude.h"
#include "game/proto/proc.h"
#include "game/system/proc_record.h"

#ifdef __MWERKS__
s32 BasesPicturesAreReady();
#else
PORT_C_BEGIN
u8 BasesPicturesAreReady(void);
PORT_C_END
#endif

// waits for the pictures
void BasesDebugWaitLoaded(Proc802B0BB8 *PROCESS) {
    if (BasesPicturesAreReady() != 0) {
        ProcWake(PROCESS);
    }
}
