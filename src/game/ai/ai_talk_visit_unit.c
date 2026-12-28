#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/map/target_list.h"
#include "game/proto/ai_functions.h"
#include "game/proto/kouho_selector.h"

#include "game/proto/event_runner.h"

// lists a unit when an event has a talk for the two
void AiTalkVisitUnit(void *COLLECTOR, Unit802BB9C4 *UNIT) {
  lbl_802F99A8.TARGET = UNIT;
  if ((u8)EventHasTalk()) {
    KouhoListAdd(&lbl_802F99C0, UNIT->UX, UNIT->UY, UNIT->ID, 0);
  }
}
