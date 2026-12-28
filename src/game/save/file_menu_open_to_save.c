#include "m2c/m2c_prelude.h"
#include "game/save/file_menu_work.h"
#include "game/proto/save_functions.h"
#include "game/proto/proc.h"
#include "game/save/file_menu_script.h"
#include "game/system/game_flags.h"
#include "game/save/system_record.h"
#include "game/proto/memory_card.h"

// opens the file menu to save the game. a game without a card is not asked
void FileMenuOpenToSave(void *PARENT) {
  FileMenuProc *PROC;

  if ((lbl_803753B0 & EVENT_SUSPENDED) || (u8)SystemIsValid(&SYSTEM_RECORD)) {
    PROC = PROC_VIEW_OF(FileMenuProc, ProcStartBlocking(FILE_MENU_SCRIPT, (Proc802B0BB8 *)PARENT));
    PROC->W.MODE = FILE_MENU_SAVES;
    FILE_MENU_EXTRAS_CURSOR = 0;
  }
}
