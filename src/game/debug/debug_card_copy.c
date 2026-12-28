#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/debug/debug_menu_strings.h"
#include "game/proto/memory_card.h"
#include "game/proto/debug_functions.h"
#include "game/proto/card_jobs.h"
#include "game/map/game_state.h"
#include "game/save/card_manager.h"

// copies a file of the card. the column and the row of the cursor on the map say which one and where to, both modulo 5
void DebugCardCopy(Proc802B0BB8 *PARENT) {
  if (vm_MCResult() != 0) {
    DebugPrint(STR_OPEN_FAILED);
    return;
  }
  CardCopyFile(&MEMORY_CARD, (s8)((s8)(s32)lbl_8033A708.GRID_X % 5), (s8)((s8)(s32)lbl_8033A708.GRID_Y % 5), (sptr)PARENT);
}
