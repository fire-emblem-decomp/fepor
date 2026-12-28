#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/module_release.h"

#include "game/map/chapter_message_file.h"

// frees the event script and the messages of the chapter
void ChapterFreeFiles(void) {
  if (lbl_80376398 != NULL) {
    ModuleRelease(lbl_80376398);
  }
  vm_CmFreeScript();
}
