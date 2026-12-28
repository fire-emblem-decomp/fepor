#ifndef INCLUDE_GAME_PROTO_MENU_COMMAND_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_MENU_COMMAND_FUNCTIONS_H

#include "game/system/proc_record.h"

PORT_C_BEGIN
u8 ProcCmdNextScene(Proc802B0BB8 *arg0);
u8 ProcCmdUnused209(Proc802B0BB8 *PROC);
u8 ProcCmdUnused208(Proc802B0BB8 *PROC);
u8 ProcCmdUnused207(Proc802B0BB8 *PROC);
u8 ProcCmdWaitForMapCamera(Proc802B0BB8 *PROC);
u8 ProcCmdShowCommand(Proc802B0BB8 *arg0);
u8 ProcCmdShowCommandText(Proc802B0BB8 *PROC);
u8 ProcCmdCallIfCancelled(Proc802B0BB8 *arg0);
u8 ProcCmdUnused203(Proc802B0BB8 *PROC);
u8 ProcCmdUnused202(Proc802B0BB8 *PROC);
u8 ProcCmdJumpIfCancelled(Proc802B0BB8 *arg0);
u8 ProcCmdJumpIfMind(Proc802B0BB8 *arg0);
PORT_C_END
#endif
