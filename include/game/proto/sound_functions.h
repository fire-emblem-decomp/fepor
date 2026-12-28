// the functions of src/game/sound that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_SOUND_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_SOUND_FUNCTIONS_H
#include "m2c/port.h"
#include "game/sound/disc_file.h"
#ifdef __cplusplus
extern "C" {
#endif
u8 SoundIsLoaded(void);
void SoundThread(void);
void SndOutputBlockDone(void);
void SndStreamsRead(void);
s32 DiscFileGetLength(void *FILE);
void DiscFileClose(void *FILE);
void DiscFileRead(void *FILE, void *BUFFER, s32 SIZE, s32 OFFSET, void *ON_DONE);
s32 DiscFileReadAndWait(void *FILE, void *BUFFER, u32 SIZE, s32 OFFSET);
File *DiscFileOpen(const char *PATH, u8 PRIORITY, u16 F94);
void DiscFileQueueMain(void);
void SortPointers(u8 **ENTRIES, u32 COUNT);
void UnitSoundsUnload(void);
void UnitSoundsLoad(u8 BANK);
s32 UnitSoundsLoaded(u8 BANK);
s32 UnitSoundsCountBanks(void);
s32 UnitSoundsPlay(void);
void SFXSlotInit(void *CHANNEL);
void ENVSlotInit(void *CHANNEL);
void BGMSlotInit(void *CHANNEL);
#ifdef __cplusplus
}
#endif
#endif
