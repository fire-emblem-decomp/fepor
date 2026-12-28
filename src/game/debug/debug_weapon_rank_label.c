#include "m2c/m2c_prelude.h"
#include "game/menu/menu_item_work.h"
#include "game/proto/item_kind_get_english_name.h"

struct Item8029447C;
// the rows of "Weapon Level", one for each kind of weapon
char *DebugWeaponRankLabel(struct Item8029447C *SELF, MenuItemProc *ITEM) {
  return ItemKindGetEnglishName(ITEM->W.SOURCE_INDEX, 0);
}
