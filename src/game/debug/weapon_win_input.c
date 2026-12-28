#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/debug/weapon_window.h"
#include "game/proto/debug_functions.h"
#ifdef __MWERKS__
#include "game/debug/vslots21.h"
#else
#include "game/widget/list_box_record.h"
#endif

// the buttons go to the window with the weapons, and to its list too
#ifdef __MWERKS__
extern "C" {
struct Menu800D7AA0;

void WeaponWinInput(void *OBJECT, u32 HELD, u32 PRESSED, u32 REPEAT) {
  ToolWinInput((struct Menu800D7AA0 *)OBJECT, HELD, PRESSED, REPEAT);
  ((VSlots21Pad *)((G80375C70 *)OBJECT)->LIST)->v20(HELD, PRESSED, REPEAT);
}
}
#else
void MenuList800D7E98::v1(u32 HELD, u32 PRESSED, u32 REPEAT) {
  Menu800D7AA0::v1(HELD, PRESSED, REPEAT);
  LIST->v20(HELD, PRESSED, REPEAT);
}

extern "C" void WeaponWinInput(void *OBJECT, u32 HELD, u32 PRESSED, u32 REPEAT) {
  static_cast<G80375C70 *>(static_cast<void *>(OBJECT))->v1(HELD, PRESSED, REPEAT);
}
#endif
