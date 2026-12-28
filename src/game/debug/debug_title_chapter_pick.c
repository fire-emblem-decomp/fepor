#include "m2c/m2c_prelude.h"
#pragma push
#pragma cplusplus on
#include "game/screen/title_debug_menu.h"
#pragma pop
#include "game/system/game_scenes.h"
#include "game/system/database_tables.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/menu/menu_work.h"
#include "game/proto/bm_state.h"
#include "game/proto/system_functions.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/unit_functions.h"

#pragma cplusplus on
// the chapter row of the debug title menu: a new game in that chapter, with the difficulty the menu shows and a random number for
// BMNewGame. a game started here has an id of its own
extern "C" s32 DebugTitleChapterPick(Item80296CEC *SELF) {
  u8 DIFFICULTY = lbl_8033A708.DIFFICULTY;

  UnitsInitialize();
#ifdef __MWERKS__
  (*(void (*)(void *, u8, s32, s32, s32))&BMNewGame)(&lbl_8033A708, GetRnd(30) + 1, 0, 0, 1);
#else
  BMNewGame(&lbl_8033A708, GetRnd(30) + 1, 0, 0, 1);
#endif
  lbl_8033A708.DIFFICULTY = DIFFICULTY;
  {
    Tbl803754A4 *CHAPTER = (Tbl803754A4 *)ChapterGetByIndex(SELF->CHAPTER);
    BMSetChapter(&lbl_8033A708, (u8)CHAPTER->ID);
  }
  SYSTEM_RECORD.id = 0x0123456789ABCDEFLL;
  GameSetNextScene(SCENE_CHAPTER);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
