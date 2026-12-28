#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"

void WindowFadeProcStart(void *OWNER, void *WINDOW, void *BLOCKING, s32 MODE);

// fades a window in. BLOCKING holds the owner until it is done
void WindowFadeIn(void *OWNER, void *WINDOW, void *BLOCKING) {
  WindowFadeProcStart(OWNER, WINDOW, BLOCKING, 0);
}
