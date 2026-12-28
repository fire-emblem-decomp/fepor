#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/ident_base.h"
#include "game/script/vm_record.h"

// script call CmWakeupScripts: the functions of every sleeping script can be found by name again
void vm_CmWakeupScripts(void) {
  VmMod *SCRIPT;
  for (SCRIPT = lbl_80375430; SCRIPT != NULL; SCRIPT = PORT_PTR(VmMod, SCRIPT->next)) {
    if ((s32)SCRIPT->tag[0] == 'c' && (s32)SCRIPT->tag[1] == 'm' && (s32)SCRIPT->tag[2] == 'b' && (s32)SCRIPT->tag[3] == VM_TAG_ASLEEP) {
      s32 INDEX;
      VmFunc *FUNCTION;
      SCRIPT->tag[3] = VM_TAG_AWAKE;
      INDEX = 0;
      while (1) {
        FUNCTION = PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, SCRIPT->funcs)[INDEX]);
        if (FUNCTION == NULL) {
          break;
        }
        if (FUNCTION->name != 0) {
          IdentAdd(PORT_GADDR(void *, FUNCTION->name), (void **)FUNCTION);
        }
        INDEX++;
      }
    }
  }
}
