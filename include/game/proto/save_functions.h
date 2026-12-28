// the functions of src/game/save that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_SAVE_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_SAVE_FUNCTIONS_H
#include "m2c/port.h"
#include "game/save/message_box.h"
#include "game/save/stream_name.h"
#include "game/save/stream_record.h"
#include "game/save/system_record.h"
#include "game/system/proc_record.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Proc802B0BB8;
struct FileMenuProc;
struct SaveSlot801E4640;
u32 Crc32(u32 *TABLE, u8 *BYTES, s32 LENGTH);
void Crc32Table(u32 *TABLE);
s32 StreamCheckTag(void *STREAM, void *TAG);
Stream8028E1BC *StreamOpenByName(Stream8028E1BC *STREAM, const char *NAME, s32 UNUSED);
void StreamGetBytes(void *STREAM, s32 COUNT, void *DESTINATION);
u64 StreamGetU64(Stream8017C2A4 *STREAM);
s32 StreamGetU32(Stream8017C2A4 *STREAM);
s32 StreamGetU16(Stream8017C2A4 *STREAM);
u8 StreamGetU8(void *STREAM);
void FileMenuOpenToSave(void *PARENT);
void FileMenuEnd(struct FileMenuProc *PROC);
void ChapterTitlesWait(Proc802B0BB8 *PROC);
u8 SaveGetSuspendedFile(const struct SaveSlot801E4640 *SAVE);
u8 SystemGetLastFile(const Sys8033BFB8 *RECORD);
u8 SystemGetLanguage(const Sys8033BFB8 *RECORD);
u8 SaveGetChapter(const struct SaveSlot801E4640 *SAVE);
void MessageBoxClear(MessageBox *BOX);
void MessageBoxSetAnswer(MessageBox *BOX, s32 ANSWER);
void MessageBoxClose(MessageBox *BOX);
void CardSweep(void *UNUSED, void *PARENT);
void CardSweepMakeSystem(struct Proc802B0BB8 *PROC);
void CardMakeFirstBlock(struct SaveSlot801E4640 *BLOCK);
void CardSweepCheckSystem(void *arg0);
s32 SaveIsThere(void *arg0);
void SaveUpdateStart(struct Proc802B0BB8 *PARENT);
#ifdef __cplusplus
}
#endif
#endif
