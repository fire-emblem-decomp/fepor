#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"

// whether a function begins at an address or before it, for DebugSymbolLowerBound
s32 DebugSymbolIsBefore(u32 *SYMBOL, u32 ADDRESS) {
  return *SYMBOL <= ADDRESS;
}
