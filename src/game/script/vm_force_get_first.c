#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_record.h"

#ifdef __MWERKS__
typedef struct {
  u8 PAD[0x198];
  u8 VAL;
} Inner800BDC24;
#endif

// script call ForceGetFirst: the first unit of a faction
u8 vm_ForceGetFirst(s32 FACTION) {
  // the unit record is larger on the host, so native offset 0x198 is the typed field
  const Unit802BB9C4 *UNIT = (const Unit802BB9C4 *)lbl_802D4744[FACTION].first;
  if (UNIT == NULL) {
    return 0;
  }
  return UNIT->ID;
}
