#include "m2c/m2c_prelude.h"
#include "game/unit/unit_ids.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_motion.h"
#include "game/battle/battle_record.h"
void *BattleGetFallen(void *BATTLE);

#include "game/proto/unit_breakup.h"

// when a unit falls that carries another one, that one lands on the nearest free tile. returns 0 when nobody was carried
s32 BattleDropPassenger(Proc802B0BB8 *PARENT) {
  Battle8033AEACSide *FALLEN;
  Unit802BB9C4 *CARRIER;
  Unit802BB9C4 *PASSENGER;
  s8 X;
  s8 Y;

  FALLEN = (Battle8033AEACSide *)BattleGetFallen(&lbl_8033AEAC);
  if (FALLEN == NULL) {
    return 0;
  }
  if (!(FALLEN->unit.FLAGS & UNIT_CARRIES)) {
    return 0;
  }
  CARRIER = FALLEN->original;
  UnitFindTileForPassenger(CARRIER, &X, &Y);
  PASSENGER = CARRIER->LINK;
  MuThrowOpen(PASSENGER, PASSENGER->X, PASSENGER->Y, X, Y, PARENT);
  UnitBreakup(CARRIER, X, Y);
  return 1;
}
