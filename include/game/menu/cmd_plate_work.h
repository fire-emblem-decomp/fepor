#ifndef GAME_CMD_PLATE_WORK_H
#define GAME_CMD_PLATE_WORK_H

#include "game/system/proc_view.h"

#include "game/vec3.h"

typedef struct CmdPlateWork {
  Vec POSITION;
  Vec FROM;
  Vec TO;
  u8 TICK;
  u8 DURATION;
  u8 MODE;
  u8 PAD57[0x1];
  char NAME[0x17];
  u8 INDEX;
} CmdPlateWork;

PROC_VIEW(CmdPlateProc, CmdPlateWork)
PORT_LAYOUT(CmdPlateWorkLayout,
  PORT_OFFSET(CmdPlateProc, W.POSITION.x) == 0x30 &&
  PORT_OFFSET(CmdPlateProc, W.POSITION.y) == 0x34 &&
  PORT_OFFSET(CmdPlateProc, W.POSITION.z) == 0x38 &&
  PORT_OFFSET(CmdPlateProc, W.FROM.x) == 0x3c &&
  PORT_OFFSET(CmdPlateProc, W.FROM.y) == 0x40 &&
  PORT_OFFSET(CmdPlateProc, W.FROM.z) == 0x44 &&
  PORT_OFFSET(CmdPlateProc, W.TO.x) == 0x48 &&
  PORT_OFFSET(CmdPlateProc, W.TO.y) == 0x4c &&
  PORT_OFFSET(CmdPlateProc, W.TO.z) == 0x50 &&
  PORT_OFFSET(CmdPlateProc, W.TICK) == 0x54 &&
  PORT_OFFSET(CmdPlateProc, W.DURATION) == 0x55 &&
  PORT_OFFSET(CmdPlateProc, W.MODE) == 0x56 &&
  PORT_OFFSET(CmdPlateProc, W.NAME) == 0x58 &&
  PORT_OFFSET(CmdPlateProc, W.INDEX) == 0x6f)

#endif
