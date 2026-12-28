#include "m2c/m2c_prelude.h"
#include "game/proto/save_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/save/file_menu_work.h"
#include "game/proto/proc.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/save/load_chapter_titles_script.h"
#include "game/save/chapter_titles.h"
#pragma use_lmw_stmw on

PORT_C_BEGIN
void BasesPicturesRelease(void);
PORT_C_END

static inline void release_title(ResFixHdr **TEXTURES) {
  if (*TEXTURES != NULL) {
    TexturesReleaseSlot(TEXTURES);
  }
  *TEXTURES = NULL;
}

static inline void release_titles(Chap802A3CF0 *TITLE) {
  s32 i;

  for (i = 0; i < CHAPTER_TITLES; i++, TITLE++) {
    release_title(&TITLE->TEXTURES);
  }
}

// the end of the file menu
void FileMenuEnd(FileMenuProc *PROC) {
  FileMenuState *MENU = PROC->W.MENU;

  ProcEndScript(LOAD_CHAPTER_TITLES_SCRIPT);
  release_titles(CHAPTER_TITLES_TABLE);
  if (MENU->HAS_LAYOUT) {
    BasesPicturesRelease();
  }
  if (MENU->DRAW != NULL) {
    ProcEnd(MENU->DRAW);
  }
  if (MENU->RESOURCE != NULL) {
    TexturesReleaseSlot(&MENU->RESOURCE);
  }
  ArenaFree((u8 *)MENU);
  PROC->W.MENU = NULL;
  BGMQuietOff();
}
