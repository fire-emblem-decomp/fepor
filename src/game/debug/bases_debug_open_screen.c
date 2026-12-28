#include "m2c/m2c_prelude.h"
#ifdef __MWERKS__
#define STRING_8027F9A4_2C (lbl_8027F9A4 + 0x2C)
#else
#include "game/system/process_name_strings.h"
#define STRING_8027F9A4_2C (lbl_8027F9C1 + 15)
#endif
#include "game/bases/bases_work.h"
#include "game/proto/bases_functions.h"
#include "game/proto/outfit.h"

#ifdef PORT_GAME_SDK
void strcpy(char *, const char *);
#endif

extern char lbl_8027F9A4[];
extern char lbl_80339E80[];

#pragma opt_common_subs off
// opens the screen that was asked for
void BasesDebugOpenScreen(void *PROCESS) {
  switch (((BasesDebugProc *)PROCESS)->W.ARGUMENT) {
  case 0:
    OutfitOpen(PROCESS);
    break;
  case 1:
    strcpy(lbl_80339E80, STRING_8027F9A4_2C);
    TextEditorOpen(lbl_80339E80, STRING_8027F9A4_2C, PROCESS);
    break;
  }
}
