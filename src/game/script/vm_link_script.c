#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/ident_base.h"
#include "game/script/vm_record.h"
#include "game/script/vm_result.h"

// rule: bytes begin swap the unaligned little-endian module fields
static inline void swap32(void *DATA) {
  u8 *WORD = DATA;
  u8 BYTE0;
  u8 BYTE1;
  u8 BYTE2;
  BYTE2 = WORD[2];
  BYTE1 = WORD[1];
  BYTE0 = WORD[0];
  WORD[0] = WORD[3];
  WORD[1] = BYTE2;
  WORD[2] = BYTE1;
  WORD[3] = BYTE0;
}

static inline void swap16(void *DATA) {
  u8 *WORD = DATA;
  u8 BYTE0 = WORD[0];
  WORD[0] = WORD[1];
  WORD[1] = BYTE0;
}
// rule: bytes end

#ifdef __MWERKS__
static inline void add_names(VmMod *SCRIPT) {
  s32 INDEX;
  VmFunc *FUNCTION;
  for (INDEX = 0;; INDEX++) {
    FUNCTION = SCRIPT->funcs[INDEX];
    if (FUNCTION == NULL) {
      return;
    }
    if (FUNCTION->name != 0) {
      IdentAdd((const char *)FUNCTION->name, FUNCTION);
    }
  }
}

// makes a script from the disc usable: its offsets become addresses, its global variables get their place behind those of the
// other scripts, and its functions can be found by name. for one that went through this before only the names are missing
void VmLinkScript(VmMod *SCRIPT, u8 UNPACKED) {
  s32 INDEX;
  s32 WORD;
  VmFunc *FUNCTION;

  if (UNPACKED) {
    add_names(SCRIPT);
    return;
  }
  if (SCRIPT->STRINGS != 0) {
    SCRIPT->STRINGS += (u32)SCRIPT;
  }
  if (SCRIPT->funcs != NULL) {
    SCRIPT->funcs = (VmFunc **)((u32)SCRIPT->funcs + (u32)SCRIPT);
  }
  SCRIPT->FIRST_GLOBAL = lbl_80375436;
  lbl_80375436 += SCRIPT->GLOBALS;
  if (lbl_80375436 > lbl_80375434) {
    lbl_80375448 = VM_TOO_MANY_GLOBALS;
    return;
  }
  for (INDEX = 0;; INDEX++) {
    if (SCRIPT->funcs[INDEX] == NULL) {
      return;
    }
    swap32(&SCRIPT->funcs[INDEX]);
    ((u32 *)SCRIPT->funcs)[INDEX] += (u32)SCRIPT;
    FUNCTION = SCRIPT->funcs[INDEX];
    swap32(&FUNCTION->name);
    swap32(&FUNCTION->code);
    swap16(&FUNCTION->nlocals);
    swap16(&FUNCTION->INDEX);
    if (FUNCTION->SKIND) {
      for (WORD = 0; WORD < FUNCTION->WORDS; WORD++) {
        swap16(&FUNCTION->UARG[WORD]);
      }
    }
    FUNCTION->mod = SCRIPT;
    if (FUNCTION->name != 0) {
      FUNCTION->name += (u32)SCRIPT;
      IdentAdd((const char *)FUNCTION->name, FUNCTION);
    }
    if (FUNCTION->code != 0) {
      FUNCTION->code += (u32)SCRIPT;
    }
  }
}
#else
// the host keeps the little-endian header words as they are and turns offsets into game addresses (port_addr32)
static inline void add_names(VmMod *SCRIPT) {
  s32 INDEX;
  VmFunc *FUNCTION;
  for (INDEX = 0;; INDEX++) {
    FUNCTION = PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, SCRIPT->funcs)[INDEX]);
    if (FUNCTION == NULL) {
      return;
    }
    if (FUNCTION->name != 0) {
      IdentAdd(PORT_GADDR(const char *, FUNCTION->name), FUNCTION);
    }
  }
}

void VmLinkScript(VmMod *SCRIPT, u8 UNPACKED) {
  s32 INDEX;
  u32 BASE;
  PortSlot_VmFunc *FUNCTIONS;
  VmFunc *FUNCTION;

  if (UNPACKED) {
    add_names(SCRIPT);
    return;
  }
  BASE = port_addr32(SCRIPT);
  if (SCRIPT->STRINGS != 0) {
    SCRIPT->STRINGS += BASE;
  }
  if (PORT_P32_WORD(SCRIPT->funcs) != 0) {
    PORT_P32_WORD(SCRIPT->funcs) += BASE;
  }
  SCRIPT->FIRST_GLOBAL = lbl_80375436;
  lbl_80375436 += SCRIPT->GLOBALS;
  if (lbl_80375436 > lbl_80375434) {
    lbl_80375448 = VM_TOO_MANY_GLOBALS;
    return;
  }
  FUNCTIONS = PORT_PTR(PortSlot_VmFunc, SCRIPT->funcs);
  for (INDEX = 0;; INDEX++) {
    if (PORT_P32_WORD(FUNCTIONS[INDEX]) == 0) {
      return;
    }
    PORT_P32_WORD(FUNCTIONS[INDEX]) += BASE;
    FUNCTION = PORT_PTR(VmFunc, FUNCTIONS[INDEX]);
    PORT_SET(VmMod, FUNCTION->mod, SCRIPT);
    if (FUNCTION->name != 0) {
      FUNCTION->name += BASE;
      IdentAdd(PORT_GADDR(const char *, FUNCTION->name), FUNCTION);
    }
    if (FUNCTION->code != 0) {
      FUNCTION->code += BASE;
    }
  }
}
#endif
