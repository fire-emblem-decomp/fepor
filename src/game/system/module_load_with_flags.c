#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/file_cache.h"
#include "game/system/module_header.h"
#include "game/system/pack_file.h"
#pragma use_lmw_stmw on

static inline u8 has_signature(Hdr80375060 *HEADER, Key80375060 *SIGNATURE) {
  s32 i;

  for (i = 0; i < 7; i++) {
    if (HEADER->KEY.k[i] != SIGNATURE->k[i]) {
      return 0;
    }
  }
  return 1;
}

static inline Hdr80375060 *find_header(Hdr80375060 *MODULE) {
  Key80375060 *SIGNATURE = lbl_80375060;
  void *HEADER = MODULE;
  if (has_signature((Hdr80375060 *)HEADER, SIGNATURE)) {
    return (Hdr80375060 *)HEADER;
  }
  HEADER = (u8 *)MODULE - sizeof(*MODULE);
  if (has_signature((Hdr80375060 *)HEADER, SIGNATURE)) {
    return (Hdr80375060 *)HEADER;
  }
  return NULL;
}

// makes a symbol known by its name. looking for it among the relocations changes nothing
static inline void add_symbol(void *VALUE, char *NAME, ModSym80375060 *SYMBOL, PORT_BE32(u32) *RELOCATION, u32 RELOCATIONS) {
  u32 i;
  for (i = 0; i < RELOCATIONS; i++) {
    if (PORT_RD32(u32, SYMBOL->OFF) == PORT_RD32(u32, *RELOCATION)) {
      break;
    }
    RELOCATION++;
  }
  IdentAdd(NAME, VALUE);
}

#pragma push
#pragma opt_common_subs off
// loads a module and returns its body. the first time its pointers get their addresses and its symbols go into the table of names
void *ModuleLoadWithFlags(char *PATH, s32 FLAGS) {
  u8 *BODY;
  PORT_BE32(u32) *RELOCATIONS;
  char *NAMES;
  ModSym80375060 *SYMBOL;
  Hdr80375060 *HEADER;
  u32 i;
  s32 k;
  Key80375060 *SIGNATURE;

  HEADER = CacheLoadWithFlags(PATH, FLAGS | 1);
#ifndef __MWERKS__
  // the cache has registered the pack's members and their offsets already
  if (port_pack_is_archive(HEADER)) {
    CacheMarkUnpacked(PATH);
    return (u8 *)HEADER + sizeof(*HEADER);
  }
#endif
  SIGNATURE = lbl_80375060;
  BODY = (u8 *)HEADER + sizeof(*HEADER);
  RELOCATIONS = (PORT_BE32(u32) *)(BODY + (PORT_RD32(u32, HEADER->SIZE) & ~3));
  SYMBOL = (ModSym80375060 *)(RELOCATIONS + PORT_RD32(u32, HEADER->NREL));
  NAMES = (char *)((SYMBOL + PORT_RD32(u32, HEADER->NSYM)) + PORT_RD32(u32, HEADER->N10));
  // the signature marks a module whose pointers are done
  if (!has_signature(HEADER, SIGNATURE)) {
    for (k = 0; k < 7; k++) {
      HEADER->KEY.k[k] = SIGNATURE->k[k];
      SIGNATURE = lbl_80375060;
    }
    {
      PORT_BE32(u32) *RELOCATION = RELOCATIONS;
      for (i = 0; i < PORT_RD32(u32, HEADER->NREL); RELOCATION++, i++) {
        u32 OFFSET = PORT_RD32(u32, *RELOCATION) & ~3;
#ifdef __MWERKS__
        *(u32 *)(BODY + OFFSET) += (u32)BODY;
#else
        // the body stays big-endian, so the slot gets the body's game address added as a big-endian word
        port_put_be32(BODY + OFFSET, port_get_be32(BODY + OFFSET) + port_addr32(BODY));
#endif
      }
    }
  }
  if (!HEADER->LINKED) {
    HEADER->LINKED = 1;
    for (i = 0; i < PORT_RD32(u32, HEADER->NSYM); i++) {
      add_symbol(BODY + (PORT_RD32(u32, SYMBOL->OFF) & ~3), NAMES + PORT_RD32(u32, SYMBOL->NAME), SYMBOL, RELOCATIONS,
        PORT_RD32(u32, HEADER->NREL));
      SYMBOL++;
    }
  }
  CacheMarkUnpacked(PATH);
  return (u8 *)find_header(HEADER) + sizeof(*HEADER);
}
#pragma pop
