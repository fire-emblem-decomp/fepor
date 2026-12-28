#include "m2c/m2c_prelude.h"
#include "game/proto/event_functions.h"
#include "game/system/game_flags.h"

// adds a letter to the log. what doesn't fit into the line is lost
void TalkLogAddLetter(TalkLog *LOG, u8 LETTER) {
  s32 COLUMN;

  if (!(lbl_803753B0 & TALK_NOT_LOGGED)) {
    LOG->LINE_IS_NEW = 0;
    COLUMN = LOG->COLUMN;
    if (COLUMN <= TALK_LOG_COLUMNS - 2) {
      LOG->LINES[TALK_LOG_ROW(LOG->LINE)][COLUMN] = LETTER;
      LOG->COLUMN = LOG->COLUMN + 1;
      LOG->LINES[TALK_LOG_ROW(LOG->LINE)][LOG->COLUMN] = 0;
    }
  }
}
