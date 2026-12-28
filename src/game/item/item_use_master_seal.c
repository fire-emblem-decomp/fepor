#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/map/mind_record.h"
#include "game/battle/battle_record.h"
#include "game/system/game_scenes.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/class_change.h"

// uses a master seal, on the map or in the base, which then opens the outfit again
s32 ItemUseMasterSeal(Proc802B0BB8 *PARENT) {
  UnitSpendItemUse(lbl_802F99A8.UNIT, lbl_802F99A8.SSLOT);
  lbl_8033AEAC.flags |= BATTLE_CLASS_CHANGE;
  if (GameGetNextScene() == SCENE_MAP) {
    ClassChangeOpen(lbl_802F99A8.UNIT, PARENT);
  } else {
    ClassChangeOpenAtOutfit(lbl_802F99A8.UNIT, PARENT);
  }
  return 0;
}
