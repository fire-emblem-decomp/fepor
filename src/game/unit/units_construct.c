#include "m2c/m2c_prelude.h"
#include "game/system/destructor_chain.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"

#ifdef __MWERKS__
void __construct_array(void *, void *, void *, u32, u32);
void __register_global_object(void *, void *, void *);
#else
#include "m2c/port_runtime.h"

static void construct_one(void *OBJECT) { UnitConstruct(OBJECT); }
static void destroy_one(void *OBJECT) { UnitDestroy(OBJECT, -1); }
static void destroy_units(void *UNUSED) { (void)UNUSED; UnitsDestroy(); }
#endif

// makes the 159 unit records before main runs
// makes the 159 unit records before main runs
// makes the 159 unit records before main runs
void UnitsConstruct(void) {
#ifdef __MWERKS__
  __construct_array(lbl_802BB9C4, UnitConstruct, UnitDestroy, 0x280, 0x9F);
  __register_global_object(0, UnitsDestroy, &lbl_802BB9B8);
#else
  port_rt_construct_array(lbl_802BB9C4, construct_one, destroy_one, sizeof(lbl_802BB9C4[0]), 0x9F);
  port_rt_register_global_object(NULL, destroy_units);
#endif
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const UnitsConstruct__ctor = (void *)UnitsConstruct;
