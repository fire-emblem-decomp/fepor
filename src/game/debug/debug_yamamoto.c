#include "m2c/m2c_prelude.h"
#include "game/debug/menu_options.h"
#include "game/proto/menu.h"
#ifdef __MWERKS__
#include "game/debug/debug_yamamoto_object.h"
#endif

// a row of the debug menu that opens a menu of its own (debug_yamamoto_set_up.c). both labels are in japanese

#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80277220(const char **P) {
  P[0] = "\216R\214\263";
  P[1] = "N/A";
  P[2] = "DefaultMenuItem";
  P[3] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[4] = "Face\203e\203X\203g";
}

/* tu file DebugYamamotoLabel */
#pragma push
#pragma force_active on
// the name of its programmer
u8 *DebugYamamotoLabel(void) {
  return ((u8 *)"\216R\214\263");
}
#pragma pop

/* tu file DebugYamamotoPick */
#pragma push
#pragma force_active on
struct Item80296568;
s32 DebugYamamotoPick(struct Item80296568 *SELF, Proc802B0BB8 *MENU) {
#ifdef __MWERKS__
  OPEN_OPTION_MENU(lbl_80375A6C, MENU);
#else
  port_open_face_menu(MENU);
#endif
  return 0;
}
#pragma pop

/* tu file DebugFaceTestLabel */
#pragma push
#pragma force_active on
// "face test"
char *DebugFaceTestLabel(void) {
  return "Face\203e\203X\203g";
}
#pragma pop
