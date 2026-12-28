#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/debug/debug_menu_strings.h"
#include "game/proto/debug_functions.h"
#include "game/proto/card_jobs.h"
#include "game/save/card_manager.h"
#include "game/proto/memory_card.h"

// the suspend save of the debug menu. the scripts of all these commands open the card first (DebugCardOpen) and close it at the end
void DebugCardSuspend(Proc802B0BB8 *PARENT) {
  if (vm_MCResult() != 0) {
    DebugPrint(STR_OPEN_FAILED);
    return;
  }
  CardWriteSuspend(&MEMORY_CARD, (sptr)PARENT);
}
