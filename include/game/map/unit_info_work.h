#ifndef GAME_UNIT_INFO_WORK_H
#define GAME_UNIT_INFO_WORK_H

#include "game/system/proc_view.h"

struct Unit802BB9C4;
struct ResFixHdr;

// the balloon over the unit under the cursor (E_UnitInfo)
typedef struct UnitInfoWork {
  struct Unit802BB9C4 *UNIT;
  s16 F34; // (inferred)
  s16 PORTRAIT;
  u8 ALPHA;
  u8 FADE_FRAME;
  u8 TARGET_ALPHA;
  u8 FADE_DURATION;
  u8 PAD3C[4];
  struct ResFixHdr *PICTURES;
  s16 X;
  s16 Y;
} UnitInfoWork;

PROC_VIEW(UnitInfoProc, UnitInfoWork)
PORT_LAYOUT(UnitInfoWorkLayout,
  PORT_OFFSET(UnitInfoProc, W.UNIT) == 0x30 &&
  PORT_OFFSET(UnitInfoProc, W.F34) == 0x34 &&
  PORT_OFFSET(UnitInfoProc, W.PORTRAIT) == 0x36 &&
  PORT_OFFSET(UnitInfoProc, W.ALPHA) == 0x38 &&
  PORT_OFFSET(UnitInfoProc, W.FADE_FRAME) == 0x39 &&
  PORT_OFFSET(UnitInfoProc, W.TARGET_ALPHA) == 0x3a &&
  PORT_OFFSET(UnitInfoProc, W.FADE_DURATION) == 0x3b &&
  PORT_OFFSET(UnitInfoProc, W.PICTURES) == 0x40 &&
  PORT_OFFSET(UnitInfoProc, W.X) == 0x44 &&
  PORT_OFFSET(UnitInfoProc, W.Y) == 0x46)

#endif
