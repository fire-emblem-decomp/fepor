#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/decode_jobs.h"

#ifndef PORT_GAME_SDK
OSThreadQueue lbl_803753D8[1];
Job802AF6A0 lbl_802AF6A0[DECODE_JOBS];
s8 lbl_803753D0;
s8 lbl_803753D1;
#endif
#ifdef PORT_GAME_SDK
void OSWakeupThread(void *);
#endif

// has data unpacked, DONE is called from the other thread
void DecodeRequest(char *PACKED, char *UNPACKED, DecodeJobCallback DONE, void *CONTEXT) {
#ifdef PORT_AURORA
  BOOL INTERRUPTS = OSDisableInterrupts();
#endif
  s8 INDEX = lbl_803753D1;
  lbl_802AF6A0[INDEX].PACKED = PACKED;
  lbl_802AF6A0[INDEX].UNPACKED = UNPACKED;
  lbl_802AF6A0[INDEX].DONE = DONE;
  lbl_802AF6A0[INDEX].CONTEXT = CONTEXT;
  lbl_803753D1 = (INDEX + 1) & (DECODE_JOBS - 1);
  OSWakeupThread(lbl_803753D8);
#ifdef PORT_AURORA
  OSRestoreInterrupts(INTERRUPTS);
#endif
}
