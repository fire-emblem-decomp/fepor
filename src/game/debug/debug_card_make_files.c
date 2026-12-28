#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/memory_card.h"
#include "game/save/card_manager.h"

// makes all files on the card
void DebugCardMakeFiles(Proc802B0BB8 *PARENT) {
  CardCreate(&MEMORY_CARD, (sptr)PARENT);
}
