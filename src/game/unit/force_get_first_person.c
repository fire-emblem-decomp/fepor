#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"

// the person of the first unit in a list
u8 *ForceGetFirstPerson(s32 FACTION) {
  if (lbl_802D4744[FACTION].first != NULL) {
    return (u8 *)UnitGetLeader(lbl_802D4744[FACTION].first);
  }
  return 0;
}
