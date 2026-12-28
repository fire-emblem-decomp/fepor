#ifndef GAME_EXP_WINDOW_WORK_H
#define GAME_EXP_WINDOW_WORK_H

#include "game/system/proc_view.h"

#include "game/unit/unit_record.h"
struct ResFixHdr;

// the experience bar
typedef struct ExpWindowWork {
  u8 PAD30[0x9];
  u8 ALPHA;
  // which of the two music slots gets quieter: 1 in a battle scene
  u8 SOUND_VARIANT;
  u8 PAD3B[0x1];
  u16 ELAPSED;
  // the experience shown
  u16 EXP;
  struct ResFixHdr *TEXTURE;
  Unit802BB9C4 *UNIT;
  s16 START_EXP;
  s16 EXPERIENCE_GAIN;
  s8 LEVEL_COUNT;
  u8 PAD4D[0x1];
  u8 BONUSES[0xa];
} ExpWindowWork;

PROC_VIEW(ExpWindowProc, ExpWindowWork)
PORT_LAYOUT(ExpWindowWorkLayout,
  PORT_OFFSET(ExpWindowProc, W.ALPHA) == 0x39 &&
  PORT_OFFSET(ExpWindowProc, W.SOUND_VARIANT) == 0x3a &&
  PORT_OFFSET(ExpWindowProc, W.ELAPSED) == 0x3c &&
  PORT_OFFSET(ExpWindowProc, W.EXP) == 0x3e &&
  PORT_OFFSET(ExpWindowProc, W.TEXTURE) == 0x40 &&
  PORT_OFFSET(ExpWindowProc, W.UNIT) == 0x44 &&
  PORT_OFFSET(ExpWindowProc, W.START_EXP) == 0x48 &&
  PORT_OFFSET(ExpWindowProc, W.EXPERIENCE_GAIN) == 0x4a &&
  PORT_OFFSET(ExpWindowProc, W.LEVEL_COUNT) == 0x4c &&
  PORT_OFFSET(ExpWindowProc, W.BONUSES) == 0x4e)

#endif
