#ifndef GAME_WINDOW_SIZE_WORK_H
#define GAME_WINDOW_SIZE_WORK_H

#include "game/system/proc_view.h"
#include "game/menu/window_record.h"
struct V8029C298;
#include "game/bases/bases_work.h"
typedef struct BasesWindowSizePoint {
  s16 X;
  s16 Y;
} BasesWindowSizePoint;

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_C_BEGIN
void WindowResize(Proc802B0BB8 *OWNER, V8029C298 *WINDOW, const BasesWindowSizePoint &END, u8 BLOCKING);
void WindowSizeProcStart(Proc802B0BB8 *OWNER, V8029C298 *WINDOW, const BasesWindowSizePoint &END, u8 BLOCKING);
PORT_C_END
#endif

#endif
