#include "m2c/m2c_prelude.h"
#include "game/save/system_record.h"
#include "game/screen/illust_room_strings.h"
#include "game/screen/illust_room_cube.h"
#include "game/screen/illust_room_work.h"
#include "game/system/pad_record.h"
#include "game/proto/system_functions.h"
#include "game/proto/proc.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/fade.h"
#include "game/proto/sound_manager.h"
#include "game/proto/memory_card.h"
#pragma use_lmw_stmw on

// goes to the next illustration (label 3). the cursor of the titles behind it comes along
static inline void show_next(IllustRoomProc *PROC, IllustGrid *GRID, Arrow80057BE4 **ARROW) {
  s32 PLACE;
  while (GRID->SELECTED / ILLUST_IN_ROW - GRID->SCROLL <= 0 && GRID->SCROLL > 0) {
    GRID->SCROLL--;
  }
  while (GRID->SELECTED / ILLUST_IN_ROW - GRID->SCROLL >= ILLUST_ROWS_SHOWN - 1 && GRID->SCROLL < illust_rows(GRID) - ILLUST_ROWS_SHOWN) {
    GRID->SCROLL++;
  }
  SideArrowPress(*ARROW);
  PLACE = GRID->SELECTED - GRID->SCROLL * ILLUST_IN_ROW;
  GRID->MOVE_TICKS = 0;
  GRID->CURSOR_X = (PLACE % ILLUST_IN_ROW) * 160 + 69;
  GRID->CURSOR_Y = (PLACE / ILLUST_IN_ROW) * 28 + 156;
  SFXPlay(ILLUST_ROOM_TEXT(0xE3D, "SFX_SYS_INFO_WINDOW_SELECT1"), 100);
  ProcGoto(PROC_OF(PROC), 3);
}

// an illustration is shown: a and b go back to the titles (label 1), up and down to the one before and after it. persons the player
// doesn't know yet are left out
void IllustRoomViewInput(IllustRoomProc *PROC) {
  IllustGrid *GRID;
  s32 TRIG;
  s32 REPEAT;

  GRID = PROC->W.GRID;
  REPEAT = PLAYER_PAD->trig;
  TRIG = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  if (((TRIG & PAD_KEY_A) && !FadeIsRunning()) || ((TRIG & PAD_KEY_B) && !FadeIsRunning())) {
    SFXPlay(ILLUST_ROOM_TEXT(0xE2D, "SFX_SYS_CANCEL1"), 100);
    ProcGoto(PROC_OF(PROC), 1);
    FadeStart(3, 180);
  } else if ((REPEAT & PAD_ANY_UP) && !FadeIsRunning()) {
    do {
      GRID->SELECTED--;
      if (GRID->SELECTED < 0) {
        GRID->SELECTED = GRID->COUNT - 1;
      }
    } while (GRID->MODE == ILLUST_SET_CUBE && !SystemHasPerson(&SYSTEM_RECORD, PersonGetByPID(ILLUST_ROOM_CUBE[GRID->SELECTED].LABEL)));
    show_next(PROC, GRID, &GRID->UP);
  } else if ((REPEAT & PAD_ANY_DOWN) && !FadeIsRunning()) {
    do {
      GRID->SELECTED++;
      if (GRID->SELECTED >= GRID->COUNT) {
        GRID->SELECTED = 0;
      }
    } while (GRID->MODE == ILLUST_SET_CUBE && !SystemHasPerson(&SYSTEM_RECORD, PersonGetByPID(ILLUST_ROOM_CUBE[GRID->SELECTED].LABEL)));
    show_next(PROC, GRID, &GRID->DOWN);
  }
}
