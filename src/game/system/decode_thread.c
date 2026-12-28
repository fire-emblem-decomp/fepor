#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/decode_jobs.h"

#ifdef PORT_GAME_SDK
s32 OSDisableInterrupts(void);
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);
s32 OSRestoreInterrupts(s32);
void OSSleepThread(void *);
void OSWakeupThread(void *);
#endif

// the console sdk's lz77 (type 0x10): a byte of flags for each eight pieces, the highest first
static inline void decode(char *PACKED, char *UNPACKED) {
    char *START;
    char COPIED;
    s32 i;
    char *EARLIER;
    s8 BITS_LEFT;
    s32 SIZE;
    s32 LENGTH;
    s32 DISTANCE;
    s8 FLAGS;

    START = UNPACKED;
    BITS_LEFT = 0;
    if ((u8)*PACKED == 0x10) {
        // rule: bytes begin decode the lz10 header and flag stream
        SIZE = (u8)PACKED[1] + ((u8)PACKED[2] << 8);
        SIZE += (u8)PACKED[3] << 16;
        PACKED += 4;
        while (1) {
            if (SIZE == UNPACKED - START) {
                break;
            }
            if (BITS_LEFT == 0) {
                FLAGS = *PACKED++;
                BITS_LEFT = 8;
            }
            if (FLAGS >= 0) {
                // a byte as it is
                *UNPACKED++ = *PACKED++;
            } else {
                // 3 to 18 bytes again that came up to 4,096 bytes before
                DISTANCE = (u8)PACKED[0];
                LENGTH = ((DISTANCE >> 4) & 0xF) + 3;
                DISTANCE = (DISTANCE & 0xF) << 8;
                DISTANCE += (u8)PACKED[1];
                PACKED += 2;
                EARLIER = UNPACKED - DISTANCE - 1;
                for (i = 0; i < LENGTH; i++) {
                    COPIED = *EARLIER++;
                    *UNPACKED++ = COPIED;
                }
            }
            // rule: bytes end
            BITS_LEFT--;
            FLAGS = (s8)((u32)(s32)FLAGS << 1);
        }
    }
}

#pragma push
#pragma opt_lifetimes off
// the thread that unpacks files, one after the other
void DecodeThread(void) {
#ifdef PORT_AURORA
    for (;;) {
        BOOL INTERRUPTS = OSDisableInterrupts();
        while (lbl_803753D0 == lbl_803753D1) {
            OSSleepThread(lbl_803753D8);
        }
        Job802AF6A0 JOB = lbl_802AF6A0[lbl_803753D0];
        OSRestoreInterrupts(INTERRUPTS);
        decode(JOB.PACKED, JOB.UNPACKED);

        INTERRUPTS = OSDisableInterrupts();
        if (JOB.DONE != NULL) {
            OSDisableScheduler();
            JOB.DONE(JOB.CONTEXT, JOB.PACKED, JOB.UNPACKED);
            OSEnableScheduler();
        }
        lbl_803753D0 = (lbl_803753D0 + 1) & (DECODE_JOBS - 1);
        OSRestoreInterrupts(INTERRUPTS);
    }
#else
    s32 INTERRUPTS;
    Job802AF6A0 *FINISHED;

    for (;;) {
        while (lbl_803753D0 != lbl_803753D1) {
            {
                Job802AF6A0 *JOB = &lbl_802AF6A0[lbl_803753D0];
                decode(JOB->PACKED, JOB->UNPACKED);
            }
            if (lbl_802AF6A0[lbl_803753D0].DONE != NULL) {
                INTERRUPTS = OSDisableInterrupts();
                OSDisableScheduler();
                FINISHED = &lbl_802AF6A0[lbl_803753D0];
                FINISHED->DONE(FINISHED->CONTEXT, FINISHED->PACKED, FINISHED->UNPACKED);
                OSEnableScheduler();
                OSRestoreInterrupts(INTERRUPTS);
            }
            lbl_803753D0 = (lbl_803753D0 + 1) & (DECODE_JOBS - 1);
        }
        OSWakeupThread(lbl_803753D8);
        OSSleepThread(lbl_803753D8);
    }
#endif
}
#pragma pop
