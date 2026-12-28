#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"

#include "game/system/proc_record.h"
struct V8029C298;
struct Scale;
#ifdef __MWERKS__
void WindowScaleProcStartClose(void *OWNER, void *WINDOW, void *BLOCKING, s32 FADE);
#else
struct Scale *WindowScaleProcStartClose(Proc802B0BB8 *OWNER, struct V8029C298 *WINDOW, u8 BLOCKING, u8 FADE);
#endif

// closes a window: it shrinks, with FADE it also fades, and it is taken away. BLOCKING holds the owner until it is done
void WindowClose(void *OWNER, void *WINDOW, void *BLOCKING, s32 FADE) {
#ifdef __MWERKS__
    WindowScaleProcStartClose(OWNER, WINDOW, BLOCKING, FADE);
#else
    WindowScaleProcStartClose(OWNER, WINDOW, (u8)(uptr)BLOCKING, (u8)FADE);
#endif
}
