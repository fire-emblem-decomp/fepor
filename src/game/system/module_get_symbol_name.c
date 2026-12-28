#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/system/module_header.h"

static inline u8 has_signature(Key80375060 *SIGNATURE, Hdr80375060 *HEADER) {
  u32 i;
  for (i = 0; i < 7; i++) {
    if (HEADER->KEY.k[i] != SIGNATURE->k[i]) return 0;
  }
  return 1;
}

// MODULE is the header or the body behind it
static inline Hdr80375060 *find_header(Hdr80375060 *MODULE) {
  Key80375060 *SIGNATURE = lbl_80375060;
  if (has_signature(SIGNATURE, MODULE)) return MODULE;
  // rule: bytes the module prefix is one header wide
  MODULE = (Hdr80375060 *)((u8 *)MODULE - sizeof(*MODULE));
  if (has_signature(SIGNATURE, MODULE)) return MODULE;
  return NULL;
}

#pragma push
#pragma opt_dead_assignments off
// the name of the symbol with the number INDEX of a module
u8 *ModuleGetSymbolName(Hdr80375060 *MODULE, s32 INDEX) {
  Hdr80375060 *HEADER = find_header(MODULE);
  ModSym80375060 *SYMBOL;
  u32 i;
  u8 *RELOCATION;
  u32 RELOCATIONS;
  u8 *NAME;
  u8 *SYMBOLS;
  u32 OFFSET;
  s32 COUNT32;
  s64 SYMBOL_COUNT;
  RELOCATIONS = PORT_RD32(u32, HEADER->NREL);
  // the relocations follow the body, then both lists of symbols and the names
  RELOCATION = (u8 *)HEADER + (PORT_RD32(u32, HEADER->SIZE) & ~3);
  RELOCATION += 32;
  SYMBOLS = RELOCATION + RELOCATIONS * 4u;
  SYMBOL = (ModSym80375060 *)(SYMBOLS + (u32)INDEX * 8u);
  COUNT32 = PORT_RD32(s32, HEADER->SNSYM);
  SYMBOL_COUNT = COUNT32;
  OFFSET = (u32)(SYMBOL_COUNT * 8);
  OFFSET += (PORT_RD32(u32, HEADER->N10) * 8u);
  OFFSET += PORT_RD32(u32, SYMBOL->NAME);
  NAME = SYMBOLS + OFFSET;
  // whether the symbol is a pointer makes no difference
  for (i = 0; i < RELOCATIONS; i++) {
    if (PORT_RD32(u32, SYMBOL->OFF) == PORT_GET_BE32(RELOCATION)) {
      return NAME;
    }
    RELOCATION += 4;
  }
  return NAME;
}
#pragma pop
