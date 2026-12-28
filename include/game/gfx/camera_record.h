// the current GCamera at *lbl_80375590 (0x190 bytes, allocated by CameraCreate in GCamera.c). it holds the viewport,
// scissor and the projection and view matrices, plus five display lists per pass (opaque, alpha, ...) whose nodes
// come from a pool of 16 byte entries. field names come from what the code does, f-names are offsets without a known meaning
#ifndef GAME_CAMERA_RECORD_H
#define GAME_CAMERA_RECORD_H

#include "game/vec3.h"

// the passes a picture is drawn in, and the settings of the graphics chip for each (CameraSetPass). PASS_FIRST is drawn first
// and PASS_LAST last, the other three in their order between them
typedef enum DrawPass {
  PASS_OPAQUE,
  // the texture has holes: what is less than half opaque doesn't show and doesn't cover anything
  PASS_CUTOUT,
  PASS_TRANSLUCENT,
  PASS_FIRST,
  PASS_LAST,
  // the settings that are left behind when all passes are through
  PASS_NONE,
  // for CameraSetPass: the settings of the pass that runs, for a function that has changed them
  PASS_CURRENT = -1
} DrawPass;

#define DRAW_PASSES 5
// each pass has five lists that are drawn one after the other. CameraAddDraw and the scripts use the middle one
#define DRAW_ORDERS 5
#define DRAW_ORDER_NORMAL 2

// the flags of a camera
#define CAMERA_PERSPECTIVE 0x1

typedef struct CamNode80375590 {
  struct CamNode80375590 *next;
  u32 x4;
  void (*fn)(void *);
  void *arg;
} CamNode80375590;

typedef struct Cam80375590 {
  u16 flags;
  u8 x2;
  u8 x3;
  f32 VIEWPORT[6];
  u16 SCISSOR[4];
  f32 PROJECTION[4][4];
  f32 VIEW_PROJECTION[4][4];
  f32 view[3][4];
  Vec pos;
  Vec at;
  Vec up;
  f32 fF8;
  Vec fFC;
  u8 pad108[0x114 - 0x108];
  CamNode80375590 *pool;
  u16 count;
  u16 max;
  CamNode80375590 *lists[DRAW_PASSES][DRAW_ORDERS];
  f32 NEAREST;
  f32 FURTHEST;
  f32 aspect;
  f32 FIELD_OF_VIEW;
} Cam80375590;

PORT_LAYOUT(Cam80375590_layout_check,
  (sizeof(Cam80375590) == 0x190 && PORT_OFFSET(Cam80375590, PROJECTION) == 0x24 &&
  PORT_OFFSET(Cam80375590, VIEW_PROJECTION) == 0x64 && PORT_OFFSET(Cam80375590, view) == 0xA4 &&
  PORT_OFFSET(Cam80375590, pos) == 0xD4 && PORT_OFFSET(Cam80375590, fFC) == 0xFC &&
  PORT_OFFSET(Cam80375590, pool) == 0x114 && PORT_OFFSET(Cam80375590, lists) == 0x11C &&
  PORT_OFFSET(Cam80375590, NEAREST) == 0x180))

extern Cam80375590 *lbl_80375590;

#ifndef __MWERKS__
PORT_C_BEGIN
Cam80375590 *CameraGet(void);
void CameraWorldToScreen(Cam80375590 *CAMERA, const Vec *POSITION, Vec *PROJECTED);
// graphics.widescreen: the point on the plane through the camera's look-at point that a pixel of the picture shows
// (pixel coordinates of the logical picture, 0 to 608 + 2 PAD wide and 0 to 448 high). false when the ray misses it
int fepor_wide_ground_point(const Cam80375590 *CAMERA, float PX, float PY, float *X, float *Y);
// graphics.widescreen: moves the map camera along the ground, by no more than the wide picture reaches past the 4:3
// one, so the wide strips show map instead of the void past its edges. the map covers 0 to MAP_W by 0 to MAP_H
void fepor_wide_map_clamp(Cam80375590 *CAMERA, float MAP_W, float MAP_H);
// the shift the last clamp applied, for the state dump
void fepor_wide_last_shift(float *X, float *Y);
PORT_C_END
#endif

#endif
