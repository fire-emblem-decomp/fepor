#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"

// the original ends in a frameless tail call (b PathParse), which mwcc never emits from c
// turns the way of a moving object, typed as the digits of a number pad (4 left, 6 right, 2 down, 8 up), into the steps of a
// route
#ifdef __MWERKS__
asm void PathParse(register s8 *PATH) {
  nofralloc
  lbz r0, 0x0(r3)
  extsb r0, r0
  cmpwi r0, 0x34
  beq c34
  bge hi
  cmpwi r0, 0x32
  beq c32
  bge next
  cmpwi r0, 0x0
  beq c0
  b next
hi:
  cmpwi r0, 0x37
  beq next
  bge hi2
  cmpwi r0, 0x36
  bge c36
  b next
hi2:
  cmpwi r0, 0x39
  bge next
  b c38
c0:
  li r0, 0x10
  stb r0, 0x0(r3)
  blr
c34:
  li r0, 0x1
  stb r0, 0x0(r3)
  b next
c38:
  li r0, 0x8
  stb r0, 0x0(r3)
  b next
c36:
  li r0, 0x2
  stb r0, 0x0(r3)
  b next
c32:
  li r0, 0x4
  stb r0, 0x0(r3)
next:
  addi r3, r3, 0x1
  b PathParse
}
#else
void PathParse(s8 *PATH) {
  for (;; PATH++) {
    switch (*PATH) {
    case 0:
      *PATH = STEP_END;
      return;
    case '4':
      *PATH = STEP_LEFT;
      break;
    case '8':
      *PATH = STEP_UP;
      break;
    case '6':
      *PATH = STEP_RIGHT;
      break;
    case '2':
      *PATH = STEP_DOWN;
      break;
    default:
      break;
    }
  }
}
#endif
