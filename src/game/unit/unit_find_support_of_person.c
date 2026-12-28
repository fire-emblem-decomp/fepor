#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

// the list pointer is read through a volatile lvalue each time
#define SUPPORTS_V(P) PORT_VPTR(Unit802BB9C4SupportTable, (*(PortSlot_Unit802BB9C4SupportTable volatile *)&(P)->SUPPORTS))

static inline u8 partner_count(Unit802BB9C4SupportTable *TABLE) { return TABLE == NULL ? 0 : (u8)PORT_RD32(u32, TABLE->COUNT); }

// the row of a person in a unit's support table, -1 when they can't support
s8 UnitFindSupportOfPerson(Unit802BB9C4 *UNIT, uptr PARTNER) {
  Unit802BB9C4Person *PERSON = UNIT->PERSON;
  s32 i;
  for (i = 0; i < partner_count(SUPPORTS_V(PERSON)); i++) {
    if (PORT_GADDR(uptr, PORT_RD32(u32, SUPPORTS_V(PERSON)->E[i].ID)) == PARTNER) {
      return i;
    }
  }
  return -1;
}
