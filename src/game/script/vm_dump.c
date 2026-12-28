#include "m2c/m2c_prelude.h"

#ifdef __MWERKS__
#define STRING_AT_80270E20(N) (lbl_80270E20 + (N))
#else
PORT_C_BEGIN
extern char lbl_80270E33[];
PORT_C_END
#define STRING_AT_80270E20(N) (lbl_80270E33 + ((N) - 0x13))
#endif
#include "game/unit/unit_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/person_get_name.h"
#include "game/unit/unit_lists.h"

extern char lbl_80270E20[];

static inline void print_lists(UnitList802D4744 *LISTS) {
  Unit802BB9C4 *UNIT;
  s32 i;
  UnitList802D4744 *LIST;
  u8 ID;
  s8 X;
  s8 Y;
  s32 FLAGS;
  LIST = LISTS;
  for (i = 0; i < 8; i++, LIST++) {
    // "force:%d (%dunits)"
    DebugPrint(STRING_AT_80270E20(0x23), i, ForceGetCount(LIST));
    for (UNIT = LIST->first; UNIT != NULL; UNIT = UNIT->NEXT) {
      if (UNIT->KEY != 0) {
        FLAGS = UNIT->FLAGS;
        Y = UNIT->Y;
        X = UNIT->X;
        ID = UNIT->ID;
        // " %3d:(%2d,%2d):0x%08X %s"
        DebugPrint(STRING_AT_80270E20(0x3B), ID, X, Y, FLAGS, PersonGetName((void *)UNIT->KEY));
      } else {
        // the same with "Empty"
        DebugPrint(STRING_AT_80270E20(0x59), UNIT->ID, UNIT->X, UNIT->Y, UNIT->FLAGS);
      }
    }
  }
}

#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
// script call dump: prints every unit of every list
void vm_dump(void) {
  print_lists(lbl_802D4744);
}
