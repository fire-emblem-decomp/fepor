#include "m2c/m2c_prelude.h"
#include "game/screen/movie_room_strings.h"
#include "game/screen/movie_room_work.h"
#include "game/system/pad_record.h"
#include "game/proto/proc.h"
#include "game/proto/sound_manager.h"

// a plays a movie (label 1), b leaves, and the directions move the cursor
void MovieRoomInput(MovieRoomProc *PROC) {
  MovieRoomMenu *MENU;
  u32 TRIG;
  u32 REPEAT;
  s32 OLD;

  MENU = PROC->W.MENU;
  TRIG = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  REPEAT = PLAYER_PAD->trig;
  OLD = MENU->SELECTED;
  if (TRIG & PAD_KEY_A) {
    SFXPlay(MOVIE_ROOM_TEXT(0xA5, "SFX_SYS_SELECT1"), 100);
    ProcGoto(PROC_OF(PROC), 1);
    return;
  }
  if (TRIG & PAD_KEY_B) {
    SFXPlay(MOVIE_ROOM_TEXT(0xB5, "SFX_SYS_CANCEL1"), 100);
    ProcWake(PROC_OF(PROC));
    return;
  }
  if ((REPEAT & PAD_ANY_LEFT) && MENU->SELECTED % MOVIES_IN_ROW > 0) {
    MENU->SELECTED = OLD - 1;
    if (MENU->SELECTED < 0) {
      MENU->SELECTED = 0;
    }
  }
  if ((REPEAT & PAD_ANY_RIGHT) && MENU->SELECTED % MOVIES_IN_ROW < MOVIES_IN_ROW - 1) {
    MENU->SELECTED++;
    if (MENU->SELECTED >= MOVIES) {
      MENU->SELECTED = MOVIES - 1;
    }
  }
  if ((REPEAT & PAD_ANY_UP) && MENU->SELECTED >= MOVIES_IN_ROW) {
    MENU->SELECTED -= MOVIES_IN_ROW;
  }
  if ((REPEAT & PAD_ANY_DOWN) && MENU->SELECTED < MOVIES_IN_ROW) {
    MENU->SELECTED += MOVIES_IN_ROW;
  }
  if (OLD != MENU->SELECTED) {
    MENU->MOVE_TICKS = MOVIE_CURSOR_TICKS;
    MENU->FROM_X = MENU->CURSOR_X;
    MENU->FROM_Y = MENU->CURSOR_Y;
    MENU->TO_X = MENU->CELLS[MENU->SELECTED].X;
    MENU->TO_Y = MENU->CELLS[MENU->SELECTED].Y;
    SFXPlay(MOVIE_ROOM_TEXT(0xC5, "SFX_SYS_CURSOR_WINDOW_MOVE1"), 100);
  }
}
