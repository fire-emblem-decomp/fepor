#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

#ifndef __MWERKS__
TalkLog TALK_LOG;
#endif

// empties the log
void TalkLogClear(void) {
  u32 LINE;
  TALK_LOG.LINE_IS_NEW = TALK_LOG.COLUMN = TALK_LOG.LINE = LINE = 0;
  for (; LINE < TALK_LOG_LINES; LINE++) {
    TALK_LOG.LINES[TALK_LOG_ROW(LINE)][0] = 0;
  }
}
