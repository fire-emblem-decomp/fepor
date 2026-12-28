#include "m2c/m2c_prelude.h"
#include "game/system/decode_jobs.h"

#ifdef PORT_GAME_SDK
void OSInitThreadQueue(void *);
void *OSGetCurrentThread(void);
s32 OSCreateThread(void *, void *(*)(void *), void *, void *, u32, s32, u16);
s32 OSResumeThread(void *);
#endif
#ifdef PORT_AURORA
void DecodeThread(void);

static void *decode_thread(void *CONTEXT) {
  DecodeThread();
  return NULL;
}
#else
void *DecodeThread(void *);
#endif

#ifdef PORT_GAME_SDK
extern u8 lbl_802AF8A0[];
#else
OSThread lbl_802AF8A0[1];
#endif
#ifdef PORT_AURORA
PORT_ALIGNED(32, u8 lbl_802AFBB8[0x1000]);
void *lbl_803753D4;
#else
extern u8 lbl_802AFBB8[0x1000];
extern void *lbl_803753D4;
#endif

// starts the thread that unpacks files
void DecodeInit(void) {
  lbl_803753D1 = 0;
  lbl_803753D0 = 0;
  OSInitThreadQueue(lbl_803753D8);
  lbl_803753D4 = OSGetCurrentThread();
#ifdef PORT_AURORA
  OSCreateThread(lbl_802AF8A0, decode_thread, NULL, lbl_802AFBB8 + sizeof(lbl_802AFBB8), sizeof(lbl_802AFBB8), 0x10, 1);
#else
  OSCreateThread(lbl_802AF8A0, DecodeThread, 0, lbl_802AFBB8 + sizeof(lbl_802AFBB8), sizeof(lbl_802AFBB8), 0x10, 1);
#endif
  OSResumeThread(lbl_802AF8A0);
}
