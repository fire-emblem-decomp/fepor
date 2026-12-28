// the functions of src/game/system that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_SYSTEM_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_SYSTEM_FUNCTIONS_H
#include "m2c/port.h"
#include "game/rbnode.h"
#include "game/rect16.h"
#include "game/system/arena_heaps.h"
#include "game/system/database_tables.h"
#include "game/system/game_settings.h"
#include "game/system/pad_record.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
void GameStart(void);
void GameSetTrialMap(s32 TRIAL_MAP);
void GameGoToNextScene(void);
s32 GameGetNextScene(void);
void GameSetNextScene(s32 SCENE);
s32 MemCompareWords(void *FIRST, void *SECOND, u32 BYTES);
void MemFillWords(void *MEMORY, s32 VALUE, u32 BYTES);
void MemFillWords2(void *MEMORY, s32 VALUE, u32 BYTES);
void MemCopyWords(u32 *TO, u32 *FROM, u32 BYTES);
void MemCopyWords2(void *TO, void *FROM, u32 BYTES);
void DecodeInit(void);
void DecodeThread(void);
void DecodeRequest(char *PACKED, char *UNPACKED, void (*DONE)(void *, char *, char *), void *CONTEXT);
void RectMoveToOrigin(s16 *RECT);
s32 RectsTouch(Rect16 *FIRST, Rect16 *SECOND);
void TicksToClock(s64 TIME, u32 *HOURS, u32 *MINUTES, u32 *SECONDS);
void GameCountTick(void);
s64 GameGetTickLength(void);
u32 GameGetTicks(void);
s32 DecodedSize(u8 *PACKED);
u32 GetVisualRnd(void);
void SetVisualRnd(s32 SEED);
u8 RollAverage(s32 CHANCE);
u8 RollPercent(s32 CHANCE);
void SeedRnd(u32 SEED);
void ProcInitGameCommands(void);
void *AffinityGet(u8 AFFINITY);
Tbl8037548C *TerrainGet(u8 TERRAIN);
void *SkillGetBySID(const char *SID);
void *SkillGet(u8 SKILL);
void *ItemGetByIID(const char *IID);
void *ItemGetByIndex(s32 INDEX);
Unit802BB9C4Class *JobGetByJID(const char *JID);
sptr JobGetByIndex(s32 INDEX);
Unit802BB9C4Person *PersonGetByPID(const char *PID);
Unit802BB9C4Person *PersonGetByIndex(s32 INDEX);
void *ChapterGetByIndex(s32 INDEX);
void ItemsLoad(void);
void ItemConstruct(void *arg0);
void JobsLoad(void);
void PersonsLoad(void);
void DatabaseLoad(char *arg0);
f32 DataReadFloat(u8 **DATA);
u32 DataReadWord(u8 **DATA);
s32 DataReadCount(u8 **DATA);
u16 DataReadHalfword(u8 **DATA);
u8 DataReadByte(u8 **DATA);
void PadRumble(void *PAD, u8 UPDATES);
void PadUnlock(void *PAD, s32 MASK);
void PadLock(void *PAD, s32 MASK);
void PadForget(void *PAD, s32 MASK);
void PadReadButtons(Pad802F9918 *PAD);
Pad802F9918 *PadGet(s32 PORT);
void PadUpdate(void);
void PadInit(void);
void *ModuleLoadWithFlags(char *PATH, s32 FLAGS);
void *DiscListedFile(s32 INDEX);
s32 DiscCountListedFiles(void);
s32 DiscFreeListing(void);
Blk8032AB88 *ArenaAllocBlock(Heap8032AB88 *HEAP, s32 REQUEST);
void RbTreeRotateRight(RbNode *x, RbNode **root);
void RbTreeRotateLeft(RbNode *x, RbNode **root);
char *StrGetChar(void *TEXT, s32 INDEX);
void SettingsApply(Glb8033A708Settings *SETTINGS);
void SettingsReset(Glb8033A708Settings *SETTINGS);
s32 PadGetTrigger(const Pad802F9918 *PAD);
void AramDump(void);
void AramClear(void);
void AramInit(s32 SIZE);
void GameCheckReset(void);
void GameReset(void);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_SYSTEM_FUNCTIONS_H_CPP)
#define INCLUDE_GAME_PROTO_SYSTEM_FUNCTIONS_H_CPP
extern "C" {
f32 Ease(s32 TYPE, f32 FROM, f32 TO, f32 TIME, f32 LENGTH);
}
#endif
