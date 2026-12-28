#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions_apart.h"
#include "game/proto/ident_base.h"
#include "game/script/vm_record.h"
#include "game/script/vm_result.h"

#ifdef __MWERKS__
// gives the scripts a function of the game under a name
s32 VmAddBuiltin(const char *NAME, sptr FUNCTION, s32 ARGUMENTS) {
  VmBuiltin *BUILTIN = &lbl_80375440[lbl_8037543E++];

  if (lbl_8037543E > lbl_8037543C) {
    lbl_80375448 = VM_TOO_MANY_BUILTINS;
    return 0;
  }
  BUILTIN->name = (s32)NAME;
  BUILTIN->fn = FUNCTION;
  PORT_SET(VmMod, BUILTIN->mod, NULL);
  BUILTIN->argc = ARGUMENTS;
  BUILTIN->KIND = 0;
  IdentAdd((const char *)NAME, BUILTIN);
  return 1;
}
#else
// a name and a function are host pointers, so the entry keeps 1-based indexes: name into the names registered here,
// fn into port_vm_natives (see vm_record.h)
static const char *NAMES[0x400];

const char *port_vm_name(u32 IDX) {
  return IDX != 0 && IDX <= 0x400 ? NAMES[IDX - 1] : NULL;
}

s32 VmAddBuiltin(const char *NAME, sptr FUNCTION, s32 ARGUMENTS) {
  VmBuiltin *BUILTIN = &lbl_80375440[lbl_8037543E++];

  if (lbl_8037543E > lbl_8037543C || lbl_8037543E > 0x400) {
    lbl_80375448 = VM_TOO_MANY_BUILTINS;
    return 0;
  }
  NAMES[lbl_8037543E - 1] = NAME;
  BUILTIN->name = lbl_8037543E;
  BUILTIN->fn = port_vm_find((const void *)FUNCTION);
  PORT_SET(VmMod, BUILTIN->mod, NULL);
  BUILTIN->argc = ARGUMENTS;
  BUILTIN->KIND = 0;
  IdentAdd((const char *)NAME, BUILTIN);
  return 1;
}
#endif
