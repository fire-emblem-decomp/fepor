#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

typedef struct {
  PORT_BE32(s32) A;
  PORT_BE32(s32) B;
} UNK_PAIR;
PORT_DISC_CHECK(sizeof(UNK_PAIR) == 8)

// the unit record of a support partner, NULL when it isn't in the army
void *UnitGetSupportPartnerUnit(void *RECORD, s32 PARTNER) {
  UNK_PAIR *PAIRS = (UNK_PAIR *)PORT_PTR(Unit802BB9C4SupportTable, ((Unit802BB9C4 *)RECORD)->PERSON->SUPPORTS);
  return UnitGetByPerson(PORT_GADDR(Unit802BB9C4Person *, PORT_RD32(s32, PAIRS[PARTNER + 1].A)));
}
