#ifndef GAME_VM_STACK_H
#define GAME_VM_STACK_H
#include "game/script/vm_record.h"

// the stack of the script that runs
static inline void push(sptr VALUE) {
  *lbl_80375420->sp++ = VALUE;
}

static inline s32 pop_result(void) {
  s32 *TOP = lbl_80375420->sp - 1;
  lbl_80375420->sp = TOP;
  return *TOP;
}

// goes into a function. its arguments are on the stack already and become its first variables, the others start as 0. behind
// them the stack keeps where the caller goes on
static inline void enter(VmThread *THREAD, VmFunc *FUNCTION) {
  s32 *GLOBALS;
  s32 *LOCALS;
  s32 i;
  if (THREAD == NULL) {
    THREAD = lbl_80375444;
  }
  GLOBALS = lbl_80375438 + PORT_PTR(VmMod, FUNCTION->mod)->FIRST_GLOBAL;
  LOCALS = THREAD->sp - FUNCTION->nargs;
  THREAD->sp = LOCALS + FUNCTION->nlocals;
  for (i = FUNCTION->nargs; i < FUNCTION->nlocals; i++) {
    LOCALS[i] = 0;
  }
  lbl_80375420 = THREAD;
  push(PORT_VMW(THREAD->pc));
  push(PORT_VMW(THREAD->func));
  push(PORT_VMW(THREAD->GLOBALS));
  push(PORT_VMW(THREAD->LOCALS));
  THREAD->pc = PORT_GADDR(u8 *, FUNCTION->code);
  THREAD->func = FUNCTION;
  THREAD->GLOBALS = GLOBALS;
  THREAD->LOCALS = LOCALS;
}

#endif
