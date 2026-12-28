#include "m2c/m2c_prelude.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/debug/debug_movie_count.h"
#include "game/debug/debug_movie_script.h"
#include "game/debug/debug_menu_strings.h"
#include "game/proto/proc.h"
#include "game/proto/movie.h"
#include "game/proto/sound_manager.h"
#include "game/debug/debug_movie_names.h"
#include "game/proto/menu.h"

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

struct Item80296310;
// plays the movie of a row, in place of the menu
s32 DebugMovieRowPick(struct Item80296310 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  char PATH[64];
  s32 INDEX = ITEM->W.SOURCE_INDEX;
  if (INDEX >= lbl_803757E8) {
    return MENU_SOUND_MISS;
  }
  ProcStartBlocking(lbl_80293FE8, MenuGetFirst(MENU)->PARENT);
  sprintf(PATH, STR_MOVIE_PATH, lbl_8031C950[INDEX]);
  MoviePlay(PATH, 0, 1);
  SoundMapMusicOff();
  BGMStopAll(250);
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
