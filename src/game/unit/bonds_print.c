#include "m2c/m2c_prelude.h"
#include "game/system/database_tables.h"
#include "game/proto/debug_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/unit_functions.h"

extern char lbl_80286350[];
#define STR_BOND 0x8 // "%-8s  %-8s  %d  %d\n"

static inline char *name_of(uptr PERSON) {
  return MessageGet(PersonGetName((void *)PERSON));
}

// prints the bonds, for the debug menu
void BondsPrint(void) {
  char *STRINGS;
  Ent803754B4 *BOND;

  STRINGS = lbl_80286350;
  for (BOND = lbl_803754B4; PORT_BPTR(void, BOND->id) != 0; BOND++) {
    DebugPrint(STRINGS + STR_BOND, name_of((uptr)PORT_BPTR(void, BOND->id)), name_of((uptr)PORT_BPTR(void, BOND->p)), BOND->type,
      BOND->n);
  }
}
