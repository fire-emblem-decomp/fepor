#include "m2c/m2c_prelude.h"
#include "game/event/event_ids.h"
#include "game/script/vm_record.h"
#include "game/map/game_state.h"
#include "game/unit/unit_record.h"
#include "game/proto/script_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/event_functions_apart.h"
#include "game/unit/unit_ids.h"
#include "game/proto/unit_get_talk_partners.h"

#pragma use_lmw_stmw on

// the unit screen has room for this many (TALKS_TO)
#define TALKS_SHOWN 4

static inline char *event_string(const VmFunc *EVENT, s32 INDEX) {
  return PORT_GADDR(char *, PORT_PTR(VmMod, EVENT->mod)->STRINGS + (u16)EVENT->ARG[INDEX]);
}

// the units on the map that a unit can still talk to in this chapter
s32 UnitGetTalkPartners(const Unit802BB9C4 *UNIT, Unit802BB9C4 *RESULT[4]) {
  s32 COUNT = 0;
  VmFunc *EVENT;

  for (EVENT = VmNextFunction(NULL); EVENT != NULL; EVENT = VmNextFunction(EVENT)) {
    Unit802BB9C4Person *FIRST;
    Unit802BB9C4Person *SECOND;
    Unit802BB9C4Person *PARTNER;
    Unit802BB9C4 *OTHER;

    if (EVENT->SKIND != EVENT_TALK) continue;
    if (EventFlagGet(&lbl_8033A708.EVENT_FLAGS, event_string(EVENT, 3))) continue;
    FIRST = PersonGetByPID(event_string(EVENT, 0));
    SECOND = PersonGetByPID(event_string(EVENT, 1));
    if (UNIT->PERSON == FIRST) {
      PARTNER = SECOND;
    } else if (EVENT->ARG[2] != 0 && UNIT->PERSON == SECOND) {
      PARTNER = FIRST;
    } else {
      continue;
    }
    OTHER = UnitGetByPerson(PARTNER);
    if (OTHER == NULL) continue;
    if (OTHER->PERSON == NULL) continue;
    if (OTHER->FLAGS & (UNIT_OFF_MAP | UNIT_IN_FOG)) continue;
    RESULT[COUNT++] = OTHER;
    if (COUNT == TALKS_SHOWN) break;
  }
  return COUNT;
}
