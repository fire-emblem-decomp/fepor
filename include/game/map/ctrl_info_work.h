#ifndef GAME_CTRL_INFO_WORK_H
#define GAME_CTRL_INFO_WORK_H

#include "game/system/proc_view.h"

struct ResFixHdr;

// the bits of FLAGS: the hints are drawn at PX and PY once, and their line of text stays
#define CTRL_INFO_PLACED 0x1
#define CTRL_INFO_STAYS 0x2

// what DIRECTION says, and how long they slide
#define CTRL_INFO_IN 0
#define CTRL_INFO_OUT 1
#define CTRL_INFO_TICKS 8

// no words beside a button
#define CTRL_INFO_NONE 0xFFFF

// the button hints at the edge of the map (E_CtrlInfo)
typedef struct SidebarWork {
  u16 FLAGS;
  s16 DIRECTION;
  struct ResFixHdr *RESOURCE;
  f32 X;
  f32 Y;
  s16 PX;
  s16 PY;
  // how far they are in, up to CTRL_INFO_TICKS
  s16 COUNT;
  // ticks before they begin to slide
  s16 DELAY;
  // the pictures of the words beside a, b, x, y, z and start
  u16 IDS[6];
  // of the line of text
  s16 ALPHA;
} SidebarWork;

PROC_VIEW(SidebarProc, SidebarWork)
PORT_LAYOUT(SidebarWorkLayout,
  PORT_OFFSET(SidebarProc, W.FLAGS) == 0x30 &&
  PORT_OFFSET(SidebarProc, W.DIRECTION) == 0x32 &&
  PORT_OFFSET(SidebarProc, W.RESOURCE) == 0x34 &&
  PORT_OFFSET(SidebarProc, W.X) == 0x38 &&
  PORT_OFFSET(SidebarProc, W.Y) == 0x3c &&
  PORT_OFFSET(SidebarProc, W.PX) == 0x40 &&
  PORT_OFFSET(SidebarProc, W.PY) == 0x42 &&
  PORT_OFFSET(SidebarProc, W.COUNT) == 0x44 &&
  PORT_OFFSET(SidebarProc, W.DELAY) == 0x46 &&
  PORT_OFFSET_IDX(SidebarProc, W.IDS, 0) == 0x48 &&
  PORT_OFFSET_IDX(SidebarProc, W.IDS, 1) == 0x4a &&
  PORT_OFFSET_IDX(SidebarProc, W.IDS, 2) == 0x4c &&
  PORT_OFFSET_IDX(SidebarProc, W.IDS, 3) == 0x4e &&
  PORT_OFFSET_IDX(SidebarProc, W.IDS, 4) == 0x50 &&
  PORT_OFFSET_IDX(SidebarProc, W.IDS, 5) == 0x52 &&
  PORT_OFFSET(SidebarProc, W.ALPHA) == 0x54)

#endif
