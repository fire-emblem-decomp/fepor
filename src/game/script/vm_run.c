#include "m2c/m2c_prelude.h"
#include "game/proto/vm_run.h"
#include "game/proto/debug_functions.h"
#include "game/proto/script_functions.h"
#pragma force_active off

#pragma push
#include "game/script/vm_stack.h"
#include "game/script/vm_opcodes.h"
#include "game/port_divw.h"
#include "game/port_vm_cover.h"

extern char lbl_80270B98[];

#define VM lbl_80375420

static inline s32 pop(void) {
  return *--lbl_80375420->sp;
}

static inline s32 read_wide(void) {
  s32 NUMBER = (s8)*lbl_80375420->pc++ * 256;
  NUMBER += *lbl_80375420->pc++;
  return NUMBER;
}

static inline s32 same_string(s8 *FIRST, s8 *SECOND) {
  while (*FIRST != 0 || *SECOND != 0) {
    if (*FIRST++ != *SECOND++) return 0;
  }
  return *FIRST == *SECOND;
}

#pragma force_active on
// runs a script until its outermost function returns or it halts. every instruction takes its values from the stack and leaves
// its result there
void VmRun(VmThread *THREAD) {
  s32 INDEX;
  sptr ELEMENT;
  sptr LEFT;
  sptr RIGHT;
  sptr VALUE;
  s32 COUNT;
  s32 *ARGUMENTS;
  u8 SAME;

  lbl_80375420 = THREAD;
  THREAD->halt = 0;
  VmSetResult(0);
  while (VM->halt == 0) {
    PORT_VM_COVER(VM);
    switch (*VM->pc++) {
    case VM_LOCAL:
      INDEX = (s8)*VM->pc++;
      push(VM->LOCALS[INDEX]);
      break;
    case VM_LOCAL_WIDE:
      INDEX = read_wide();
      push(VM->LOCALS[INDEX]);
      break;
    case VM_LOCAL_ELEMENT:
      ELEMENT = pop();
      INDEX = (s8)*VM->pc++;
      push(VM->LOCALS[INDEX + ELEMENT]);
      break;
    case VM_LOCAL_ELEMENT_WIDE:
      INDEX = read_wide();
      push(VM->LOCALS[INDEX + pop()]);
      break;
    case VM_LOCAL_POINTED:
      ELEMENT = pop();
      INDEX = (s8)*VM->pc++;
      push(PORT_VMARR(VM->LOCALS, INDEX)[ELEMENT]);
      break;
    case VM_LOCAL_POINTED_WIDE:
      ELEMENT = pop();
      INDEX = read_wide();
      push(PORT_VMARR(VM->LOCALS, INDEX)[ELEMENT]);
      break;
    case VM_LOCAL_ADDRESS:
      INDEX = (s8)*VM->pc++;
      push(PORT_VMW(&VM->LOCALS[INDEX]));
      break;
    case VM_LOCAL_ADDRESS_WIDE:
      INDEX = read_wide();
      push(PORT_VMW(&VM->LOCALS[INDEX]));
      break;
    case VM_LOCAL_ELEMENT_ADDRESS:
      ELEMENT = pop();
      INDEX = (s8)*VM->pc++;
      push(PORT_VMW(VM->LOCALS + INDEX + ELEMENT));
      break;
    case VM_LOCAL_ELEMENT_ADDRESS_WIDE:
      ELEMENT = pop();
      INDEX = read_wide();
      push(PORT_VMW(VM->LOCALS + INDEX + ELEMENT));
      break;
    case VM_LOCAL_POINTED_ADDRESS:
      ELEMENT = pop();
      INDEX = (s8)*VM->pc++;
      push(PORT_VMW(&PORT_VMARR(VM->LOCALS, INDEX)[ELEMENT]));
      break;
    case VM_LOCAL_POINTED_ADDRESS_WIDE:
      ELEMENT = pop();
      INDEX = read_wide();
      push(PORT_VMW(&PORT_VMARR(VM->LOCALS, INDEX)[ELEMENT]));
      break;
    case VM_GLOBAL:
      INDEX = (s8)*VM->pc++;
      push(lbl_80375438[INDEX]);
      break;
    case VM_GLOBAL_WIDE:
      INDEX = read_wide();
      push(lbl_80375438[INDEX]);
      break;
    case VM_GLOBAL_ELEMENT:
      ELEMENT = pop();
      INDEX = (s8)*VM->pc++;
      push(lbl_80375438[INDEX + ELEMENT]);
      break;
    case VM_GLOBAL_ELEMENT_WIDE:
      INDEX = read_wide();
      push(lbl_80375438[INDEX + pop()]);
      break;
    case VM_GLOBAL_POINTED:
      ELEMENT = pop();
      INDEX = (s8)*VM->pc++;
      push(PORT_VMARR(lbl_80375438, INDEX)[ELEMENT]);
      break;
    case VM_GLOBAL_POINTED_WIDE:
      ELEMENT = pop();
      INDEX = read_wide();
      push(PORT_VMARR(lbl_80375438, INDEX)[ELEMENT]);
      break;
    case VM_GLOBAL_ADDRESS:
      INDEX = (s8)*VM->pc++;
      push(PORT_VMW(&lbl_80375438[INDEX]));
      break;
    case VM_GLOBAL_ADDRESS_WIDE:
      INDEX = read_wide();
      push(PORT_VMW(&lbl_80375438[INDEX]));
      break;
    case VM_GLOBAL_ELEMENT_ADDRESS:
      ELEMENT = pop();
      INDEX = (s8)*VM->pc++;
      push(PORT_VMW(lbl_80375438 + INDEX + ELEMENT));
      break;
    case VM_GLOBAL_ELEMENT_ADDRESS_WIDE:
      ELEMENT = pop();
      INDEX = read_wide();
      push(PORT_VMW(lbl_80375438 + INDEX + ELEMENT));
      break;
    case VM_GLOBAL_POINTED_ADDRESS:
      ELEMENT = pop();
      INDEX = (s8)*VM->pc++;
      push(PORT_VMW(&PORT_VMARR(lbl_80375438, INDEX)[ELEMENT]));
      break;
    case VM_GLOBAL_POINTED_ADDRESS_WIDE:
      ELEMENT = pop();
      INDEX = read_wide();
      push(PORT_VMW(&PORT_VMARR(lbl_80375438, INDEX)[ELEMENT]));
      break;
    case VM_NUMBER:
      INDEX = (s8)*VM->pc++;
      push(INDEX);
      break;
    case VM_NUMBER_WIDE:
      INDEX = read_wide();
      push(INDEX);
      break;
    case VM_NUMBER_LONG:
      INDEX = (s8)*VM->pc++ << 24;
      INDEX += *VM->pc++ << 16;
      INDEX += *VM->pc++ << 8;
      INDEX += *VM->pc++;
      push(INDEX);
      break;
    case VM_STRING:
      INDEX = (s8)*VM->pc++;
      push(PORT_PTR(VmMod, VM->func->mod)->STRINGS + INDEX);
      break;
    case VM_STRING_WIDE:
      INDEX = read_wide();
      push(PORT_PTR(VmMod, VM->func->mod)->STRINGS + INDEX);
      break;
    case VM_STRING_LONG:
      INDEX = (s8)*VM->pc++ << 24;
      INDEX += *VM->pc++ << 16;
      INDEX += *VM->pc++ << 8;
      INDEX += *VM->pc++;
      push(PORT_PTR(VmMod, VM->func->mod)->STRINGS + INDEX);
      break;
    case VM_LOAD:
      push(*PORT_VMP(s32 *, VM->sp[-1]));
      break;
    case VM_DROP:
      VM->sp--;
      break;
    case VM_STORE:
      VALUE = pop();
      *PORT_VMP(s32 *, pop()) = VALUE;
      push(VALUE);
      break;
    case VM_ADD:
      RIGHT = pop();
      LEFT = pop();
      push(LEFT + RIGHT);
      break;
    case VM_SUBTRACT:
      RIGHT = pop();
      LEFT = pop();
      push(LEFT - RIGHT);
      break;
    case VM_MULTIPLY:
      RIGHT = pop();
      LEFT = pop();
      push(LEFT * RIGHT);
      break;
    case VM_DIVIDE:
      RIGHT = pop();
      LEFT = pop();
      push(PORT_DIVW(LEFT, RIGHT));
      break;
    case VM_REMAINDER:
      RIGHT = pop();
      LEFT = pop();
      push(PORT_REMW(LEFT, RIGHT));
      break;
    case VM_NEGATE:
      push(-pop());
      break;
    case VM_INVERT:
      push(~pop());
      break;
    case VM_NOT:
      push((u8)!pop());
      break;
    case VM_OR:
      RIGHT = pop();
      LEFT = pop();
      push(LEFT | RIGHT);
      break;
    case VM_AND:
      RIGHT = pop();
      LEFT = pop();
      push(RIGHT & LEFT);
      break;
    case VM_XOR:
      RIGHT = pop();
      LEFT = pop();
      push(RIGHT ^ LEFT);
      break;
    case VM_SHIFT_LEFT:
      RIGHT = pop();
      LEFT = pop();
#ifdef __MWERKS__
      push(LEFT << RIGHT);
#else
      push(((u32)RIGHT & 32) ? 0 : (u32)LEFT << ((u32)RIGHT & 31));
#endif
      break;
    case VM_SHIFT_RIGHT:
      RIGHT = pop();
      LEFT = pop();
#ifdef __MWERKS__
      push(LEFT >> RIGHT);
#else
      push((s32)LEFT >> (((u32)RIGHT & 32) ? 31 : ((u32)RIGHT & 31)));
#endif
      break;
    case VM_EQUAL:
      RIGHT = pop();
      LEFT = pop();
      push((u8)(LEFT == RIGHT));
      break;
    case VM_NOT_EQUAL:
      RIGHT = pop();
      LEFT = pop();
      push(LEFT != RIGHT);
      break;
    case VM_LESS:
      RIGHT = pop();
      LEFT = pop();
      push(LEFT < RIGHT);
      break;
    case VM_LESS_OR_EQUAL:
      RIGHT = pop();
      LEFT = pop();
      push((u8)(LEFT <= RIGHT));
      break;
    case VM_GREATER:
      RIGHT = pop();
      LEFT = pop();
      push(LEFT > RIGHT);
      break;
    case VM_GREATER_OR_EQUAL:
      RIGHT = pop();
      LEFT = pop();
      push((u8)(LEFT >= RIGHT));
      break;
    case VM_SAME_STRING:
      RIGHT = pop();
      LEFT = pop();
      SAME = same_string(PORT_VMP(s8 *, RIGHT), PORT_VMP(s8 *, LEFT));
      push(SAME);
      break;
    case VM_OTHER_STRING:
      RIGHT = pop();
      LEFT = pop();
      SAME = same_string(PORT_VMP(s8 *, RIGHT), PORT_VMP(s8 *, LEFT));
      push((u8)!SAME);
      break;
    case VM_CALL:
      INDEX = (s8)*VM->pc++;
      enter(THREAD, PORT_PTR(VmFunc, PORT_PTR(PortSlot_VmFunc, PORT_PTR(VmMod, THREAD->func->mod)->funcs)[INDEX]));
      break;
    case VM_CALL_BY_NAME:
      VmCallByName();
      break;
    case VM_RETURN:
      VALUE = pop();
      // back to the caller: its registers are behind the variables, the result goes where the arguments were
      VM->sp = VM->LOCALS + (COUNT = VM->func->nlocals) + 4;
      VM->LOCALS = PORT_VMP(s32 *, pop());
      VM->GLOBALS = PORT_VMP(s32 *, pop());
      VM->func = PORT_VMP(VmFunc *, pop());
      VM->pc = PORT_VMP(u8 *, pop());
      VM->sp -= COUNT;
      push(VALUE);
      if (VM->pc == NULL) return;
      break;
    case VM_JUMP:
      INDEX = read_wide();
      VM->pc += INDEX - 2;
      break;
    case VM_JUMP_IF:
      if (pop() == 0) {
        VM->pc += 2;
      } else {
        INDEX = read_wide();
        VM->pc += INDEX - 2;
      }
      break;
    case VM_JUMP_IF_KEEP:
      if (pop() == 0) {
        VM->pc += 2;
      } else {
        push(1);
        INDEX = read_wide();
        VM->pc += INDEX - 2;
      }
      break;
    case VM_JUMP_IF_NOT:
      if (pop() != 0) {
        VM->pc += 2;
      } else {
        INDEX = read_wide();
        VM->pc += INDEX - 2;
      }
      break;
    case VM_JUMP_IF_NOT_KEEP:
      if (pop() != 0) {
        VM->pc += 2;
      } else {
        push(0);
        INDEX = read_wide();
        VM->pc += INDEX - 2;
      }
      break;
    case VM_HALT:
      VM->halt = 1;
      break;
    case VM_LINE:
      VM->pc++;
      VM->pc++;
      VM->pc++;
      VM->pc++;
      break;
    case VM_PRINT:
      COUNT = (s8)*VM->pc++;
      VM->sp -= COUNT;
      ARGUMENTS = VM->sp;
      switch (COUNT) {
      case 1:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]));
        break;
      case 2:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]), ARGUMENTS[1]);
        break;
      case 3:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]), ARGUMENTS[1], ARGUMENTS[2]);
        break;
      case 4:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]), ARGUMENTS[1], ARGUMENTS[2], ARGUMENTS[3]);
        break;
      case 5:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]), ARGUMENTS[1], ARGUMENTS[2], ARGUMENTS[3], ARGUMENTS[4]);
        break;
      case 6:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]), ARGUMENTS[1], ARGUMENTS[2], ARGUMENTS[3], ARGUMENTS[4], ARGUMENTS[5]);
        break;
      case 7:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]), ARGUMENTS[1], ARGUMENTS[2], ARGUMENTS[3], ARGUMENTS[4], ARGUMENTS[5], ARGUMENTS[6]);
        break;
      case 8:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]), ARGUMENTS[1], ARGUMENTS[2], ARGUMENTS[3], ARGUMENTS[4], ARGUMENTS[5], ARGUMENTS[6], ARGUMENTS[7]);
        break;
      case 9:
        DebugPrint(PORT_VMP(char *, ARGUMENTS[0]), ARGUMENTS[1], ARGUMENTS[2], ARGUMENTS[3], ARGUMENTS[4], ARGUMENTS[5], ARGUMENTS[6], ARGUMENTS[7], ARGUMENTS[8]);
        break;
      }
      DebugPrint(lbl_80270B98);
      break;
    }
  }
  if (VM->halt) {
    push(0);
    VmSetResult(6);
  }
}
#pragma pop
