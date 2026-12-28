#include "m2c/m2c_prelude.h"
#include "game/debug/debug_symbols.h"
#pragma use_lmw_stmw on

// the first symbol of a sorted range that IS_BEFORE doesn't hold for, by halves
DebugSymbol802FA878 *DebugSymbolLowerBound(DebugSymbol802FA878 *FIRST, DebugSymbol802FA878 *LAST, s32 *ADDRESS, u8 (*IS_BEFORE)(DebugSymbol802FA878 *, s32)) {
  s32 COUNT;
  DebugSymbol802FA878 *MIDDLE;
  s32 HALF;

  COUNT = LAST - FIRST;
  while (COUNT > 0) {
    HALF = COUNT / 2;
    MIDDLE = FIRST + HALF;
    if (IS_BEFORE(MIDDLE, *ADDRESS)) {
      FIRST = MIDDLE + 1;
      COUNT -= HALF + 1;
    } else {
      COUNT = HALF;
    }
  }
  return FIRST;
}
