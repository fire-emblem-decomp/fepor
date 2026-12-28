#include "m2c/m2c_prelude.h"
#include "game/save/file_menu_work.h"
#include "game/proto/memory_card.h"
#include "game/proto/proc.h"
#include "game/save/file_menu_script.h"
#include "game/save/system_record.h"

// opens the file menu behind the title
void FileMenuOpen(void *PARENT) {
  FileMenuProc *PROC;

  SystemMakeInvalid(&SYSTEM_RECORD);
  PROC = PROC_VIEW_OF(FileMenuProc, ProcStartBlocking(FILE_MENU_SCRIPT, (Proc802B0BB8 *)PARENT));
  PROC->W.MODE = FILE_MENU_FROM_TITLE;
  FILE_MENU_EXTRAS_CURSOR = 0;
}
