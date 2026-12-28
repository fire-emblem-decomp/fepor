#include "m2c/m2c_prelude.h"
#include "game/proto/event_runner.h"
#include "game/proto/event_get_tile_item.h"
#include "game/map/target_list.h"
#include "game/item/item_record.h"
#include "game/map/mind_ids.h"
typedef struct KeyCollector {
  u8 VT[4];
  void *UNIT;
  u8 OPENS;
} KeyCollector;

void KouhoListAdd(void *arg0, s8 arg1, s8 arg2, s32 arg3, s32 arg4);
ItemRec *ItemGetByIID(void *arg0);
u8 UnitGetWeaponCount(void *arg0);
u8 UnitGetItemCount(void *arg0);

// 1 when the item in a chest fits into the unit's bag
static inline u8 has_room_for_chest(void *UNIT, s8 X, s8 Y) {
  u8 FITS;
  void *IID = EventGetTileItem((s8)X, (s8)Y);
  ItemRec *ITEM;
  if (IID == NULL) {
    FITS = 0;
  } else {
    FITS = 1;
    ITEM = ItemGetByIID(IID);
    if (ITEM->flags & (ITEM_WEAPON | ITEM_STAFF)) {
      if (UnitGetWeaponCount(UNIT) >= 4) {
        FITS = 0;
      }
    } else if (ITEM->flags & (ITEM_TOOL | ITEM_ACCESSORY)) {
      if (UnitGetItemCount(UNIT) >= 4) {
        FITS = 0;
      }
    }
  }
  return FITS;
}

// lists a door and a chest the unit can open, a chest only when there is room for what is in it
void AiLockVisitTile(KeyCollector *COLLECTOR, s8 X, s8 Y) {
  if ((COLLECTOR->OPENS & OPENS_DOORS) && EventHasPoke(MIND_OPEN_DOOR, X, Y)) {
    KouhoListAdd(&lbl_802F99C0, X, Y, 0, MIND_OPEN_DOOR);
  }
  if ((COLLECTOR->OPENS & OPENS_CHESTS) && EventHasPoke(MIND_OPEN_CHEST, X, Y)) {
    if (has_room_for_chest(COLLECTOR->UNIT, X, Y)) {
      KouhoListAdd(&lbl_802F99C0, X, Y, 0, MIND_OPEN_CHEST);
    }
  }
}
