#include "m2c/m2c_prelude.h"
#include "game/system/pad_record.h"
#include "game/debug/debug_symbols.h"
#include "game/gfx/framebuffers.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
#ifdef __MWERKS__
typedef struct __va_list_struct {
  char gpr;
  char fpr;
  char reserved[2];
  char *input_arg_area;
  char *reg_save_area;
} _va_list_struct;
typedef _va_list_struct va_list[1];
#else
typedef __builtin_va_list va_list;
#endif

#define STACK_LINES 16

typedef struct StackFrame {
  struct StackFrame *NEXT;
  u32 RETURN_ADDRESS;
} StackFrame;

#ifdef PORT_GAME_SDK
StackFrame *OSGetStackPointer(void);
int vsprintf(char *TO, const char *FORMAT, va_list ARGUMENTS);
u32 VIGetRetraceCount(void);
void GXCopyDisp(void *TO, u8 CLEARS);
void VISetNextFrameBuffer(void *BUFFER);
void VISetBlack(s32 IS_BLACK);
void VIFlush(void);
#endif
DebugSymbol802FA878 *DebugSymbolLowerBound(DebugSymbol802FA878 *FIRST, DebugSymbol802FA878 *LAST, u32 *ADDRESS, s32 (*IS_BEFORE)(const void *, const void *));

extern char lbl_80273C68[];
// whether the symbols are loaded
extern u32 DebugSymbolsLoaded;

#define TEXT(OFFSET) (lbl_80273C68 + (OFFSET))

static inline DebugSymbol802FA878 *find_symbol(DebugSymtab802FA878 *TABLE, u32 *ADDRESS, DebugSymbol802FA878 **FIRST, DebugSymbol802FA878 **LAST) {
  DebugSymbol802FA878 *NEXT;
  if (DebugSymbolsLoaded == 0) {
    return NULL;
  }
  *FIRST = TABLE->syms;
  *LAST = *FIRST + DebugSymbols.count;
  NEXT = DebugSymbolLowerBound(*FIRST, *LAST, ADDRESS, (s32 (*)(const void *, const void *))DebugSymbolIsBefore);
  if (NEXT == *FIRST || NEXT == *LAST) {
    return NULL;
  }
  return NEXT - 1;
}

// stops the game: the debug console shows the functions that were running, the reason and the place in the source. the pads
// scroll through it, everything else stands still for good
void DebugStopWithTrace(const char *FILE_NAME, void *LINE, void *FUNCTION, const char *FORMAT, ...) {
  StackFrame *FRAME;
  va_list ARGUMENTS;
  u32 i;
  char REASON[0x200];
  DebugSymtab802FA878 *TABLE;
  u16 BUTTONS;
  u32 TICK;
  DebugSymbol802FA878 *LAST;
  DebugSymbol802FA878 *FIRST;

  DebugPrint(TEXT(0x212));
  DebugPrint(TEXT(0x231));
  i = 0;
  FRAME = (StackFrame *)(uptr)OSGetStackPointer();
  TABLE = &DebugSymbols;
  for (; FRAME != NULL && (u32)FRAME != 0xFFFFFFFF && i++ < STACK_LINES; FRAME = FRAME->NEXT) {
    u32 ADDRESS = FRAME->RETURN_ADDRESS;
    DebugSymbol802FA878 *SYMBOL = find_symbol(TABLE, &ADDRESS, &FIRST, &LAST);
    if (SYMBOL == NULL) {
      DebugPrint(TEXT(0x247), FRAME, FRAME->RETURN_ADDRESS);
    } else {
      DebugPrint(TEXT(0x257), FRAME, FRAME->RETURN_ADDRESS, SYMBOL->name, FRAME->RETURN_ADDRESS - SYMBOL->addr);
    }
  }
#ifdef __MWERKS__
  __builtin_va_info(&ARGUMENTS);
#else
  __builtin_va_start(ARGUMENTS, FORMAT);
#endif
  vsprintf(REASON, FORMAT, ARGUMENTS);
  DebugPrint(TEXT(0x26E));
  DebugPrint(TEXT(0x29B), REASON);
  DebugPrint(TEXT(0x2A1), FILE_NAME, LINE, FUNCTION);
  ConsoleShow();
  for (;;) {
    TICK = VIGetRetraceCount();
    PadUpdate();
    BUTTONS = PadGet(0)->held;
    BUTTONS |= PadGet(1)->held;
    BUTTONS |= PadGet(2)->held;
    BUTTONS |= PadGet(3)->held;
    // z would hide the console
    ConsoleInput(BUTTONS & ~PAD_KEY_Z, 0);
    ConsoleDraw();
    GXCopyDisp(lbl_803755E0, 1);
    VISetNextFrameBuffer(lbl_803755E0);
    VISetBlack(0);
    VIFlush();
    while (TICK == VIGetRetraceCount()) {
    }
    lbl_803755E0 = lbl_803755E0 == lbl_803755D8 ? lbl_803755DC : lbl_803755D8;
    GameCheckReset();
  }
}
