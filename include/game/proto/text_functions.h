// the functions of src/game/text that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_TEXT_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_TEXT_FUNCTIONS_H
#include "m2c/port.h"
#include "game/gxcolor.h"
#include "game/text/font_file.h"
#ifdef __cplusplus
extern "C" {
#endif
void FontsStart(void);
void *FontGetFile(void);
void MessageSetVariable(s32 NUMBER, char *TEXT);
char *MessageSetVariableNumber(s32 NUMBER, s32 VALUE);
char *MessageGetFor(char *KEY, u8 FEMALE);
char *MessageGet(const char *KEY);
void TextDrawBigKana(f32 X, f32 Y, f32 Z, f32 SCALE, f32 SLANT, s32 SHADOW, s32 OUTLINE, s32 BRIGHTNESS, sptr TOP, sptr BOTTOM, sptr TEXT);
void TextDrawTalk(f32 X, f32 Y, f32 Z, f32 SCALE, f32 SLANT, s32 SHADOW, s32 OUTLINE, s32 BRIGHTNESS, sptr TOP, sptr BOTTOM, sptr TEXT);
void TextDrawDefault(f32 X, f32 Y, f32 Z, f32 SCALE, f32 SLANT, s32 SHADOW, s32 OUTLINE, s32 BRIGHTNESS, sptr TOP, sptr BOTTOM, sptr TEXT);
u8 FontLetterIsBelow(FontGlyph *LETTER, u16 CODE);
sptr FontGetCurrent(void);
void *FontSetCurrent(void *FONT);
const u8 *FontGetLetterAndWidth(const u8 *TEXT, void **PICTURE, s32 *U, s32 *V, s32 *ADVANCE, s32 *WIDTH);
s32 FontLoadDefault(s32 UNUSED_ARGUMENT);
s32 FontLineHeight(void);
u16 FontCellWidth(void);
s32 FontLetterAdvance(const u8 *TEXT);
s32 FontTakeLetter(const char **TEXT);
const char *FontSkipLetter(const char *TEXT, s32 *ADVANCE);
FontCtx *FontDestroy(FontCtx *FONT, s16 FREE);
void *FontConstruct(void *MEMORY);
FontGlyph *FontLowerBound(FontGlyph *FIRST, FontGlyph *END, u16 *CODE, FontLetterTest IS_BEFORE);
FontGlyph *FontLowerBoundWord(FontGlyph *FIRST, FontGlyph *END, const u32 *CODE, FontLetterTest IS_BEFORE);
void DiscMessageDraw(GXColor *COLOR, const char *TEXT, f32 LEFT, f32 TOP, f32 DEPTH, f32 SCALE);
s32 DiscMessageHeight(const char *TEXT);
s32 DiscMessageWidth(const char *TEXT);
#ifdef __cplusplus
}
#endif
#endif
