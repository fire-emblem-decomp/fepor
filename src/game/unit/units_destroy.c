#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

#ifdef __MWERKS__
void __destroy_arr(void *ARR, void *DTOR, u32 SIZE, u32 COUNT);
#else
#include "m2c/port_runtime.h"

static void destroy_one(void *OBJECT) { UnitDestroy(OBJECT, -1); }
#endif

// the end of the unit records, when the program ends
// the end of the unit records, when the program ends
// the end of the unit records, when the program ends
void UnitsDestroy(void) {
#ifdef __MWERKS__
  __destroy_arr(lbl_802BB9C4, UnitDestroy, 0x280, 0x9f);
#else
  port_rt_destroy_arr(lbl_802BB9C4, destroy_one, sizeof(lbl_802BB9C4[0]), 0x9F);
#endif
}
