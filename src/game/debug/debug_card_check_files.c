#include "m2c/m2c_prelude.h"
#include "game/proto/memory_card.h"
#include "game/save/card_manager.h"

// checks that all files are on the card
void DebugCardCheckFiles(sptr PARENT) {
  CardExist(&MEMORY_CARD, (void *)PARENT);
}
