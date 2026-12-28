#include "m2c/m2c_prelude.h"
#include "game/item/item_slot.h"
#ifdef __MWERKS__
void DrawItem(ItemSlot *SLOT, s32 CAN_PICK, s16 X, s16 Y);
#else
#include "game/proto/item_draw.h"
#endif

// draws an item of the bag, grey when it can't be picked
void BagDrawItem(void *BAG, s32 X, s32 Y, s32 Z, ItemSlot *SLOT, s32 CAN_PICK) {
  DrawItem(SLOT, CAN_PICK, (s16)X, (s16)Y);
}
