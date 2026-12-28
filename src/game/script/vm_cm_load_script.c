#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/file_cache.h"
#include "game/script/vm_record.h"
#include "game/script/vm_result.h"
#include "game/system/cache_flags.h"

// rule: bytes begin swap the unaligned little-endian module fields
static inline void swap32(u8 *WORD) {
  u8 BYTE0, BYTE1, BYTE2, BYTE3;
  BYTE2 = WORD[2];
  BYTE1 = WORD[1];
  BYTE0 = WORD[0];
  BYTE3 = WORD[3];
  WORD[0] = BYTE3;
  WORD[1] = BYTE2;
  WORD[2] = BYTE1;
  WORD[3] = BYTE0;
}

static inline void swap16(u8 *WORD) {
  u8 BYTE0 = WORD[0];
  u8 BYTE1 = WORD[1];
  WORD[0] = BYTE1;
  WORD[1] = BYTE0;
}

// rule: bytes end

static inline void add_to_list(VmMod *SCRIPT) {
  VmMod *LAST = lbl_80375430;
  lbl_80375448 = VM_OK;
  if (LAST == NULL) {
    lbl_80375430 = SCRIPT;
    return;
  }
  while (PORT_PTR(VmMod, LAST->next) != NULL) {
    LAST = PORT_PTR(VmMod, LAST->next);
  }
  PORT_SET(VmMod, LAST->next, SCRIPT);
}

// script call CmLoadScript: loads a .cmb file and makes its functions known by their names. one that is still in the cache has
// its pointers already
s32 vm_CmLoadScript(char *arg0) {
  u32 UNPACKED;
  VmMod *SCRIPT;

  UNPACKED = (CacheGetFlags(arg0) >> 14) & 1;
  SCRIPT = CacheLoad(arg0);
#ifdef __MWERKS__
  if (UNPACKED == 0) {
    // the header words are little-endian on disc, which a little-endian host already reads
    swap32((u8 *)&SCRIPT->f18);
    swap32((u8 *)&SCRIPT->next);
    swap16((u8 *)&SCRIPT->GLOBALS);
    swap32((u8 *)&SCRIPT->STRINGS);
    swap32((u8 *)&SCRIPT->funcs);
  }
#endif
  add_to_list(SCRIPT);
  VmLinkScript(SCRIPT, UNPACKED);
  CacheAddFlags(arg0, CACHE_UNPACKED);
  return 1;
}
