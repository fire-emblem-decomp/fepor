#ifndef GAME_VM_RESULT_H
#define GAME_VM_RESULT_H

// how the last call into the script machine went. the game has a message for each (lbl_80270BA1 and the ones behind it), but
// prints none of them
typedef enum VmResult {
  VM_OK,
  VM_NO_SCRIPT,
  VM_ALREADY_LOADED,
  VM_NAME_TAKEN,
  VM_OUT_OF_MEMORY,
  VM_NO_FUNCTION,
  // a script call stopped the script, it goes on with the next VmResume
  VM_YIELDED,
  VM_BAD_CONTEXT,
  VM_TOO_MANY_GLOBALS,
  VM_TOO_MANY_BUILTINS,
  VM_INTERNAL_ERROR
} VmResult;

PORT_C_BEGIN
// how many script calls there is room for, and how many there are
extern s16 lbl_8037543C;
extern s16 lbl_8037543E;
// a VmResult
extern s32 lbl_80375448;
PORT_C_END

#endif
