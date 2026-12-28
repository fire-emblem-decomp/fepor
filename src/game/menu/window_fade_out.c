#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"

void WindowFadeProcStart(void *OWNER, void *WINDOW, void *BLOCKING, s32 MODE);

// fades a window out and takes it away. BLOCKING holds the owner until it is done
void WindowFadeOut(void *OWNER, void *WINDOW, void *BLOCKING) {
  WindowFadeProcStart(OWNER, WINDOW, BLOCKING, 1);
}
