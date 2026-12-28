#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"

// ends the line of the log, when a talk begins
void TalkLogBeginTalk(TalkLog *LOG) {
  if (LOG->LINE_IS_NEW == 0) {
    LOG->LINES[TALK_LOG_ROW(LOG->LINE)][LOG->COLUMN] = 0;
    LOG->COLUMN = 0;
    LOG->LINE = LOG->LINE + 1;
    LOG->LINES[TALK_LOG_ROW(LOG->LINE)][LOG->COLUMN] = 0;
    LOG->LINE_IS_NEW = 1;
  }
}
