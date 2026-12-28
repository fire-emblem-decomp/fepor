#include "m2c/m2c_prelude.h"
#include "game/script/vm_print_strings.h"
#include "game/map/game_state.h"
#include "game/script/event_vm_threads.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_functions.h"
#include "game/proto/event_script_calls.h"
#include "game/proto/event_scripts_init.h"
#include "game/proto/lesson.h"
#include "game/proto/event_map_calls.h"

VmThread lbl_8032A040;
VmThread lbl_8032A060;
VmThread lbl_8032A080;

// how many script calls there is room for, how many variables of the scripts, and the stack of each thread
#define SCRIPT_CALLS 0x1A0
#define SCRIPT_GLOBALS 0x20
#define SCRIPT_STACK 0x80

// starts the event scripts: the script calls of all parts of the game, the startup script and the flags every chapter shares
void EventScriptsInit(void) {
  EventFlagTable *FLAGS;

  VmInit(SCRIPT_GLOBALS, SCRIPT_CALLS);
  VmInitThread(&lbl_8032A040, SCRIPT_STACK);
  VmInitThread(&lbl_8032A060, SCRIPT_STACK);
  VmInitThread(&lbl_8032A080, SCRIPT_STACK);
  VmSetMainThread(&lbl_8032A040);
  UnitScriptCallsAdd();
  EventScriptCallsAdd();
  LessonAddCalls();
  EventArrowRegisterCalls();
  EventMapCallsAdd();
  vm_CmLoadScript(STR_STARTUP_SCRIPT);
  FLAGS = &lbl_8033A708.EVENT_FLAGS;
  EventFlagsInit(FLAGS);
  EventFlagRegistGlobal(FLAGS, STR_FLAG_CANCELED);
  EventFlagRegistGlobal(FLAGS, STR_FLAG_GAMEOVER);
  EventFlagRegistGlobal(FLAGS, STR_FLAG_COMPLETE);
  EventFlagRegistGlobal(FLAGS, STR_FLAG_RESERVED4);
  EventFlagRegistGlobal(FLAGS, STR_FLAG_RESERVED3);
  EventFlagRegistGlobal(FLAGS, STR_FLAG_RESERVED2);
  EventFlagRegistGlobal(FLAGS, STR_FLAG_TRI_A);
  EventFlagRegistGlobal(FLAGS, STR_FLAG_TRI_B);
  VmFindFunction(STR_REGIST_GLOBAL_FLAGS);
  VmCallFound();
}
