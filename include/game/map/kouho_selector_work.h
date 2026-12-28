#ifndef GAME_KOUHO_SELECTOR_WORK_H
#define GAME_KOUHO_SELECTOR_WORK_H

#include "game/system/proc_view.h"

#include "game/map/target_list.h"
struct Obj8002F0B0;

typedef struct KouhoSelectorWork {
  struct Obj8002F0B0 *OWNER;
  f32 X;
  f32 Y;
  s8 OLD_X;
  s8 OLD_Y;
  s8 CUR_X;
  s8 CUR_Y;
  // the place under the cursor, NULL between two of them, and the last one it was on
  Pos802F99C0 *CURRENT;
  Pos802F99C0 *PREVIOUS;
  // where the cursor of the map was before
  s8 START_X;
  s8 START_Y;
} KouhoSelectorWork;

PROC_VIEW(KouhoSelectorProc, KouhoSelectorWork)
PORT_LAYOUT(KouhoSelectorWorkLayout,
  PORT_OFFSET(KouhoSelectorProc, W.OWNER) == 0x30 &&
  PORT_OFFSET(KouhoSelectorProc, W.X) == 0x34 &&
  PORT_OFFSET(KouhoSelectorProc, W.Y) == 0x38 &&
  PORT_OFFSET(KouhoSelectorProc, W.OLD_X) == 0x3c &&
  PORT_OFFSET(KouhoSelectorProc, W.OLD_Y) == 0x3d &&
  PORT_OFFSET(KouhoSelectorProc, W.CUR_X) == 0x3e &&
  PORT_OFFSET(KouhoSelectorProc, W.CUR_Y) == 0x3f &&
  PORT_OFFSET(KouhoSelectorProc, W.CURRENT) == 0x40 &&
  PORT_OFFSET(KouhoSelectorProc, W.PREVIOUS) == 0x44 &&
  PORT_OFFSET(KouhoSelectorProc, W.START_X) == 0x48 &&
  PORT_OFFSET(KouhoSelectorProc, W.START_Y) == 0x49)

#endif
