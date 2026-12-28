// the functions of src/game/bases that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in bases_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_BASES_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_BASES_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/bases/editor_window_names.h"
#ifdef __cplusplus
extern "C" {
#endif
#ifdef __MWERKS__
struct ForgeItemWindow *ForgeStatsNew(struct ForgeItemWindow *WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
#else
#include "game/bases/forge_item_window.h"
#endif
#ifdef __MWERKS__
void **ForgeFamiliesNew(void **WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);
#else

#endif
void EditorTextGet(Menu801D05F0 *WINDOW, char *TEXT);
void EditorTextSet(Menu801D05F0 *WINDOW, const char *TEXT);
s16 EditorButtonsGetKeyboard(const Win801D2650 *WINDOW);
Win801D2650 *EditorButtonsDestroy(Win801D2650 *WINDOW, s16 FLAGS);
#ifdef __cplusplus
}
#endif
#endif
