#include "m2c/m2c_prelude.h"
#include "game/proto/popup.h"
#include "game/proto/item_functions.h"
void *MapObjectFind(void *LIST, s32 X, s32 Y, s32 TYPE);
void *MapShooterWeapon(void *EVENT);
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/map/map_objects_list.h"
#include "game/item/item_slot.h"

static inline u8 tile_x(Unit802BB9C4 *UNIT) { return UNIT->UX; }
static inline u8 tile_y(Unit802BB9C4 *UNIT) { return UNIT->UY; }

// the plate with the name of the ballista or onager the unit stands at
void ShooterPlateOpen(void) {
  void *SHOOTER = MapObjectFind(&MAP_OBJECTS, tile_x(lbl_802F99A8.UNIT), tile_y(lbl_802F99A8.UNIT), MAP_EVENT_SHOOTER);
  CommandPlateOpen(ItemSlotGetName((ItemSlot *)MapShooterWeapon(SHOOTER)));
}
