#ifndef GAME_AUTO_CALL_WORK_H
#define GAME_AUTO_CALL_WORK_H

#include "game/system/proc_view.h"

typedef struct AutoCallWork {
  void (*CALL)(Proc802B0BB8 *);
} AutoCallWork;

PROC_VIEW(AutoCallProc, AutoCallWork)
PORT_LAYOUT(AutoCallWorkLayout,
  PORT_OFFSET(AutoCallProc, W.CALL) == 0x30)

#ifndef __MWERKS__
PORT_C_BEGIN
AutoCallProc *port_start_auto_call(Proc802B0BB8 *PARENT, void (*CALL)(Proc802B0BB8 *));
PORT_C_END
#endif

#endif
