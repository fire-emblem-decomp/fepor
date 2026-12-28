#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/battle/fighter_side_view.h"
#include "game/battle/battle_record.h"

// the slot with the weapon or staff a fighter of the battle scene holds, NULL without one
void **FighterGetHeldItem(Inner80099B14 **FIGHTER) {
  Battle8033AEACSide *SIDE = (Battle8033AEACSide *)*FIGHTER;
  void **ITEM;
  if (SIDE == NULL) {
    return NULL;
  }
  ITEM = (void **)&SIDE->HELD.ITEM;
  if (*ITEM == NULL) {
    return NULL;
  }
  return ITEM;
}
