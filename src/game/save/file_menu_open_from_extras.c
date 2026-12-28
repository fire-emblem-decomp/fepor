#include "m2c/m2c_prelude.h"
#include "game/save/file_menu_work.h"
#include "game/proto/proc.h"
#include "game/save/file_menu_script.h"

// opens the file menu again behind one of the extras. the scenes that come back here are in game_scenes.h
void FileMenuOpenFromExtras(sptr PARENT) {
  FileMenuProc *PROC = PROC_VIEW_OF(FileMenuProc, ProcStartBlocking(FILE_MENU_SCRIPT, (Proc802B0BB8 *)PARENT));

  PROC->W.MODE = FILE_MENU_FROM_EXTRAS;
}
