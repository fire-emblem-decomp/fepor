#include "m2c/m2c_prelude.h"

#ifdef __MWERKS__
#define NATIVE_STRINGS_80277528 lbl_80277528
#define STRING_AT_80277528(NATIVE, HOST) (NATIVE)
#else
PORT_C_BEGIN

#include "game/menu/menu_backdrop_strings.h"
PORT_C_END
#define STRING_AT_80277528(NATIVE, HOST) (HOST)
#endif
#include "game/proto/proc.h"

#include "game/menu/menu_backdrop_strings.h"

// whether the window with the terrain and the turn is there
s32 TerrainInfoIsOpen(void) {
  return ProcFindByName(STRING_AT_80277528(NATIVE_STRINGS_80277528 + 0x39, lbl_80277554 + 0xD)) != 0;
}
