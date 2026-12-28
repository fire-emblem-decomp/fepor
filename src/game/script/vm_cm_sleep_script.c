#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/ident_base.h"
#include "game/script/vm_record.h"

#ifdef PORT_GAME_SDK
s32 strcmp(const char *a, const char *b);
#endif

static inline VmMod *last_script(void) {
  VmMod *SCRIPT = lbl_80375430;
  while (PORT_PTR(VmMod, SCRIPT->next) != NULL) SCRIPT = PORT_PTR(VmMod, SCRIPT->next);
  return SCRIPT;
}

// script call CmSleepScript: the functions of a script can't be found by name any more, but it stays loaded. without a name it is
// the script loaded last
s32 vm_CmSleepScript(char *name) {
  VmMod *SCRIPT;
  s32 INDEX;
  VmFunc *FUNCTION;
  if (name == NULL || *name == 0) {
    SCRIPT = last_script();
    if (SCRIPT == NULL) return 0;
  } else {
    for (SCRIPT = lbl_80375430; SCRIPT != NULL; SCRIPT = PORT_PTR(VmMod, SCRIPT->next)) {
      if (strcmp(SCRIPT->name, name) == 0) goto found;
    }
    return 0;
  }
found:
  SCRIPT->tag[3] = VM_TAG_ASLEEP;
  for (INDEX = 0;; INDEX++) {
    FUNCTION = PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, SCRIPT->funcs)[INDEX]);
    if (FUNCTION == NULL) break;
    if (FUNCTION->name != 0) IdentRemove(PORT_GADDR(void *, FUNCTION->name));
  }
  return 1;
}
