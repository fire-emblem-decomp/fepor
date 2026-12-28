#include "m2c/m2c_prelude.h"
#include "game/debug/debug_page_strings.h"

// the name of the debug menu, "Murakami"
u8 *DebugMurakamiLabel(void) {
  return (u8 *)(lbl_8027F678 + 0x69);
}
