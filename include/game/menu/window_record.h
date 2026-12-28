// the window of the information screens as a plain record, V8029C298 of ui_constructors.h (address-based name). the
// units that build or read these objects store the vtable pointer by hand, so this is not the class
#ifndef GAME_WINDOW_RECORD_H
#define GAME_WINDOW_RECORD_H

typedef struct Win8029C298 {
  void *VT;
  s32 REFERENCES;
  // what WindowFind finds it by
  s16 ID;
  // the edges, inside the parent when there is one
  s16 LEFT, TOP, RIGHT, BOTTOM;
  // the part that holds the content, from the window's own corner
  s16 CLIENT_LEFT, CLIENT_TOP, CLIENT_RIGHT, CLIENT_BOTTOM;
  // the corner of the outermost window, from this one. WindowAddChild sets it, nothing reads it
  s16 ROOT_X, ROOT_Y;
  u8 COLOR[4];
  // the depth it is drawn at
  s16 DEPTH;
  // how long it takes to open, to close or to move
  s16 MOVE_TICKS;
  // each also counts for the children
  f32 ZOOM, OPACITY, BRIGHTNESS;
  // for Gfx2DStateTexture
  s32 DRAW_FLAGS;
  struct Win8029C298 *PARENT;
} Win8029C298;

PORT_LAYOUT(Win8029C298SizeCheck, sizeof(Win8029C298) == 0x3C)
PORT_LAYOUT(Win8029C298Depth, PORT_OFFSET(Win8029C298, DEPTH) == 0x22)
PORT_LAYOUT(Win8029C298Parent, PORT_OFFSET(Win8029C298, PARENT) == 0x38)
#endif
