#ifndef GAME_VM_OPCODES_H
#define GAME_VM_OPCODES_H

// the instructions of the event scripts, one byte each, as VmRun runs them. a number behind one has one signed byte, two in
// the _WIDE form and four in the _LONG one, the highest first
enum VmOpcode {
  // the variables of the function: a value, an element of an array and an element of an array that a variable points at
  VM_LOCAL = 0x01,
  VM_LOCAL_WIDE,
  VM_LOCAL_ELEMENT,
  VM_LOCAL_ELEMENT_WIDE,
  VM_LOCAL_POINTED,
  VM_LOCAL_POINTED_WIDE,
  // the same, but the address
  VM_LOCAL_ADDRESS,
  VM_LOCAL_ADDRESS_WIDE,
  VM_LOCAL_ELEMENT_ADDRESS,
  VM_LOCAL_ELEMENT_ADDRESS_WIDE,
  VM_LOCAL_POINTED_ADDRESS,
  VM_LOCAL_POINTED_ADDRESS_WIDE,
  // the variables of the scripts that outlive a function
  VM_GLOBAL,
  VM_GLOBAL_WIDE,
  VM_GLOBAL_ELEMENT,
  VM_GLOBAL_ELEMENT_WIDE,
  VM_GLOBAL_POINTED,
  VM_GLOBAL_POINTED_WIDE,
  VM_GLOBAL_ADDRESS,
  VM_GLOBAL_ADDRESS_WIDE,
  VM_GLOBAL_ELEMENT_ADDRESS,
  VM_GLOBAL_ELEMENT_ADDRESS_WIDE,
  VM_GLOBAL_POINTED_ADDRESS,
  VM_GLOBAL_POINTED_ADDRESS_WIDE,
  VM_NUMBER,
  VM_NUMBER_WIDE,
  VM_NUMBER_LONG,
  VM_STRING,
  VM_STRING_WIDE,
  VM_STRING_LONG,
  VM_LOAD,
  VM_DROP,
  VM_STORE,
  VM_ADD,
  VM_SUBTRACT,
  VM_MULTIPLY,
  VM_DIVIDE,
  VM_REMAINDER,
  VM_NEGATE,
  VM_INVERT,
  VM_NOT,
  VM_OR,
  VM_AND,
  VM_XOR,
  VM_SHIFT_LEFT,
  VM_SHIFT_RIGHT,
  VM_EQUAL,
  VM_NOT_EQUAL,
  VM_LESS,
  VM_LESS_OR_EQUAL,
  VM_GREATER,
  VM_GREATER_OR_EQUAL,
  VM_SAME_STRING,
  VM_OTHER_STRING,
  // a function of the same script, by its number, and any function or script call by its name
  VM_CALL,
  VM_CALL_BY_NAME,
  VM_RETURN,
  VM_JUMP,
  VM_JUMP_IF,
  // for || and &&: the value stays on the stack when they jump
  VM_JUMP_IF_KEEP,
  VM_JUMP_IF_NOT,
  VM_JUMP_IF_NOT_KEEP,
  VM_HALT,
  // the number of the source line
  VM_LINE,
  VM_PRINT
};

#endif
