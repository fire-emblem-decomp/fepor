#include "m2c/m2c_prelude.h"
#include "game/screen/movie_room_strings.h"
#include "game/screen/movie_room_work.h"
#include "game/proto/text_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/sound_manager.h"

#ifdef PORT_GAME_SDK
char *strcat(char *TARGET, const char *TEXT);
char *strcpy(char *TARGET, const char *TEXT);
#endif

static inline void place_cell(MovieRoomMenu *MENU, s32 INDEX, s32 X, s32 Y) {
  MENU->CELLS[INDEX].X = MENU->GRID_X + X;
  MENU->CELLS[INDEX].Y = MENU->GRID_Y + Y;
  MENU->CELLS[INDEX].BRIGHTNESS = 0x40;
  MENU->CELLS[INDEX].SELECTED = 0;
}

// puts the movies on their places, the cursor on the first one and the names of the buttons in the line at the bottom
void MovieRoomSetup(MovieRoomProc *PROC) {
  char PATH[0x40];
  MovieRoomMenu *MENU = PROC->W.MENU;

  LanguagePath(PATH, MOVIE_ROOM_TEXT(0xE1, "window/"), MOVIE_ROOM_TEXT(0xE9, "movieroom.tpl"));
  MENU->FLAGS = 0;
  MENU->SELECTED = 0;
  MENU->CURSOR_X = -100;
  MENU->CURSOR_Y = -100;
  MENU->GRID_X = 48;
  MENU->GRID_Y = 112;
  SoundStopAll(0);
  place_cell(MENU, 0, 42, 11);
  place_cell(MENU, 1, 196, 11);
  place_cell(MENU, 2, 350, 11);
  place_cell(MENU, 3, 42, 147);
  place_cell(MENU, 4, 196, 147);
  place_cell(MENU, 5, 350, 147);
  strcpy(MENU->HINTS, MOVIE_ROOM_TEXT(0xF7, "#P038"));
  strcat(MENU->HINTS, MessageGet(MOVIE_ROOM_TEXT(0xFD, "MMR_SELECT")));
  strcat(MENU->HINTS, MOVIE_ROOM_TEXT(0x108, "\201@#P027"));
  strcat(MENU->HINTS, MessageGet(MOVIE_ROOM_TEXT(0x110, "MMR_PLAY")));
  strcat(MENU->HINTS, MOVIE_ROOM_TEXT(0x119, "\201@#P028"));
  strcat(MENU->HINTS, MessageGet(MOVIE_ROOM_TEXT(0x121, "MMR_END")));
  // the cursor is there at once, the ticks are taken back
  MENU->MOVE_TICKS = MOVIE_CURSOR_TICKS;
  MENU->FROM_X = MENU->CURSOR_X;
  MENU->FROM_Y = MENU->CURSOR_Y;
  MENU->TO_X = MENU->CELLS[MENU->SELECTED].X;
  MENU->TO_Y = MENU->CELLS[MENU->SELECTED].Y;
  MENU->MOVE_TICKS = 0;
  MENU->CURSOR_X = MENU->TO_X;
  MENU->CURSOR_Y = MENU->TO_Y;
  TexturesLoadSlot(&MENU->PICTURES, PATH);
}
