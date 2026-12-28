#include "m2c/m2c_prelude.h"
#include "game/proto/memory_card.h"
#include "game/save/card_manager.h"

// opens the memory card
void DebugCardOpen(sptr PARENT) {
  CardOpen(&MEMORY_CARD, (void *)PARENT, 0);
}
