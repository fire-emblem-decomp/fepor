#ifndef GAME_MENU_COMMAND_HANDLERS_H
#define GAME_MENU_COMMAND_HANDLERS_H

#include "game/system/proc_record.h"

typedef u8 (*MenuScriptHandler80292AE8)(Proc802B0BB8 *);

PORT_C_BEGIN
extern MenuScriptHandler80292AE8 lbl_80292AE8[12];
PORT_C_END
#endif
