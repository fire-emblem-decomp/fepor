#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/unit/unit_record.h"
#pragma use_lmw_stmw on
#include "game/unit/reliance_table.h"

// turns the partner names of the support data into person records and gives each person a pointer to its table
void SupportsLoad(Hdr_8003B9E4 *DATA, s32 COUNT) {
  s32 j;
  Hdr_8003B9E4 *ENTRY;
  Hdr_8003B9E4 *TABLE;
  s32 i;
  TABLE = DATA;
  for (i = 0; i < COUNT; i++) {
    ENTRY = TABLE;
    for (j = 0; j < PORT_RD32(s32, TABLE->n); j++) {
      if (PORT_BPTR(void, ENTRY->e[0].p)) {
        PORT_BSET(void, ENTRY->e[0].p, PersonGetByPID(PORT_BPTR(void, ENTRY->e[0].p)));
      }
      // rule: bytes advance through the packed support entries
      ENTRY = (Hdr_8003B9E4 *)((u8 *)ENTRY + sizeof(Ent_8003B9E4));
    }
    PORT_SET(Unit802BB9C4SupportTable, PersonGetByPID(PORT_BPTR(void, TABLE->a))->SUPPORTS, (Unit802BB9C4SupportTable *)TABLE);
    TABLE = (Hdr_8003B9E4 *)((u8 *)TABLE + PORT_RD32(s32, TABLE->n) * sizeof(Ent_8003B9E4) + PORT_OFFSET(Hdr_8003B9E4, e));
  }
}
