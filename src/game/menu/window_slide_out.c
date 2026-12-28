#include "m2c/m2c_prelude.h"
#include "game/proto/window_slides.h"

void WindowSlideProcStart(void *OWNER, void *WINDOW, const void *END, u8 BLOCKING, s32 MODE);

// slides a window to a position, fades it out and takes it away. BLOCKING holds the owner until it is done
void WindowSlideOut(void *OWNER, void *WINDOW, const void *END, u8 BLOCKING) {
  WindowSlideProcStart(OWNER, WINDOW, END, BLOCKING, 2);
}
