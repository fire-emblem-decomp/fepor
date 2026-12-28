#include "m2c/m2c_prelude.h"
#include "game/event/event_ids.h"
#include "game/script/vm_print_strings.h"
#include "game/script/vm_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/script_functions.h"
#include "game/proto/army.h"
#include "game/proto/vm_print_functions.h"
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off

static inline char *texts_of(VmFunc *FUNCTION) {
  return PORT_GADDR(char *, PORT_PTR(VmMod, FUNCTION->mod)->STRINGS);
}

static inline void print_calls(void) {
  VmBuiltin *CALL;
  s16 COUNT;
  s32 i;
  s32 j;

  DebugPrint(STR_LIST_HEADING);
  VmGetBuiltins(&CALL, &COUNT);
  for (i = 0; i < COUNT; i++) {
    DebugPrint(STR_LIST_CALL, CALL->name);
    for (j = 0; j < CALL->argc; j++) {
      DebugPrint(STR_LIST_ARGUMENT);
      if (j < CALL->argc - 1) DebugPrint(STR_LIST_COMMA);
    }
    DebugPrint(STR_LIST_LINE_END);
    CALL++;
  }
}

// the debug list of all script calls, then of the functions and events of the loaded scripts with their arguments
void VmPrintFunctions(void) {
  s32 NUMBER;
  s32 j;
  VmFunc *FUNCTION;
  char *TEXT;

  print_calls();
  NUMBER = 0;
  for (FUNCTION = VmNextFunction(NULL); FUNCTION != NULL; FUNCTION = VmNextFunction(FUNCTION)) {
    DebugPrint(STR_LIST_NUMBER, NUMBER);
    if (PORT_PTR(VmMod, FUNCTION->mod) != NULL) {
      DebugPrint(STR_LIST_SCRIPT, PORT_PTR(VmMod, FUNCTION->mod)->name);
    } else {
      DebugPrint(STR_LIST_C_FUNC);
    }
    if (FUNCTION->name != 0) {
      DebugPrint(STR_LIST_NAME, PORT_GADDR(char *, FUNCTION->name));
    } else if (FUNCTION->SKIND != 0) {
      switch (FUNCTION->SKIND) {
      case 0: TEXT = STR_KIND_FUNCTION; break;
      case EVENT_COMPLETE: TEXT = STR_KIND_COMPLETE; break;
      case EVENT_GAMEOVER: TEXT = STR_KIND_GAMEOVER; break;
      case EVENT_TURN: TEXT = STR_KIND_TURN; break;
      case EVENT_TURN_AFTER: TEXT = STR_KIND_TURN_AFTER; break;
      case EVENT_AREA: TEXT = STR_KIND_AREA; break;
      case EVENT_POKE: TEXT = STR_KIND_POKE; break;
      case EVENT_TAIKI: TEXT = STR_KIND_TAIKI; break;
      case EVENT_TALK: TEXT = STR_KIND_TALK; break;
      case EVENT_BOSS_TALK: TEXT = STR_KIND_BOSS_TALK; break;
      case EVENT_DIE: TEXT = STR_KIND_DIE; break;
      case EVENT_LOCAL_DIE: TEXT = STR_KIND_LOCAL_DIE; break;
      case EVENT_ACHIEVE: TEXT = STR_KIND_ACHIEVE; break;
      case EVENT_BASE_TALK: TEXT = STR_KIND_BASE_TALK; break;
      case EVENT_YELL: TEXT = STR_KIND_YELL; break;
      case EVENT_PICKUP: TEXT = STR_KIND_PICKUP; break;
      default: TEXT = STR_KIND_UNKNOWN; break;
      }
      DebugPrint(TEXT);
    } else {
      DebugPrint(STR_KIND_LOCAL);
    }
    DebugPrint(STR_LIST_OPEN);
    if (FUNCTION->SKIND != 0) {
      switch (FUNCTION->SKIND) {
      case EVENT_COMPLETE:
      case EVENT_GAMEOVER:
      case EVENT_DIE:
      case EVENT_LOCAL_DIE:
      case EVENT_ACHIEVE: {
        char *STRINGS = texts_of(FUNCTION);
        DebugPrint(STR_ARGS_FLAG, STRINGS + FUNCTION->ARG[0]);
        break;
      }
      case EVENT_TURN:
      case EVENT_TURN_AFTER:
        DebugPrint(STR_ARGS_TURN, FUNCTION->ARG[0], FUNCTION->ARG[1], FactionGetName(FUNCTION->ARG[2]));
        break;
      case EVENT_AREA: {
        char *STRINGS = texts_of(FUNCTION);
        DebugPrint(STR_ARGS_AREA, FUNCTION->ARG[0], FUNCTION->ARG[1], FUNCTION->ARG[2], FUNCTION->ARG[3],
          FactionGetName(FUNCTION->ARG[4]), STRINGS + FUNCTION->ARG[5]);
        break;
      }
      case EVENT_POKE: {
        char *STRINGS = texts_of(FUNCTION);
        DebugPrint(STR_ARGS_POKE, FUNCTION->ARG[0], FUNCTION->ARG[1], FUNCTION->ARG[2], STRINGS + FUNCTION->ARG[3]);
        break;
      }
      case EVENT_TALK:
      case EVENT_BOSS_TALK: {
        char *STRINGS;
        TEXT = STR_FALSE;
        if (FUNCTION->ARG[2] != 0) TEXT = STR_TRUE;
        STRINGS = texts_of(FUNCTION);
        DebugPrint(STR_ARGS_TALK, STRINGS + FUNCTION->ARG[0], STRINGS + FUNCTION->ARG[1], TEXT, STRINGS + FUNCTION->ARG[3]);
        break;
      }
      case EVENT_YELL: {
        char *STRINGS = texts_of(FUNCTION);
        DebugPrint(STR_ARGS_YELL, STRINGS + FUNCTION->ARG[0], STRINGS + FUNCTION->ARG[1], STR_YELL_LETTERS[FUNCTION->ARG[2]]);
        break;
      }
      case EVENT_BASE_TALK: {
        char *STRINGS = texts_of(FUNCTION);
        DebugPrint(STR_ARGS_BASE_TALK, STRINGS + FUNCTION->ARG[0], STRINGS + FUNCTION->ARG[1], FUNCTION->ARG[2]);
        break;
      }
      }
    } else {
      for (j = 0; j < FUNCTION->nargs; j++) {
        DebugPrint(STR_LIST_ARGUMENT);
        if (j < FUNCTION->nargs - 1) DebugPrint(STR_LIST_COMMA);
      }
    }
    DebugPrint(STR_LIST_LINE_END);
    NUMBER++;
  }
  DebugPrint(STR_LIST_END);
}
