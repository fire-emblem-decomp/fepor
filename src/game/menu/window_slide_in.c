#include "m2c/m2c_prelude.h"
#include "game/proto/window_slides.h"

void WindowSlideProcStart(void *OWNER, void *WINDOW, const void *END, u8 BLOCKING, s32 MODE);

// slides a window to a position and fades it in. BLOCKING holds the owner until it is done
void WindowSlideIn(void *OWNER, void *WINDOW, const void *END, u8 BLOCKING) {
  WindowSlideProcStart(OWNER, WINDOW, END, BLOCKING, 1);
}
