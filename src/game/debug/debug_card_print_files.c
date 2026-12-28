#include "m2c/m2c_prelude.h"
#include "game/debug/debug_menu_strings.h"
#include "game/proto/debug_functions.h"
#include "game/proto/card_jobs.h"
#include "game/proto/memory_card.h"
#include "game/save/card_manager.h"
#pragma force_active off

/* tu file DebugCardPrintFiles */
#pragma push
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma pool_strings on

u8 SaveIsThere(SaveSlot801E4640 *FILE);

#pragma force_active on
// "Cardfile" of the debug menu prints the files on the memory card: the six there are, which of them are the five saves, and the two
// the game keeps for itself
void DebugCardPrintFiles(void) {
  s32 i;
  SaveSlot801E4640 *FILE;
  u8 SERIAL;
  s32 j;
  SaveSlot801E4640 *LOGICAL;
  s32 k;
  SaveSlot801E4640 *OWN;

  if (vm_MCResult() == 0 || vm_MCResult() == -0x42) {
    DebugPrint(STR_LINE);
    for (i = 0; i < 6; i++) {
      DebugPrint(STR_PHY, i);
      FILE = CardGetSaveBlock(&MEMORY_CARD, i);
      if (!SaveIsThere(FILE)) {
        SERIAL = FILE->FILE_ID;
        DebugPrint(STR_PHY_NO_FILE, SERIAL, SaveGetSerial(FILE));
      } else if (FILE->STATE == 1) {
        SERIAL = FILE->FILE_ID;
        DebugPrint(STR_PHY_ERASED, SERIAL, SaveGetSerial(FILE));
      } else {
        SERIAL = FILE->FILE_ID;
        DebugPrint(STR_LOGICAL_FILE, SERIAL, SaveGetSerial(FILE));
      }
    }
    DebugPrint(STR_LINE);
    for (j = 0; j < 5; j++) {
      DebugPrint(STR_LOG, j);
      LOGICAL = CardFindFile(&MEMORY_CARD, j);
      if (LOGICAL == NULL) {
        DebugPrint(STR_NO_FILE);
      } else {
        SERIAL = LOGICAL->FILE_ID;
        DebugPrint(STR_LOGICAL_FILE, SERIAL, SaveGetSerial(LOGICAL));
      }
    }
    DebugPrint(STR_LINE);
    for (k = 0; k < 2; k++) {
      DebugPrint(STR_INT, k);
      OWN = CardGetSuspendBlock(&MEMORY_CARD, k);
      if (!SaveIsThere(OWN)) {
        SERIAL = OWN->SUSPENDED_FILE;
        DebugPrint(STR_PHY_NO_FILE, SERIAL, SaveGetSerial(OWN));
      } else if (OWN->STATE == 1) {
        SERIAL = OWN->SUSPENDED_FILE;
        DebugPrint(STR_PHY_ERASED, SERIAL, SaveGetSerial(OWN));
      } else {
        SERIAL = OWN->SUSPENDED_FILE;
        DebugPrint(STR_OWN_FILE, SERIAL, SaveGetSerial(OWN));
      }
    }
    DebugPrint(STR_LINE);
    DebugPrint(STR_FREE_FILE, CardFindFreeBlock(&MEMORY_CARD));
  }
  CardClose(&MEMORY_CARD);
}
#pragma pop
