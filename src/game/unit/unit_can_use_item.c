#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/proto/system_functions.h"
#include "game/item/item_effect.h"
#include "game/system/game_scenes.h"
#include "game/proto/unit_can_use_item.h"

// 1 when a unit can use an item now. some items only work on the map and some only in the base, FLAGS says which
s32 UnitCanUseItem(sptr UNIT, void *ITEM) {
  u8 ON_MAP;
  u8 IN_BASE;
  const BattleAction80299298 *EFFECT;
  const BattleAction80299298 *BASE_EFFECT;

  if (GameGetNextScene() == SCENE_MAP) {
    EFFECT = ItemGetEffect((char **)ITEM);
    if (EFFECT == NULL) {
      ON_MAP = 0;
    } else if (EFFECT->QUERY == NULL) {
      ON_MAP = 0;
    } else {
      ON_MAP = EFFECT->FLAGS[0];
    }
    if (ON_MAP == 0) {
      return 0;
    }
    return ItemIsUseful((void *)UNIT, (char **)ITEM);
  }
  BASE_EFFECT = ItemGetEffect((char **)ITEM);
  if (BASE_EFFECT == NULL) {
    IN_BASE = 0;
  } else if (BASE_EFFECT->QUERY == NULL) {
    IN_BASE = 0;
  } else {
    IN_BASE = BASE_EFFECT->FLAGS[1];
  }
  if (IN_BASE == 0) {
    return 0;
  }
  return ItemIsUseful((void *)UNIT, (char **)ITEM);
}
