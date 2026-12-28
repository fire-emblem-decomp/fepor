#include "m2c/m2c_prelude.h"
#include "game/menu/menu_item_work.h"
#include "game/debug/debug_movie_count.h"
#include "game/debug/debug_menu_strings.h"
#include "game/debug/debug_movie_names.h"

struct Item80296310;
// a row of the menu of movies: its file name. the row right after the last movie is let through too
char *DebugMovieRowLabel(struct Item80296310 *SELF, MenuItemProc *ITEM) {
  s32 INDEX = ITEM->W.SOURCE_INDEX;
  if (INDEX > lbl_803757E8) {
    return STR_EMPTY;
  }
  return lbl_8031C950[INDEX];
}
