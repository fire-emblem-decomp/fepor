#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/pad_record.h"

void SISetSamplingRate(u32);
#ifdef PORT_GAME_SDK
void PADInit(void);
void PADRecalibrate(u32);
#endif
#ifdef PORT_AURORA
PADStatus PAD_STATUSES[4];
#endif
#ifdef __MWERKS__
extern const u8 lbl_803770D8[4];
#else
extern const u8 lbl_803770D8;
extern const u8 lbl_803770D9[7];
#endif

// all four controllers
#define PAD_ALL_PORTS 0xF0000000

// starts the controllers. the first one is the player's
void PadInit(void) {
  s32 i;

  SISetSamplingRate(1);
  PADInit();
  for (i = 0; i < 4; i++) {
#ifdef __MWERKS__
    PAD_RECORDS[i].chan = lbl_803770D8[i];
#else
    PAD_RECORDS[i].chan = i ? lbl_803770D9[i - 1] : lbl_803770D8;
#endif
    PAD_RECORDS[i].status = &PAD_STATUSES[i];
    PAD_RECORDS[i].LOCKED = 0;
    PAD_RECORDS[i].rumble = 0;
  }
  PADRecalibrate(PAD_ALL_PORTS);
  lbl_803754EC = 0;
  lbl_803754E8 = 0;
  PLAYER_PAD = PAD_RECORDS;
}
