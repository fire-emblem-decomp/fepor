#include "m2c/m2c_prelude.h"
#include "game/debug/cm_demo_strings.h"
#include "game/proto/script_functions.h"
#ifdef __MWERKS__
void MapViewHold(void);
#else
PORT_C_BEGIN
void MapViewHold(sptr ARG0);
PORT_C_END
#endif

// runs the main function of scripts/demo.cmb
void CmDemoInit(void) {
#ifdef __MWERKS__
  MapViewHold();
#else
  MapViewHold(0);
#endif
  vm_CmLoadScript(STR_DEMO_SCRIPT);
  VmFindFunction(STR_DEMO_MAIN);
  VmCallFound();
}
