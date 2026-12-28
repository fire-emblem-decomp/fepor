#include "m2c/m2c_prelude.h"
#include "game/port_rng_trace.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#include "game/port_map_pace.h"
#include "game/port_pad.h"
#endif
#include "game/proto/system_functions.h"
#pragma use_lmw_stmw on
#include "game/system/pad_record.h"

#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
void PADClamp(PADStatus *);
void PADControlMotor(s32, u32);
u32 PADRead(PADStatus *);
s32 PADReset(u32);
#endif
extern u32 lbl_80271BC0[];

#ifdef PORT_AURORA
#define BUSCLK OS_BUS_CLOCK
#else
#define BUSCLK (*(u32 *)0x800000F8)
#endif

// a held button counts again after REPEAT_DELAY updates, then after every second one in rep and every fourth in trig
#define REPEAT_DELAY 12
#define FAST_REPEAT_UPDATES 2
#define SLOW_REPEAT_UPDATES 4

// reads the four controllers and works out what was pressed since the last update
void PadUpdate(void) {
  Pad802F9918 *CONTROLLER;
  u32 TO_RESET;
  s32 i;

  // at least 1000 microseconds after the last read
  while (((OSGetTime() - (s64)(((u64)lbl_803754E8 << 32) | lbl_803754EC)) * 8) / ((BUSCLK / 4) / 125000) < 1000) {
  }
  {
    s64 T = OSGetTime();
    lbl_803754EC = (u32)T;
    lbl_803754E8 = (u32)((u64)T >> 32);
  }
  TO_RESET = 0;
  for (i = 0; i < 4; i++) {
    PAD_RECORDS[i].raw = PAD_RECORDS[i].status->button;
  }
#ifdef FEPOR_RUNTIME
  fepor_rng_input_poll();
  fepor_poll_input();
#endif
  PADRead(PAD_STATUSES);
#ifdef FEPOR_RUNTIME
  fepor_pace_pad();
  fepor_pad_clamp(PAD_STATUSES);
#else
  PADClamp(PAD_STATUSES);
#endif
  for (i = 0; i < 4; i++) {
    switch (PAD_STATUSES[i].err) {
    // nothing new since the last read
    case PAD_ERROR_TRANSFER:
      break;
    case PAD_ERROR_NO_CONTROLLER:
      TO_RESET |= lbl_80271BC0[i];
    case 0:
    default:
      CONTROLLER = &PAD_RECORDS[i];
      CONTROLLER->prev = CONTROLLER->held;
      PadReadButtons(CONTROLLER);
      if (CONTROLLER->rumble) {
        CONTROLLER->rumble--;
        if (CONTROLLER->rumble == 0) {
          PADControlMotor(CONTROLLER->chan, 0);
        }
      }
      CONTROLLER->trig = CONTROLLER->rep = CONTROLLER->held & (CONTROLLER->prev ^ CONTROLLER->held);
      if (CONTROLLER->held && CONTROLLER->prev == CONTROLLER->held) {
        CONTROLLER->FAST_REPEAT--;
        CONTROLLER->SLOW_REPEAT--;
        if (CONTROLLER->FAST_REPEAT == 0) {
          CONTROLLER->rep = CONTROLLER->held;
          CONTROLLER->FAST_REPEAT = FAST_REPEAT_UPDATES;
        }
        if (CONTROLLER->SLOW_REPEAT == 0) {
          CONTROLLER->trig = CONTROLLER->held;
          CONTROLLER->SLOW_REPEAT = SLOW_REPEAT_UPDATES;
        }
      } else {
        CONTROLLER->FAST_REPEAT = CONTROLLER->SLOW_REPEAT = REPEAT_DELAY;
      }
      CONTROLLER->frames++;
      break;
    }
  }
  if (TO_RESET) {
    PADReset(TO_RESET);
  }
}
