#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/arena.h"
#include "game/script/vm_record.h"
#include "game/script/vm_result.h"
#include "game/script/vm_empty_text.h"

#ifdef __MWERKS__
#define STACK_BYTES(WORDS) ((WORDS) * 4)
#else
// the ending of the game (GrandFinale of C31.cmb) needs 129 words and has 128. on the console the last one lands in the unused start of
// the next block's header, here the stack has room for it
#define STACK_BYTES(WORDS) (((WORDS) + 1) * 4)
#endif

// makes a thread with a stack of so many words
s32 VmInitThread(VmThread *THREAD, s32 WORDS) {
  lbl_80375448 = VM_OK;
  THREAD->base = (s32 *)ArenaAlloc(STACK_BYTES(WORDS), lbl_80270BA0, 0);
  if (THREAD->base == NULL) {
    lbl_80375448 = VM_OUT_OF_MEMORY;
    return 0;
  }
  THREAD->size = WORDS;
  THREAD->sp = THREAD->base;
  THREAD->GLOBALS = 0;
  THREAD->LOCALS = 0;
  THREAD->pc = 0;
  THREAD->func = 0;
  return 1;
}
