#include "m2c/m2c_prelude.h"
#pragma cplusplus on
#include "game/debug/texture_window.h"
#include "game/proto/debug_functions.h"
#ifdef __MWERKS__
#include "game/debug/vslots21.h"
#else
#include "game/widget/list_box_record.h"
#endif

// the buttons go to the window with the textures, and to its list too
#ifdef __MWERKS__
extern "C" {
struct Menu800D7AA0;

void TextureWinInput(void *OBJECT, u32 HELD, u32 PRESSED, u32 REPEAT) {
  ToolWinInput((struct Menu800D7AA0 *)OBJECT, HELD, PRESSED, REPEAT);
  ((VSlots21Pad *)((G80375C78 *)OBJECT)->LIST)->v20(HELD, PRESSED, REPEAT);
}
}
#else
extern "C" void TextureWinInput(void *OBJECT, u32 HELD, u32 PRESSED, u32 REPEAT) {
  static_cast<G80375C78 *>(static_cast<void *>(OBJECT))->v1(HELD, PRESSED, REPEAT);
}
#endif
