// the functions of src/game/gfx that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_GFX_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_GFX_FUNCTIONS_H
#include "m2c/port.h"
#include "game/gfx/movie_caption_work.h"
#include "game/gfx/texture_palette.h"
#ifdef __cplusplus
extern "C" {
#endif
u32 DrawStateSum(void *STATES);
void CameraClearDrawLists(void *WHICH);
struct Cam80375590 *CameraGet(void);
void CameraSet(sptr arg0);
void *TexturesGetImage(void *TEXTURES, s32 INDEX);
void TexturesRelease(ResFixHdr *TEXTURES);
ResFixHdr *TexturesLoadWithFlags(char *PATH, u16 LOAD);
ResFixHdr *TexturesLoad(char *PATH);
void GXCacheZMode(u8 TEST, s32 COMPARE, u8 WRITE);
void GXCacheAlphaCompare(s32 COMPARE_0, u8 VALUE_0, s32 TOGETHER, s32 COMPARE_1, u8 VALUE_1);
void GXCacheZCompLoc(u8 BEFORE_TEXTURE);
void GXCacheForgetMatrix(void);
void GXCacheCurrentMtx(u32 MATRIX);
void *DemoGetFifo(void);
u8 TexturesHasPalette(void *TEXTURES, s32 INDEX);
void TexturesReleaseSlot(ResFixHdr **SLOT);
ResFixPair *TexturesGet(ResFixHdr *TEXTURES, s32 INDEX);
void TexturesLoadSlotWithFlags(ResFixHdr **SLOT, char *PATH, u16 LOAD);
void TexturesLoadSlot(ResFixHdr **SLOT, char *PATH);
void *DisplayGetBetterMode(void);
void *DisplayGetUsualMode(void);
void CaptionSplitLines(MovieCaptionProc *PROC);
void *PopDecodedAudioBuffer(s32 FLAGS);
void PushFreeAudioBuffer(void *BUFFER);
void THPGXRestore(void);
void THPMixAudio(s16 *DESTINATION, s16 *SOURCE, u32 SAMPLES);
void THPAudioCallback(void);
void THPPlayerDrawDone(void);
s32 THPPlayerGetAudioInfo(void *INFO);
s32 THPPlayerGetVideoInfo(void *INFO);
s32 THPPlayerDrawCurrentFrame(void *MODE, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT);
void THPPlayerStop(void);
s32 THPPlayerPlay(void);
void PushReadedBuffer2(void *BUFFER);
void *PopReadedBuffer2(void);
void PushFreeReadBuffer(void *BUFFER);
void *PopReadedBuffer(void);
void *PopDecodedTextureSet(s32 FLAGS);
void PushFreeTextureSet(void *TEXTURES);
#ifdef __cplusplus
}
#endif
#endif
