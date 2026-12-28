#include "m2c/m2c_prelude.h"
#include "game/item/convoy_items.h"
#include "game/item/forge_records.h"
#include "game/proto/item_functions.h"
#include "game/proto/item.h"
#pragma force_active off

#ifdef __MWERKS__
void __construct_array(void *, void *, void *, u32, u32);
void __register_global_object(void *, void *, void *);
#else
#include "game/item/item_slot_runtime.h"

static void destroy_convoy(void *OBJECT) { ConvoyDestroy(OBJECT, -1); }
static void construct_forge_record(void *OBJECT) { ForgeRecordConstruct((ForgeRecord *)OBJECT); }
#endif

// what the runtime notes to call the convoy's destructor
u8 lbl_8032A0A0[0xC];
ItemSlot CONVOY_ITEMS[CONVOY_SLOTS];
ForgeRecord FORGE_RECORDS_TABLE[FORGE_RECORDS];

// puts lbl_8032A0A0 in front of the two arrays, the linker leaves it out
void ConvoyStaticInit_pad(void) {
  lbl_8032A0A0[0] = 0;
}

static inline ForgeRecord *forge_record(int i) {
  return &FORGE_RECORDS_TABLE[i];
}

#pragma force_active on
// makes the convoy and the forge records before main runs
void ConvoyStaticInit(void) {
  int i;

#ifdef __MWERKS__
  __construct_array(CONVOY_ITEMS, ItemSlotConstruct, ItemSlotDestroy, sizeof(ItemSlot), CONVOY_SLOTS);
  __register_global_object(CONVOY_ITEMS, ConvoyDestroy, lbl_8032A0A0);
  __construct_array(FORGE_RECORDS_TABLE, ForgeRecordConstruct, 0, sizeof(ForgeRecord), FORGE_RECORDS);
#else
  port_rt_construct_array(CONVOY_ITEMS, port_construct_item_slot, port_destroy_item_slot, sizeof(ItemSlot), CONVOY_SLOTS);
  port_rt_register_global_object(CONVOY_ITEMS, destroy_convoy);
  port_rt_construct_array(FORGE_RECORDS_TABLE, construct_forge_record, NULL, sizeof(ForgeRecord), FORGE_RECORDS);
#endif
  for (i = 0; i < FORGE_RECORDS; i++) {
    forge_reset(forge_record(i));
  }
}

PORT_CTOR_ENTRY static void *const ConvoyStaticInit__ctor = (void *)ConvoyStaticInit;
