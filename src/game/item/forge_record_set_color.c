#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/proto/item_functions.h"

static inline void set_color(GXColor *TO, const GXColor *FROM) {
  TO->r = FROM->r;
  TO->g = FROM->g;
  TO->b = FROM->b;
  TO->a = FROM->a;
}

// this and the four setters below return what the slot keeps in FORGED
s32 ForgeRecordSetColor(ForgeRecord *RECORDS, s32 NUMBER, const GXColor *COLOR) {
  set_color(&(RECORDS + NUMBER - 1)->COLOR, COLOR);
  return forge_number_after_change(RECORDS, NUMBER);
}
