#include "m2c/m2c_prelude.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#include "game/system/proc_strings.h"
#include "game/system/proc_record.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/port_options.h"
#include "game/port_fast_waits.h"
#ifdef FEPOR_RUNTIME
#include "game/system/game_controller_script.h"
#endif
#include "game/system/proc_commands.h"
#pragma force_active off

// 1 when the script goes on in the same tick
typedef u8 (*Handler)(Proc802B0BB8 *);
// the processes that are free, from lbl_803753E8 on. END stays 0
typedef struct {
  Proc802B0BB8 *FREE[PROC_COUNT];
  Proc802B0BB8 *END;
} FreeProcesses;
// the first process of each priority
typedef struct {
  Proc802B0BB8 *FIRST[PROC_PRIORITIES];
} ProcessLists;
// the functions of the script commands, a table for each number in bits 8 to 10
typedef struct {
  Handler *TABLES[9];
} CommandTables;
static Proc802B0BB8 lbl_802B0BB8[PROC_COUNT];
static FreeProcesses lbl_802B7BB8;
static ProcessLists lbl_802B7FBC;
static CommandTables lbl_802B7FDC;
extern Proc802B0BB8 lbl_802B0BB8[PROC_COUNT];
extern FreeProcesses lbl_802B7BB8;
extern ProcessLists lbl_802B7FBC;
extern CommandTables lbl_802B7FDC;
// 0 when two names are the same
static inline u32 compare_names(const char *FIRST, const char *SECOND) {
  while (*FIRST | *SECOND) {
    if (*FIRST != *SECOND) {
      return *FIRST - *SECOND;
    }
    FIRST++;
    SECOND++;
  }
  return 0;
}

Proc802B0BB8 *ProcAlloc(void);
void ProcFree(Proc802B0BB8 *PROCESS);
void ProcDrawTree(Proc802B0BB8 *PROCESS, s32 *COLUMN, s32 *ROW);
void ProcEndTree(Proc802B0BB8 *PROCESS);
void ProcUpdateList(Proc802B0BB8 *PROCESS);
void ProcForList(Proc802B0BB8 *PROCESS, void (*CALLBACK)(Proc802B0BB8 *));
void ProcWaitForTimer(Proc802B0BB8 *PROCESS);
void ProcRunScript(Proc802B0BB8 *PROCESS);
extern Proc802B0BB8 **lbl_803753E8;
static void keep_order(void) {
  lbl_802B0BB8[0].TIMER = 0;
  lbl_802B7BB8.END = 0;
  lbl_802B7FBC.FIRST[0] = 0;
  lbl_802B7FDC.TABLES[1] = 0;
}

// the functions stand in the order of the original source, the compiler puts them out backwards
// tu reverse
// tu pragma defer_codegen on
#pragma defer_codegen on
#include "game/gxcolor.h"
#include "game/proto/debug_font.h"
#include "game/system/proc_command_tables.h"
#ifdef __MWERKS__
typedef char ProcessStrings[];
extern ProcessStrings lbl_80270A28;
#endif
/* tu file ProcInit */
#pragma push
#pragma force_active on
// frees every process and forgets the scripts' own commands
void ProcInit(void) {
  s32 i;
  Proc802B0BB8 *PROCESS;
  Proc802B0BB8 **FREE;

  PROCESS = lbl_802B0BB8;
  FREE = lbl_802B7BB8.FREE;
  for (i = 0; i < PROC_COUNT; i++) {
    PROCESS->START = NULL;
    PROCESS->PC = NULL;
    PROCESS->ONKILL = NULL;
    PROCESS->ONTICK = NULL;
    PROCESS->WAIT = NULL;
    PROCESS->NAME = NULL;
    PROCESS->PARENT = NULL;
    PROCESS->CHILD = NULL;
    PROCESS->PREV = NULL;
    PROCESS->NEXT = NULL;
    PROCESS->TIMER = -1;
    PROCESS->LABEL = 0xFF;
    PROCESS->LAYER = 0;
    PROCESS->FLAGS = 0;
    PROCESS->HOLD = 0;
    *FREE++ = PROCESS;
    PROCESS->FREEZE = 0;
    PROCESS++;
  }
  lbl_802B7FDC.TABLES[0] = NULL;
  lbl_802B7BB8.END = NULL;
  (*(FreeProcesses *(*))&lbl_803753E8) = &lbl_802B7BB8;
  lbl_802B7FDC.TABLES[1] = NULL;
  lbl_802B7FDC.TABLES[2] = NULL;
  lbl_802B7FDC.TABLES[3] = NULL;
  lbl_802B7FDC.TABLES[4] = NULL;
  lbl_802B7FDC.TABLES[5] = NULL;
  lbl_802B7FDC.TABLES[6] = NULL;
  lbl_802B7FDC.TABLES[7] = NULL;
  lbl_802B7FDC.TABLES[0] = (Handler *)lbl_8028D740;
  lbl_802B7FBC.FIRST[0] = NULL;
  lbl_802B7FBC.FIRST[1] = NULL;
  lbl_802B7FBC.FIRST[2] = NULL;
  lbl_802B7FBC.FIRST[3] = NULL;
  lbl_802B7FBC.FIRST[4] = NULL;
  lbl_802B7FBC.FIRST[5] = NULL;
  lbl_802B7FBC.FIRST[6] = NULL;
  lbl_802B7FBC.FIRST[7] = NULL;
}
#pragma pop
/* tu file ProcStart */
#pragma push
#pragma force_active on
// starts a process with a script. PARENT is another process or one of ProcPriority. the script runs right away, up to its
// first wait
Proc802B0BB8 *ProcStart(ProcWord *SCRIPT, Proc802B0BB8 *PARENT) {
  Proc802B0BB8 *PROCESS;
  u32 COMMAND;

  PROCESS = ProcAlloc();
  PROCESS->START = SCRIPT;
  PROCESS->PC = SCRIPT;
  PROCESS->ONKILL = NULL;
  PROCESS->ONTICK = NULL;
  PROCESS->WAIT = NULL;
  PROCESS->NAME = POOL_STRING80270A28(0x78, lbl_80270A8F + 0x11);
  PROCESS->PARENT = NULL;
  PROCESS->CHILD = NULL;
  PROCESS->PREV = NULL;
  PROCESS->NEXT = NULL;
  PROCESS->TIMER = -1;
  PROCESS->LABEL = 0xFF;
  PROCESS->FLAGS = PROC_STARTING;
  PROCESS->HOLD = 0;
  PROCESS->FREEZE = 0;
#ifdef FEPOR_RUNTIME
  fepor_log_process(PROCESS, PROCESS->START, 1);
#endif
  if ((uptr)PARENT < PROC_PRIORITIES) {
    PROCESS->LAYER = 0;
    if (lbl_802B7FBC.FIRST[(uptr)PARENT] != NULL) {
      lbl_802B7FBC.FIRST[(uptr)PARENT]->PREV = PROCESS;
      PROCESS->NEXT = lbl_802B7FBC.FIRST[(uptr)PARENT];
    }
    PROCESS->PARENT = PARENT;
    lbl_802B7FBC.FIRST[(uptr)PARENT] = PROCESS;
  } else {
    PROCESS->LAYER = PARENT->LAYER;
    if (PARENT->CHILD != NULL) {
      PARENT->CHILD->PREV = PROCESS;
      PROCESS->NEXT = PARENT->CHILD;
    }
    PARENT->CHILD = PROCESS;
    PROCESS->PARENT = PARENT;
  }
  if (PROCESS->START != NULL && PROCESS->HOLD == 0 && PROCESS->FREEZE == 0 && PROCESS->WAIT == NULL) {
    do {
      COMMAND = *PROCESS->PC;
      if (!lbl_802B7FDC.TABLES[(COMMAND >> 8) & 7][COMMAND & 0xFF](PROCESS)) {
        break;
      }
    } while (PROCESS->START != NULL && PROCESS->HOLD == 0 && PROCESS->FREEZE == 0);
  }
  PROCESS->FLAGS &= ~PROC_STARTING;
  return PROCESS;
}
#pragma pop

/* tu file ProcStartBlocking */
#pragma push
#pragma dont_inline on
#pragma force_active on
// the same, and the parent stands still until the new process ends
Proc802B0BB8 *ProcStartBlocking(ProcWord *SCRIPT, Proc802B0BB8 *PARENT) {
  Proc802B0BB8 *PROCESS;

  PROCESS = ProcStart(SCRIPT, PARENT);
  if (PROCESS->START == NULL) {
    return NULL;
  }
  PROCESS->FLAGS |= PROC_HOLDS_PARENT;
  PROCESS->PARENT->HOLD++;
  return PROCESS;
}
#pragma pop

/* tu file ProcStartUnder */
#pragma push
#pragma force_active on
// either of the two: a process as the parent waits, a priority doesn't. 0 is the default priority
Proc802B0BB8 *ProcStartUnder(ProcWord *SCRIPT, uptr PARENT) {
  if (PARENT == 0) {
    PARENT = PROC_PRIORITY_DEFAULT;
  }
#ifdef __MWERKS__
  if ((sptr) PARENT < 0) {
#else
  if (PARENT >= PROC_PRIORITIES) {
#endif
    return ProcStartBlocking(SCRIPT, (Proc802B0BB8 *)PARENT);
  }
  return ProcStart(SCRIPT, (Proc802B0BB8 *)PARENT);
}
#pragma pop

/* tu file ProcEndTree */
#pragma push
#pragma force_active on
// ends a process with all below it and everything after it in its list
void ProcEndTree(Proc802B0BB8 *PROCESS) {
    if (PROCESS->NEXT != NULL) {
        ProcEndTree(PROCESS->NEXT);
    }
    if (PROCESS->CHILD != NULL) {
        ProcEndTree(PROCESS->CHILD);
    }
    if (!(PROCESS->FLAGS & PROC_ENDED)) {
        if (PROCESS->ONKILL != NULL) {
            PROCESS->ONKILL(PROCESS);
        }
        ProcFree(PROCESS);
#ifdef FEPOR_RUNTIME
        fepor_log_process(PROCESS, PROCESS->START, 0);
#endif
        PROCESS->START = NULL;
        PROCESS->WAIT = NULL;
        PROCESS->FLAGS |= PROC_ENDED;
        if (PROCESS->FLAGS & PROC_HOLDS_PARENT) {
            PROCESS->PARENT->HOLD--;
        }
    }
}
#pragma pop

/* tu file ProcEnd */
#pragma push
#pragma force_active on
// ends a process with all below it
void ProcEnd(Proc802B0BB8 *PROCESS) {
  uptr PARENT;

  if (PROCESS != NULL) {
    if (PROCESS->PREV != NULL) {
      PROCESS->PREV->NEXT = PROCESS->NEXT;
    }
    if (PROCESS->NEXT != NULL) {
      PROCESS->NEXT->PREV = PROCESS->PREV;
    }
    PARENT = (uptr)PROCESS->PARENT;
    if (PARENT > PROC_PRIORITIES) {
      if (((Proc802B0BB8 *)PARENT)->CHILD == PROCESS) {
        ((Proc802B0BB8 *)PARENT)->CHILD = PROCESS->NEXT;
      }
    } else {
      if (lbl_802B7FBC.FIRST[PARENT] == PROCESS) {
        lbl_802B7FBC.FIRST[PARENT] = PROCESS->NEXT;
      }
    }
    PROCESS->PREV = NULL;
    PROCESS->NEXT = NULL;
    ProcEndTree(PROCESS);
  }
}
#pragma pop

/* tu file ProcHoldParent */
#pragma push
#pragma force_active on
// makes the parent stand still until this process ends or lets it go
void ProcHoldParent(Proc802B0BB8 *PROCESS) {
  Proc802B0BB8 *PARENT;

  if (PROCESS->PARENT != NULL) {
    PROCESS->FLAGS |= PROC_HOLDS_PARENT;
    PARENT = PROCESS->PARENT;
    PARENT->HOLD++;
  }
}
#pragma pop

/* tu file ProcReleaseParent */
#pragma push
#pragma force_active on
// lets the parent go on
void ProcReleaseParent(Proc802B0BB8 *PROCESS) {
  u8 FLAGS;
  Proc802B0BB8 *PARENT;

  FLAGS = PROCESS->FLAGS;
  if (FLAGS & PROC_HOLDS_PARENT) {
    PROCESS->FLAGS = FLAGS & ~PROC_HOLDS_PARENT;
    PARENT = PROCESS->PARENT;
    PARENT->HOLD--;
  }
}
#pragma pop

/* tu file ProcAlloc */
#pragma push
#pragma dont_inline on
#pragma force_active on
// a free process. when there is none it ends one that is expendable
Proc802B0BB8 *ProcAlloc(void) {
  Proc802B0BB8 *FREE;
  s32 i;
  Proc802B0BB8 *PROCESS;

  FREE = *lbl_803753E8;
  if (FREE != NULL) {
    lbl_803753E8++;
    return FREE;
  }
  PROCESS = lbl_802B0BB8;
  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START != NULL && (PROCESS->FLAGS & PROC_EXPENDABLE)) {
      ProcEnd(PROCESS);
      return ProcAlloc();
    }
  }
  return NULL;
}
#pragma pop

/* tu file ProcFree */
#pragma push
#pragma force_active on
void ProcFree(Proc802B0BB8 *PROCESS) {
  Proc802B0BB8 **SLOT;

  SLOT = lbl_803753E8 - 1;
  lbl_803753E8 = SLOT;
  *SLOT = PROCESS;
}
#pragma pop

/* tu file ProcCount */
#pragma push
#pragma force_active on
// how many processes there are
s32 ProcCount(void) {
  return lbl_803753E8 - lbl_802B7BB8.FREE;
}
#pragma pop

/* tu file ProcUpdateList */
#pragma push
#pragma force_active on
// one tick of a list of processes, the oldest first: the script or the function it waits in, the function for every tick, then
// the processes below
void ProcUpdateList(Proc802B0BB8 *PROCESS) {
  if (PROCESS->NEXT != NULL) {
    ProcUpdateList(PROCESS->NEXT);
  }
  if (PROCESS->START == NULL) {
    return;
  }
  if (PROCESS->FREEZE != 0) {
    return;
  }
  if (PROCESS->HOLD == 0 && (!(PROCESS->FLAGS & PROC_FOLLOWS_PARENT) || PROCESS->PARENT->HOLD == 0)) {
    for (;;) {
      if (PROCESS->WAIT == NULL) {
        ProcRunScript(PROCESS);
      }
      if (PROCESS->WAIT != NULL) {
        if (PROCESS->TIMER >= 0) {
          PROCESS->TIMER--;
          if (PROCESS->TIMER < 0) {
            ProcWake(PROCESS);
            continue;
          }
        }
        PROCESS->WAIT(PROCESS);
      }
      break;
    }
    if (PROCESS->FLAGS & PROC_ENDED) {
      return;
    }
  }
  if (PROCESS->ONTICK != NULL) {
    PROCESS->ONTICK(PROCESS);
  }
  if (PROCESS->CHILD != NULL) {
    ProcUpdateList(PROCESS->CHILD);
  }
}
#pragma pop

/* tu file ProcUpdatePriority */
#pragma push
#pragma force_active on
// one tick of all processes of a priority
void ProcUpdatePriority(s32 PRIORITY) {
  if (lbl_802B7FBC.FIRST[PRIORITY]) {
    ProcUpdateList(lbl_802B7FBC.FIRST[PRIORITY]);
  }
}
#pragma pop

/* tu file ProcWake */
#pragma push
#pragma force_active on
// the script goes on instead of the function it waits in
void ProcWake(Proc802B0BB8 *PROCESS) {
  PROCESS->WAIT = NULL;
}
#pragma pop

/* tu file ProcFind */
#pragma push
#pragma force_active on
// the process that runs a script
Proc802B0BB8 *ProcFind(ProcWord *SCRIPT) {
  s32 i;
  Proc802B0BB8 *PROCESS = lbl_802B0BB8;

  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START == SCRIPT) {
      return PROCESS;
    }
  }
  return NULL;
}
#pragma pop

/* tu file ProcGoto */
#pragma push
#pragma force_active on
// the script goes on at a label
void ProcGoto(Proc802B0BB8 *PROCESS, u8 LABEL) {
  ProcWord *COMMAND;

  for (COMMAND = PROCESS->START; *COMMAND != 0; COMMAND += PROC_COMMAND_WORDS(*COMMAND)) {
    if ((*COMMAND & PROC_COMMAND_MASK) == PROC_CMD_LABEL && (s16) (*COMMAND >> 16) == LABEL) {
      PROCESS->PC = COMMAND;
      PROCESS->WAIT = NULL;
      return;
    }
  }
}
#pragma pop

/* tu file ProcSetOnEnd */
#pragma push
#pragma force_active on
// sets what runs when the process ends
void ProcSetOnEnd(Proc802B0BB8 *PROCESS, void (*CALLBACK)(Proc802B0BB8 *)) {
  PROCESS->ONKILL = CALLBACK;
}
#pragma pop

/* tu file ProcSetOnTick */
#pragma push
#pragma force_active on
// sets what runs on every tick
void ProcSetOnTick(Proc802B0BB8 *PROCESS, void (*CALLBACK)(Proc802B0BB8 *)) {
  PROCESS->ONTICK = CALLBACK;
}
#pragma pop

/* tu file ProcForEach */
#pragma push
#pragma force_active on
// calls a function for every process
void ProcForEach(void (*CALLBACK)(Proc802B0BB8 *)) {
  Proc802B0BB8 *PROCESS;
  s32 i;

  PROCESS = lbl_802B0BB8;
  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START != NULL) {
      CALLBACK(PROCESS);
    }
  }
}
#pragma pop

/* tu file ProcForEachOfScript */
#pragma push
#pragma force_active on
// the same for those of one script, and the next ones end them or let them go on
void ProcForEachOfScript(ProcWord *SCRIPT, void (*CALLBACK)(Proc802B0BB8 *)) {
  Proc802B0BB8 *PROCESS = lbl_802B0BB8;
  s32 i;
  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START == SCRIPT) {
      CALLBACK(PROCESS);
    }
  }
}
#pragma pop

/* tu file ProcEndScript */
#pragma push
#pragma force_active on
void ProcEndScript(ProcWord *SCRIPT) {
  Proc802B0BB8 *PROCESS = lbl_802B0BB8;
  s32 i;
  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START == SCRIPT) {
      ProcEnd(PROCESS);
    }
  }
}
#pragma pop

/* tu file ProcWakeScript */
#pragma push
#pragma force_active on
void ProcWakeScript(ProcWord *SCRIPT) {
  Proc802B0BB8 *PROCESS;
  s32 i;

  PROCESS = lbl_802B0BB8;
  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START == SCRIPT) {
      PROCESS->WAIT = NULL;
    }
  }
}
#pragma pop

/* tu file ProcEndByName */
#pragma push
#pragma force_active on
// ends every process of a name
void ProcEndByName(const char *NAME) {
  Proc802B0BB8 *PROCESS = lbl_802B0BB8;
  s32 i;

  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START != NULL && compare_names(PROCESS->NAME, NAME) == 0) {
      ProcEnd(PROCESS);
    }
  }
}
#pragma pop

/* tu file ProcFindByName */
#pragma push
#pragma force_active on
// the process of a name
Proc802B0BB8 *ProcFindByName(const char *NAME) {
  Proc802B0BB8 *PROCESS = lbl_802B0BB8;
  s32 i;

  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START != NULL && compare_names(PROCESS->NAME, NAME) == 0) {
      return PROCESS;
    }
  }
  return NULL;
}
#pragma pop

/* tu file ProcForList */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// calls a function for a list of processes and all below them
void ProcForList(Proc802B0BB8 *PROCESS, void (*CALLBACK)(Proc802B0BB8 *)) {
  if (PROCESS->NEXT != NULL) {
    ProcForList(PROCESS->NEXT, CALLBACK);
  }
  CALLBACK(PROCESS);
  if (PROCESS->CHILD != NULL) {
    ProcForList(PROCESS->CHILD, CALLBACK);
  }
}
#pragma pop

/* tu file ProcForTree */
#pragma push
#pragma force_active on
// the same for one process
void ProcForTree(Proc802B0BB8 *PROCESS, void (*CALLBACK)(Proc802B0BB8 *)) {
  CALLBACK(PROCESS);
  if (PROCESS->CHILD != NULL) {
    ProcForList(PROCESS->CHILD, CALLBACK);
  }
}
#pragma pop

/* tu file ProcGetNumber */
#pragma push
#pragma force_active on
// the number of a process, and back
u8 ProcGetNumber(Proc802B0BB8 *PROCESS) {
  return PROCESS - lbl_802B0BB8;
}
#pragma pop

/* tu file ProcByNumber */
#pragma push
#pragma force_active on
Proc802B0BB8 *ProcByNumber(u8 NUMBER) { return &lbl_802B0BB8[NUMBER]; }
#pragma pop

/* tu file ProcRunScript */
#pragma push
#pragma force_active on
// runs commands of a script until one says that it waits
void ProcRunScript(Proc802B0BB8 *PROCESS) {
  u32 COMMAND;
  if (PROCESS->START != NULL && PROCESS->HOLD == 0 && PROCESS->FREEZE == 0 && PROCESS->WAIT == NULL) {
    do {
      COMMAND = *PROCESS->PC;
      if (!lbl_802B7FDC.TABLES[(COMMAND >> 8) & 7][COMMAND & 0xff](PROCESS)) {
        break;
      }
    } while (PROCESS->START != NULL && PROCESS->HOLD == 0 && PROCESS->FREEZE == 0);
  }
}
#pragma pop

// a command's function returns 1 when the script goes on at once and 0 when it goes on in the next tick or later

/* tu file ProcCommandEnd */
#pragma push
#pragma force_active on
// PROC_CMD_END
s32 ProcCommandEnd(Proc802B0BB8 *PROCESS) {
  ProcEnd(PROCESS);
  return 0;
}
#pragma pop

/* tu file ProcCommandLabel */
#pragma push
#pragma force_active on
// PROC_CMD_LABEL
s32 ProcCommandLabel(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND;

  COMMAND = PROCESS->PC;
  PROCESS->PC = COMMAND + 1;
  PROCESS->LABEL = (s8)(*COMMAND >> 16);
  return 1;
}
#pragma pop

/* tu file ProcCommandPriority */
#pragma push
#pragma force_active on
// PROC_CMD_PRIORITY
s32 ProcCommandPriority(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND;

  COMMAND = PROCESS->PC;
  PROCESS->PC = COMMAND + 1;
  PROCESS->LAYER = (s8)(*COMMAND >> 16);
  return 1;
}
#pragma pop

/* tu file ProcCommandName */
#pragma push
#pragma force_active on
// PROC_CMD_NAME
s32 ProcCommandName(Proc802B0BB8 *PROCESS) {
  PROCESS->NAME = (char *)PROCESS->PC[1];
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandOnEnd */
#pragma push
#pragma force_active on
// PROC_CMD_ON_END
s32 ProcCommandOnEnd(Proc802B0BB8 *PROCESS) {
  PROCESS->ONKILL = (void (*)(Proc802B0BB8 *))PROCESS->PC[1];
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandOnTick */
#pragma push
#pragma force_active on
// PROC_CMD_ON_TICK
s32 ProcCommandOnTick(Proc802B0BB8 *PROCESS) {
  PROCESS->ONTICK = (void (*)(Proc802B0BB8 *))PROCESS->PC[1];
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandFollowsParent */
#pragma push
#pragma force_active on
// PROC_CMD_FOLLOWS_PARENT
s32 ProcCommandFollowsParent(Proc802B0BB8 *PROCESS) {
  PROCESS->FLAGS |= PROC_FOLLOWS_PARENT;
  PROCESS->PC += 1;
  return 1;
}
#pragma pop

/* tu file ProcCommandOneKeepOld */
#pragma push
#pragma force_active on
// PROC_CMD_ONE_KEEP_OLD
s32 ProcCommandOneKeepOld(Proc802B0BB8 *PROCESS) {
  Proc802B0BB8 *OTHER;
  s32 i;
  s32 COUNT;

  OTHER = lbl_802B0BB8;
  for (i = 0, COUNT = 0; i < PROC_COUNT; i++, OTHER++) {
    if (OTHER->START == PROCESS->START) {
      COUNT++;
    }
  }
  if (COUNT > 1) {
    ProcEnd(PROCESS);
    return 0;
  }
  PROCESS->PC += 1;
  return 1;
}
#pragma pop

/* tu file ProcCommandOneKeepNew */
#pragma push
#pragma force_active on
// PROC_CMD_ONE_KEEP_NEW
s32 ProcCommandOneKeepNew(Proc802B0BB8 *PROCESS) {
  s32 i;
  Proc802B0BB8 *OTHER;

  for (i = 0, OTHER = lbl_802B0BB8; i < PROC_COUNT; i++, OTHER++) {
    if (OTHER != PROCESS && OTHER->START == PROCESS->START) {
      ProcEnd(OTHER);
      break;
    }
  }
  PROCESS->PC += 1;
  return 1;
}
#pragma pop

/* tu file ProcCommandNothing */
#pragma push
#pragma force_active on
// PROC_CMD_NOTHING
s32 ProcCommandNothing(Proc802B0BB8 *PROCESS) {
  PROCESS->PC += 1;
  return 1;
}
#pragma pop

/* tu file ProcWaitForTimer */
#pragma push
#pragma force_active on
// the script doesn't go on, only the timer runs
void ProcWaitForTimer(Proc802B0BB8 *PROCESS) {

}
#pragma pop

/* tu file ProcCommandWait */
#pragma push
#pragma force_active on
// PROC_CMD_WAIT
s32 ProcCommandWait(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND = PROCESS->PC;
  s16 TICKS;
  PROCESS->PC = COMMAND + 1;
  TICKS = *COMMAND >> 16;
  if (TICKS == 0) {
    return 0;
  }
  PROCESS->TIMER = PORT_PROC_WAIT(PROCESS, PORT_SCENE_WAIT(PROCESS->START == lbl_8028D214, TICKS));
  PROCESS->WAIT = ProcWaitForTimer;
  return 0;
}
#pragma pop

/* tu file ProcCommandWaitForever */
#pragma push
#pragma force_active on
// PROC_CMD_WAIT_FOREVER
s32 ProcCommandWaitForever(Proc802B0BB8 *PROCESS) {
  PROCESS->WAIT = ProcWaitForTimer;
  PROCESS->PC += 1;
  return 0;
}
#pragma pop

/* tu file ProcCommandJump */
#pragma push
#pragma force_active on
// PROC_CMD_JUMP
s32 ProcCommandJump(Proc802B0BB8 *PROCESS) {
  ProcGoto(PROCESS, *PROCESS->PC >> 16);
  return 1;
}
#pragma pop

/* tu file ProcCommandCountDownAndJump */
#pragma push
#pragma force_active on
// PROC_CMD_COUNT_DOWN_AND_JUMP. it stays on this command and goes on at once, so it counts to the end in one tick
s32 ProcCommandCountDownAndJump(Proc802B0BB8 *PROCESS) {
  s32 LABEL = (u8)(*PROCESS->PC >> 16);
  if (PROCESS->TIMER >= 0) {
    PROCESS->TIMER--;
    if (PROCESS->TIMER == 0) {
      ProcGoto(PROCESS, LABEL);
    }
  }
  return 1;
}
#pragma pop

/* tu file ProcCommandOtherScript */
#pragma push
#pragma force_active on
// PROC_CMD_OTHER_SCRIPT
s32 ProcCommandOtherScript(Proc802B0BB8 *PROCESS) {
  ProcWord *SCRIPT;

  SCRIPT = (ProcWord *)PROCESS->PC[1];
  PROCESS->START = SCRIPT;
  PROCESS->PC = SCRIPT;
  PROCESS->WAIT = NULL;
  return 1;
}
#pragma pop

/* tu file ProcCommandCall */
#pragma push
#pragma force_active on
// PROC_CMD_CALL
s32 ProcCommandCall(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND = PROCESS->PC;
  void (*FUNCTION)(void *, ProcWord *) = (void (*)(void *, ProcWord *))COMMAND[1];
  PROCESS->PC = COMMAND + 2;
  FUNCTION(PROCESS, COMMAND);
  return 1;
}
#pragma pop

/* tu file ProcCommandJumpIf */
#pragma push
#pragma force_active on
// PROC_CMD_JUMP_IF
s32 ProcCommandJumpIf(Proc802B0BB8 *PROCESS) {
  if (((u8 (*)(Proc802B0BB8 *))PROCESS->PC[1])(PROCESS) != 0) {
    ProcGoto(PROCESS, PROCESS->PC[0] >> 16);
  } else {
    PROCESS->PC += 2;
  }
  return 1;
}
#pragma pop

/* tu file ProcCommandJumpIfNot */
#pragma push
#pragma force_active on
// PROC_CMD_JUMP_IF_NOT
s32 ProcCommandJumpIfNot(Proc802B0BB8 *PROCESS) {
  if (((u8 (*)(Proc802B0BB8 *))PROCESS->PC[1])(PROCESS) == 0) {
    ProcGoto(PROCESS, PROCESS->PC[0] >> 16);
  } else {
    PROCESS->PC += 2;
  }
  return 1;
}
#pragma pop

/* tu file ProcCommandCallAndGoOn */
#pragma push
#pragma force_active on
// PROC_CMD_CALL_AND_GO_ON
u8 ProcCommandCallAndGoOn(Proc802B0BB8 *PROCESS) {
  u8 (*FUNCTION)(void *) = (u8 (*)(void *))PROCESS->PC[1];
  PROCESS->PC += 2;
  return FUNCTION(PROCESS);
}
#pragma pop

/* tu file ProcCommandCallAndStop */
#pragma push
#pragma force_active on
// PROC_CMD_CALL_AND_STOP
s32 ProcCommandCallAndStop(Proc802B0BB8 *PROCESS) {
  u8 (*FUNCTION)(void *) = (u8 (*)(void *))PROCESS->PC[1];
  PROCESS->PC += 2;
  return FUNCTION(PROCESS) == 0;
}
#pragma pop

/* tu file ProcCommandWaitWhile */
#pragma push
#pragma force_active on
// PROC_CMD_WAIT_WHILE
s32 ProcCommandWaitWhile(Proc802B0BB8 *PROCESS) {
  if (((u8 (*)(Proc802B0BB8 *))PROCESS->PC[1])(PROCESS) != 0) {
    return 0;
  }
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandWaitUntil */
#pragma push
#pragma force_active on
// PROC_CMD_WAIT_UNTIL
s32 ProcCommandWaitUntil(Proc802B0BB8 *PROCESS) {
  if (((u8 (*)(Proc802B0BB8 *))PROCESS->PC[1])(PROCESS) == 0) {
    return 0;
  }
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandCallWithNumber */
#pragma push
#pragma force_active on
// PROC_CMD_CALL_WITH_NUMBER
void ProcCommandCallWithNumber(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND = PROCESS->PC;
  s16 NUMBER = COMMAND[0] >> 16;
  void (*FUNCTION)(void *, s16, ProcWord *) = (void (*)(void *, s16, ProcWord *))COMMAND[1];
  PROCESS->PC = COMMAND + 2;
  FUNCTION(PROCESS, NUMBER, COMMAND);
}
#pragma pop

/* tu file ProcCommandCallBroken */
#pragma push
typedef void (*OpFunc)(void *, s32, s16);

#pragma force_active on
// PROC_CMD_CALL_BROKEN, the original takes the argument for the function
void ProcCommandCallBroken(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND = PROCESS->PC;
  ProcWord WORD = COMMAND[2];
  PROCESS->PC = COMMAND + 3;
  ((OpFunc) WORD)(PROCESS, (s16) WORD, (s16) (WORD >> 16));
}
#pragma pop

/* tu file ProcCommandCallWithWord */
#pragma push
#pragma force_active on
// PROC_CMD_CALL_WITH_WORD
void ProcCommandCallWithWord(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND = PROCESS->PC;
  void (*FUNCTION)(void *, u32) = (void (*)(void *, u32))COMMAND[1];
  u32 WORD = (u32)COMMAND[2];
  PROCESS->PC = COMMAND + 3;
  FUNCTION(PROCESS, WORD);
}
#pragma pop

/* tu file ProcCommandCallWithBoth */
#pragma push
#pragma force_active on
// PROC_CMD_CALL_WITH_BOTH
void ProcCommandCallWithBoth(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND = PROCESS->PC;
  s16 NUMBER = COMMAND[0] >> 16;
  void (*FUNCTION)(void *, s32, s16) = (void (*)(void *, s32, s16))COMMAND[1];
  s32 WORD = (s32)COMMAND[2];
  PROCESS->PC = COMMAND + 3;
  FUNCTION(PROCESS, WORD, NUMBER);
}
#pragma pop

/* tu file ProcCommandRun */
#pragma push
#pragma force_active on
// PROC_CMD_RUN
s32 ProcCommandRun(Proc802B0BB8 *PROCESS) {
  PROCESS->WAIT = (void (*)(Proc802B0BB8 *))PROCESS->PC[1];
  PROCESS->PC += 2;
  return 0;
}
#pragma pop

/* tu file ProcCommandSetTime */
#pragma push
#pragma force_active on
// PROC_CMD_SET_TIME
s32 ProcCommandSetTime(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND;

  COMMAND = PROCESS->PC;
  PROCESS->PC = COMMAND + 1;
  PROCESS->TIMER = *COMMAND >> 16;
  return 1;
}
#pragma pop

/* tu file ProcCommandStartChild */
#pragma push
#pragma force_active on
// PROC_CMD_START_CHILD
s32 ProcCommandStartChild(Proc802B0BB8 *PROCESS) {
  ProcStart((ProcWord *)PROCESS->PC[1], PROCESS);
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandStartChildAndWait */
#pragma push
#pragma force_active on
// PROC_CMD_START_CHILD_AND_WAIT
s32 ProcCommandStartChildAndWait(Proc802B0BB8 *PROCESS) {
  ProcStartBlocking((ProcWord *)PROCESS->PC[1], PROCESS);
  PROCESS->PC += 2;
  return 0;
}
#pragma pop

/* tu file ProcCommandStart */
#pragma push
#pragma force_active on
// PROC_CMD_START
s32 ProcCommandStart(Proc802B0BB8 *PROCESS) {
  ProcWord *COMMAND;

  COMMAND = PROCESS->PC;
  ProcStart((ProcWord *)COMMAND[1], (Proc802B0BB8 *)(sptr)(s16)(COMMAND[0] >> 16));
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandWaitForScript */
#pragma push
static inline Proc802B0BB8 *process_of_script(uptr SCRIPT) {
  Proc802B0BB8 *PROCESS = lbl_802B0BB8;
  s32 i;
  for (i = 0; i < PROC_COUNT; i++, PROCESS++) {
    if ((uptr)PROCESS->START == SCRIPT) {
      return PROCESS;
    }
  }
  return NULL;
}

#pragma force_active on
// PROC_CMD_WAIT_FOR_SCRIPT
s32 ProcCommandWaitForScript(Proc802B0BB8 *PROCESS) {
  if (process_of_script(PROCESS->PC[1])) {
    return 0;
  }
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandEndScript */
#pragma push
#pragma force_active on
// PROC_CMD_END_SCRIPT
s32 ProcCommandEndScript(Proc802B0BB8 *PROCESS) {
  ProcEndScript((ProcWord *)PROCESS->PC[1]);
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandWakeScript */
#pragma push
#pragma force_active on
// PROC_CMD_WAKE_SCRIPT
s32 ProcCommandWakeScript(Proc802B0BB8 *PROCESS) {
  ProcWakeScript((ProcWord *)PROCESS->PC[1]);
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandStop */
#pragma push
#pragma force_active on
// PROC_CMD_STOP
s32 ProcCommandStop(void) {
    return 0;
}
#pragma pop

/* tu file ProcCommandLetParentGo */
#pragma push
#pragma force_active on
// PROC_CMD_LET_PARENT_GO
s32 ProcCommandLetParentGo(Proc802B0BB8 *PROCESS) {
  ProcReleaseParent(PROCESS);
  PROCESS->PC += 1;
  return 1;
}
#pragma pop

/* tu file ProcCommandWaitForName */
#pragma push
#pragma force_active on
// PROC_CMD_WAIT_FOR_NAME
s32 ProcCommandWaitForName(Proc802B0BB8 *PROCESS) {
  if (ProcFindByName((char *)PROCESS->PC[1]) != NULL) {
    return 0;
  }
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandEndName */
#pragma push
#pragma force_active on
// PROC_CMD_END_NAME
s32 ProcCommandEndName(Proc802B0BB8 *PROCESS) {
  Proc802B0BB8 *OTHER;

  OTHER = ProcFindByName((char *)PROCESS->PC[1]);
  if (OTHER != NULL) {
    ProcEnd(OTHER);
  }
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandWakeName */
#pragma push
#pragma force_active on
// PROC_CMD_WAKE_NAME
s32 ProcCommandWakeName(Proc802B0BB8 *PROCESS) {
  Proc802B0BB8 *OTHER = ProcFindByName((char *)PROCESS->PC[1]);
  if (OTHER != NULL) {
    OTHER->WAIT = NULL;
  }
  PROCESS->PC += 2;
  return 1;
}
#pragma pop

/* tu file ProcCommandExpendable */
#pragma push
#pragma force_active on
// PROC_CMD_EXPENDABLE
s32 ProcCommandExpendable(Proc802B0BB8 *PROCESS) {
  PROCESS->FLAGS |= PROC_EXPENDABLE;
  PROCESS->PC += 1;
  return 1;
}
#pragma pop

/* tu file ProcDrawAll */
#pragma push
#pragma force_active on
// the debug list of all processes, by priority
void ProcDrawAll(s32 UNUSED0, s32 UNUSED1, s32 UNUSED2) {
  s32 COLUMN = 1;
  s32 ROW = 0;
  s32 i;

  Gfx2DStateBegin();
  Gfx2DStateTransform(16.0f, 16.0f, 0.0f, 1.0f);
  Gfx2DStateEnd();
  for (i = 0; i < PROC_PRIORITIES; i++) {
    if (lbl_802B7FBC.FIRST[i]) {
      GXColor COLOR = {0xC0, 0xFF, 0xC0, 0xFF};
      DebugFontDrawLater(0, ROW * 8, COLOR, lbl_8028D7E0[i]);
      (*(void (*)(void *, s32 *, s32 *, s32))&(*(void (*)(void *, s32 *, s32 *, s32))&ProcDrawTree))(lbl_802B7FBC.FIRST[i], &COLUMN, &ROW, ROW++);
    }
  }
}
#pragma pop

/* tu file ProcDrawTree */
#pragma push
#pragma force_active on
// writes the names of a list of processes below each other, those below them further to the right: red when it holds its parent,
// grey when it is held, blue when it is frozen, with a star when something runs on every tick
void ProcDrawTree(Proc802B0BB8 *PROCESS, s32 *COLUMN, s32 *ROW) {
  GXColor COLOR;

  if (PROCESS->NEXT) {
    ProcDrawTree(PROCESS->NEXT, COLUMN, ROW);
  }
  PORT_GXCOLOR_ASSIGN_WORD(COLOR, 0xFFFFFFFF);
  (*COLUMN)++;
  if (PROCESS->FLAGS & PROC_HOLDS_PARENT) {
    PORT_GXCOLOR_ASSIGN_WORD(COLOR, 0xFFC0C0FF);
  }
  if (PROCESS->HOLD) {
    PORT_GXCOLOR_ASSIGN_WORD(COLOR, 0xA0A0A0FF);
  }
  if ((PROCESS->FLAGS & PROC_FOLLOWS_PARENT) && PROCESS->PARENT->HOLD) {
    PORT_GXCOLOR_ASSIGN_WORD(COLOR, 0xA0A0A0FF);
  }
  if (PROCESS->FREEZE) {
    PORT_GXCOLOR_ASSIGN_WORD(COLOR, 0x4040FFFF);
  }
  DebugFontDrawLater(*COLUMN * 8, *ROW * 8, COLOR, PROCESS->NAME);
  if (PROCESS->ONTICK) {
    char *NAME = PROCESS->NAME;
    char *END = NAME;
    while (*END++) {
    }
    {
      s32 LENGTH = END - NAME - 1;
      DebugFontDrawLater((LENGTH + *COLUMN + 2) * 8, *ROW * 8, COLOR, POOL_STRING80270A28(0x76, lbl_80270A8F + 0xf));
    }
  }
  (*ROW)++;
  if (PROCESS->CHILD) {
    ProcDrawTree(PROCESS->CHILD, COLUMN, ROW);
  }
  (*COLUMN)--;
}
#pragma pop

/* tu file ProcSetCommands */
#pragma push
#pragma force_active on
// gives the scripts more commands, for one of the numbers 1 to 7
void ProcSetCommands(s32 NUMBER, uptr TABLE) {
  lbl_802B7FDC.TABLES[NUMBER] = (Handler *)TABLE;
}
#pragma pop

/* tu file ProcHold */
#pragma push
#pragma force_active on
// makes a process stand still, those below it as well. it counts, and ProcUnhold takes one back
void ProcHold(Proc802B0BB8 *PROCESS) {
  PROCESS->HOLD++;
}
#pragma pop

/* tu file ProcUnhold */
#pragma push
#pragma force_active on
void ProcUnhold(Proc802B0BB8 *PROCESS) {
  PROCESS->HOLD--;
}
#pragma pop

/* tu file ProcIsFrozen */
#pragma push
#pragma force_active on
s32 ProcIsFrozen(Proc802B0BB8 *PROCESS) {
  return PROCESS->FREEZE;
}
#pragma pop

/* tu file ProcFreeze */
#pragma push
#pragma force_active on
// the same by another counter, for the outside
void ProcFreeze(Proc802B0BB8 *PROCESS) {
  PROCESS->FREEZE++;
}
#pragma pop

/* tu file ProcUnfreeze */
#pragma push
#pragma force_active on
void ProcUnfreeze(Proc802B0BB8 *PROCESS) {
  PROCESS->FREEZE--;
}
#pragma pop

/* tu file ProcForEachOfScript2 */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// calls a function with a value for every process of a script
void ProcForEachOfScript2(ProcWord *SCRIPT, void (*CALLBACK)(Proc802B0BB8 *, sptr), sptr VALUE) {
  Proc802B0BB8 *PROCESS;
  s32 i;
  for (i = 0, PROCESS = lbl_802B0BB8; i < PROC_COUNT; i++, PROCESS++) {
    if (PROCESS->START == SCRIPT) {
      CALLBACK(PROCESS, VALUE);
    }
  }
}
#pragma pop
// the functions are put out here, with the setting of this place
#pragma force_active on
