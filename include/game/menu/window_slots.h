#ifndef GAME_WINDOW_SLOTS_H
#define GAME_WINDOW_SLOTS_H

// the window base slots that the menu vtables of several units share. the tables only take their addresses, as (void *)&NAME, so they are declared as byte arrays once here
PORT_C_BEGIN
extern char FrameMenuItemDrawCentred[];
extern char WindowFindChild[];
extern char WindowSetClientOrigin[];
extern char WindowSetOrigin[];
PORT_C_END

#endif
