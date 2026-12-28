#ifndef GAME_PROC_RECORD_H
#define GAME_PROC_RECORD_H

#include "m2c/m2c_prelude.h"

// the process (task) record (address-based name): 256 of them in the pool at 0x802B0BB8, 0x70 bytes each.
// a process runs a script (proc_commands.h) one command per handler call until a handler
// returns 0, then its callbacks. offsets and widths are verified from proc.c
// the root of each of the 8 layers is lbl_802B7FBC[LAYER], children hang off their parent
//
// 0x00 to 0x2E is the common header. 0x2F to 0x6F is a work area that each kind of process lays out for
// itself (callers keep their own struct views of it, some start with a working-data pointer at 0x30)
// one script word, the unit of START, PC and the command length nibble. u32 under mwcc, pointer width on a
// host so a word can hold a callback, string or record address as well as a packed command
typedef uptr ProcWord;

typedef struct Proc802B0BB8 Proc802B0BB8;
struct Proc802B0BB8 {
  ProcWord *START;                  // 0x00 script start, 0 marks a free record
  ProcWord *PC;                     // 0x04 current command, advanced in words
  void (*ONKILL)(Proc802B0BB8 *);   // 0x08 called when the process ends (ProcEndTree)
  void (*ONTICK)(Proc802B0BB8 *);   // 0x0C called every update after the script runs (ProcUpdateList)
  void (*WAIT)(Proc802B0BB8 *);     // 0x10 while set it runs instead of the script, 0 resumes the script
  char *NAME;                       // 0x14 debug name, shown by ProcDrawTree
  Proc802B0BB8 *PARENT;             // 0x18 parent process, or the layer number (below 8) for a root
  Proc802B0BB8 *CHILD;              // 0x1C first child (ProcEnd unlinks through it)
  Proc802B0BB8 *PREV;               // 0x20 previous sibling
  Proc802B0BB8 *NEXT;               // 0x24 next sibling
  s16 TIMER;                        // 0x28 frames left for WAIT, negative when unused
  u8 LABEL;                         // 0x2A the last label the script passed, 0xFF when created
  u8 LAYER;                         // 0x2B layer number, a child inherits it
  u8 FLAGS;                         // 0x2C 1 destroyed or skip the rest of the update, 2 holds the parent (HOLD),
                                    // 4 follows the parent's HOLD, 8 being created, 0x10 may be ended when no record is free
  u8 HOLD;                          // 0x2D script and update stop while it is non-zero, children raise the parent's
  u8 FREEZE;                        // 0x2E same effect as HOLD, raised and lowered by outside callers
  u8 PAD2F;
#if defined(__MWERKS__) || defined(PORT_HOST32)
  u8 WORK[0x40];                    // 0x30 per-kind work area
#else
  u8 WORK[0x80];                    // the largest kind's record needs 0x80 once its pointers grow (t2i)
#endif
};

PORT_LAYOUT(Proc802B0BB8SizeCheck, sizeof(Proc802B0BB8) == 0x70)

#endif
