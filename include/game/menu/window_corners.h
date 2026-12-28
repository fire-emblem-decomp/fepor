// a window as WindowToScreen walks it (Win8029C298 has the rest): its corner, the corner of its client area and its parent
#ifndef GAME_WINDOW_CORNERS_H
#define GAME_WINDOW_CORNERS_H
#include "game/menu/window_point.h"

typedef struct Rec8014071C {
  u8 PAD0[0xA];
  Pt8014071C CORNER;
  u8 PADE[0x12 - 0xE];
  Pt8014071C CLIENT;
  u8 PAD16[0x38 - 0x16];
  struct Rec8014071C *PARENT;
} Rec8014071C;

PORT_LAYOUT(Rec8014071CSizeCheck, sizeof(Rec8014071C) == 0x3C)

// the two corners of a window
typedef struct WindowEdges {
  u8 PAD0[0xA];
  Pt8014071C CORNER;
  Pt8014071C END;
} WindowEdges;

PORT_LAYOUT(WindowEdgesLayout, PORT_OFFSET(WindowEdges, CORNER) == 0xA && PORT_OFFSET(WindowEdges, END) == 0xE)

// the point IN of the client area as a point of the screen, written to OUT
#ifdef __cplusplus
extern "C" {
#endif
Pt8014071C *WindowToScreen(const Rec8014071C *WINDOW, Pt8014071C *OUT, const Pt8014071C *IN);
#ifdef __cplusplus
}
#endif
#endif
