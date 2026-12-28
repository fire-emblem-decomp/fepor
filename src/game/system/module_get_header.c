#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/system/module_header.h"

static inline u8 has_signature(Hdr80375060 *HEADER) {
  s32 i;

  for (i = 0; i < 7; i++) {
    if (HEADER->KEY.k[i] != lbl_80375060->k[i]) {
      return 0;
    }
  }
  return 1;
}

// the header of a module, which stands in front of its body. MODULE may be the header already
Hdr80375060 *ModuleGetHeader(Hdr80375060 *MODULE) {
  if (has_signature(MODULE)) {
    return MODULE;
  }
  {
    Hdr80375060 *HEADER = MODULE - 1;
    if (has_signature(HEADER)) {
      return HEADER;
    }
  }
  return NULL;
}
