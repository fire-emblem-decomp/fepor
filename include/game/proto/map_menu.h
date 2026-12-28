#ifndef INCLUDE_GAME_PROTO_MAP_MENU_H
#define INCLUDE_GAME_PROTO_MAP_MENU_H

#include "game/system/proc_record.h"


PORT_C_BEGIN
char *DebugSaveLabel(void);
s32 DebugSavePick(struct Item80290FC8 *MODEL, Proc802B0BB8 *MENU);
u8 DebugSaveState(void);
PORT_C_END

#endif
