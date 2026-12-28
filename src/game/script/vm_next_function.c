#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/script/vm_record.h"

// the function or event behind one, through all scripts that are awake, NULL behind the last. NULL gives the first
void *VmNextFunction(VmFunc *FUNCTION) {
  VmMod *SCRIPT;
  VmMod *OTHER;
  uptr NEXT;

  if (FUNCTION == NULL) {
    return PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, lbl_80375430->funcs)[0]);
  }
  SCRIPT = PORT_PTR(VmMod, FUNCTION->mod);
  NEXT = (uptr)PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, SCRIPT->funcs)[FUNCTION->INDEX + 1]);
  if (NEXT != 0) {
    return (void *)NEXT;
  }
  for (OTHER = PORT_PTR(VmMod, SCRIPT->next); OTHER != NULL; OTHER = PORT_PTR(VmMod, OTHER->next)) {
    if ((s32)OTHER->tag[3] != VM_TAG_ASLEEP) {
      break;
    }
  }
  if (OTHER == NULL) {
    return 0;
  }
  return PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, OTHER->funcs)[0]);
}
