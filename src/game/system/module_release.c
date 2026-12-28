#include "m2c/m2c_prelude.h"
#include "game/proto/module_release.h"
#include "game/proto/file_cache.h"
#include "game/system/module_header.h"
#include "game/system/pack_file.h"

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
#ifndef __MWERKS__
  if (port_pack_is_archive(MODULE)) return MODULE;
#endif
  if (has_signature(SIGNATURE, MODULE)) return MODULE;
  // rule: bytes a prefixed module places its header immediately before the payload
  MODULE = (Hdr80375060 *)((u8 *)MODULE - sizeof(*MODULE));
#ifndef __MWERKS__
  if (port_pack_is_archive(MODULE)) return MODULE;
#endif
  if (has_signature(SIGNATURE, MODULE)) return MODULE;
  return NULL;
}

// gives up a module that ModuleLoadWithFlags loaded
void ModuleRelease(Hdr80375060 *MODULE) {
  CacheRelease(find_header(MODULE));
}
