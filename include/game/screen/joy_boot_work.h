// the process "E_JoyBoot", which sends a program (client.bin) to a game boy advance and asks it which game is in there. the link
// screen of joy_boot.c starts it and waits for its state
#ifndef GAME_JOY_BOOT_WORK_H
#define GAME_JOY_BOOT_WORK_H

#include "game/system/proc_view.h"

// STATE
#define JOY_BOOT_IDLE 0
#define JOY_BOOT_SEARCHING 1
#define JOY_BOOT_SENDING 2
#define JOY_BOOT_DONE 3
#define JOY_BOOT_FAILED 4

// RESULT until the program is there
#define JOY_BOOT_PENDING 2

typedef struct JoyBootWork {
  // the program and its size
  u8 *BUFFER;
  s32 SIZE;
  // the controller port with the game boy advance
  s32 CHANNEL;
  // what the transfer ended with, 0 when it worked
  u32 RESULT;
  // the last word that came back, at the end the four letters of the game's code
  PORT_BE32(u32) RESPONSE;
  // the word that is sent: a letter for the language, four times
  u32 COMMAND;
  // ticks since the last step
  s16 TIMER;
  // of the transfer, up to 100
  u8 PROGRESS;
  // of the port, the bits JSTAT_* of the gba library
  u8 STATUS;
  u8 STATE;
} JoyBootWork;

PROC_VIEW(JoyBootProc, JoyBootWork)

#endif
