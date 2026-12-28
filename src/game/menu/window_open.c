#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"

#include "game/system/proc_record.h"
struct V8029C298;
struct Scale;
#ifdef __MWERKS__
void WindowScaleProcStartOpen(void *OWNER, void *WINDOW, s32 BLOCKING, s32 FADE);
#else
struct Scale *WindowScaleProcStartOpen(Proc802B0BB8 *OWNER, struct V8029C298 *WINDOW, u8 BLOCKING, u8 FADE);
#endif

// opens a window: it grows, and with FADE it also fades in. BLOCKING holds the owner until it is done
void WindowOpen(void *OWNER, void *WINDOW, s32 BLOCKING, s32 FADE) {
    WindowScaleProcStartOpen(OWNER, WINDOW, BLOCKING, FADE);
}
