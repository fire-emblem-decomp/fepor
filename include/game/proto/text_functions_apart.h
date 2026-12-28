// the functions of src/game/text that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in text_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_TEXT_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_TEXT_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/text/font_file.h"
#ifdef __cplusplus
extern "C" {
#endif
void LanguagePath(char *PATH, const char *FOLDER, const char *FILE_NAME);
void *FontGetCurrentFile(void);
FontGlyph *FontFindLetter(const u8 *TEXT);
u8 *FontNextLetter(u8 *TEXT);
const char *FontGetLetter(const char *TEXT, u8 **PICTURE, s32 *U, s32 *V, s32 *ADVANCE);
#ifdef __cplusplus
}
#endif
#endif
