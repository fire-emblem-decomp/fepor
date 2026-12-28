#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/file_cache.h"
#include "game/script/vm_record.h"
#include "game/script/vm_result.h"

static inline VmMod *last_script(VmMod *SCRIPT) {
  while (PORT_PTR(VmMod, SCRIPT->next) != NULL) {
    SCRIPT = PORT_PTR(VmMod, SCRIPT->next);
  }
  return SCRIPT;
}

// script call CmFreeScript: frees the script loaded last, with its names and its global variables
s32 vm_CmFreeScript(void) {
  s32 INDEX;
  VmMod *BEFORE;
  VmMod *SCRIPT;

  lbl_80375448 = VM_OK;
  SCRIPT = last_script(lbl_80375430);
  if (SCRIPT == NULL) {
    lbl_80375448 = VM_NO_SCRIPT;
    return 0;
  }
  lbl_80375436 -= SCRIPT->GLOBALS;
  INDEX = 0;
  while (1) {
    VmFunc *FUNCTION = PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, SCRIPT->funcs)[INDEX]);
    if (FUNCTION == NULL) {
      break;
    }
    if (FUNCTION->name != 0) {
      IdentRemove(PORT_GADDR(void *, FUNCTION->name));
    }
    INDEX++;
  }
  if (lbl_80375430 != SCRIPT) {
    BEFORE = lbl_80375430;
    while (PORT_PTR(VmMod, BEFORE->next) != SCRIPT) {
      BEFORE = PORT_PTR(VmMod, BEFORE->next);
    }
    PORT_SET(VmMod, BEFORE->next, NULL);
  }
  CacheRelease(SCRIPT);
  return 1;
}
