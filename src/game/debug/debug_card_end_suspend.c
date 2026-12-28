#include "m2c/m2c_prelude.h"
#include "game/proto/memory_card.h"
#include "game/save/card_manager.h"

void DebugCardEndSuspend(void) {
  CardClose(&MEMORY_CARD);
}
