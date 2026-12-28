#include "m2c/m2c_prelude.h"
#include "game/proto/event_runner.h"
#include "game/map/mind_record.h"
#include "game/unit/unit_record.h"
#include "game/map/target_list.h"

void KouhoListAdd(void *, s8, s8, s8, s8);

// lists a neighbour when an event of the chapter has a talk for the two
void TalkVisitUnit(void *COLLECTOR, Unit802BB9C4 *TARGET) {
  lbl_802F99A8.TARGET = TARGET;
  if ((u8)EventHasTalk()) {
    KouhoListAdd(&lbl_802F99C0, TARGET->X, TARGET->Y, *(s8 *)&TARGET->ID, 0);
  }
}
