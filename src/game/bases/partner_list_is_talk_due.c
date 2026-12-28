#include "m2c/m2c_prelude.h"
#include "game/unit/unit_ids.h"
#include "game/proto/unit_functions.h"

#pragma cplusplus on
#include "game/bases/support_partner_window.h"

static inline s32 talk_is_due(V8029F83C *WINDOW, Unit802BB9C4 *PARTNER) {
  Unit802BB9C4 *UNIT = WINDOW->UNIT;
  s8 INDEX;

  if (PORT_ADDR32(PORT_PTR(Unit802BB9C4SupportTable, PARTNER->PERSON->SUPPORTS)) == 0) {
    return 0;
  }
  INDEX = UnitFindSupportOfUnit(UNIT, PARTNER);
  if (INDEX < 0) {
    return 0;
  }
  return UnitSupportTalkIsDue(UNIT, INDEX);
}

// whether the unit of the window has a support talk due with a partner who is in the army
extern "C" s32 PartnerListIsTalkDue(V8029F83C *WINDOW, Unit802BB9C4 *PARTNER) {
  s32 DUE;

  if (PARTNER == NULL) {
    return 0;
  }
  DUE = 0;
  switch (PARTNER->GROUP->FACTION) {
  case FACTION_PLAYER:
  case FACTION_ABSENT:
    DUE = talk_is_due(WINDOW, PARTNER);
    break;
  }
  return DUE;
}
