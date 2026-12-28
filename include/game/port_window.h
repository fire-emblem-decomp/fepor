#ifndef FEPOR_PORT_WINDOW_H
#define FEPOR_PORT_WINDOW_H

#include <aurora/aurora.h>

typedef union SDL_Event SDL_Event;

#ifdef __cplusplus
extern "C" {
#endif

// the whole window, frame included, lies in the usable area of its display at start, after a size change and after full screen.
// a size too large for the display is shown smaller in the same shape, the option keeps the chosen one. test runs
// (FEPOR_WINDOW=background) keep the exact size and stay beside the desktop, unless FEPOR_TEST_WINDOW_AREA=<x>,<y>,<w>,<h>
// names an area to use as the display's

// the size and place of the first window, before aurora creates it
void fepor_window_plan(AuroraConfig *CONFIG);
// aurora is up. looks at the real frame and moves the window if the plan was off
void fepor_window_started(void);
// the size option. 0 for the default one
void fepor_window_set_size(unsigned int WIDTH, unsigned int HEIGHT);
// nothing of the picture is seen. a window behind others or beside the desktop doesn't count
int fepor_window_minimized(void);
// every event of the window thread
void fepor_window_event(const SDL_Event *EVENT);

#ifdef __cplusplus
}
#endif

#endif
