#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/system/module_header.h"
#pragma opt_propagation off

static inline u8 has_signature(s8 *KEY, Key80375060 *SIGNATURE) {
  s32 i;
  for (i = 0; i < 7; i++) {
    if (KEY[i] != SIGNATURE->k[i]) {
      return 0;
    }
  }
  return 1;
}

// MODULE is the header or the body behind it
static inline Hdr80375060 *find_header(Hdr80375060 *MODULE) {
  Key80375060 *SIGNATURE = lbl_80375060;
  if (has_signature(MODULE->KEY.k, SIGNATURE)) {
    return MODULE;
  }
  // rule: bytes the module prefix is one header wide
  MODULE = (Hdr80375060 *)((u8 *)MODULE - sizeof(*MODULE));
  if (has_signature(MODULE->KEY.k, SIGNATURE)) {
    return MODULE;
  }
  return NULL;
}

// how many symbols a module has
s32 ModuleCountSymbols(Hdr80375060 *MODULE) {
  return PORT_RD32(s32, find_header(MODULE)->SNSYM);
}
