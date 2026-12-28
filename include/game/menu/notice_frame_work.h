// the two frames of moving light an event script can lay around a part of the picture, both called "E_NoticeFrame"
#ifndef GAME_NOTICE_FRAME_WORK_H
#define GAME_NOTICE_FRAME_WORK_H

#include "game/system/proc_view.h"
#include "game/gxcolor.h"

// how many colours the light runs through
#define NOTICE_COLORS 32

// a rectangle (lbl_80293AB0)
typedef struct NoticeFrameWork {
  GXColor *COLORS;
  s32 X;
  s32 Y;
  s32 WIDTH;
  s32 HEIGHT;
} NoticeFrameWork;

PROC_VIEW(NoticeFrameProc, NoticeFrameWork)
PORT_LAYOUT(NoticeFrameWorkLayout,
  PORT_OFFSET(NoticeFrameProc, W.COLORS) == 0x30 &&
  PORT_OFFSET(NoticeFrameProc, W.X) == 0x34 &&
  PORT_OFFSET(NoticeFrameProc, W.Y) == 0x38 &&
  PORT_OFFSET(NoticeFrameProc, W.WIDTH) == 0x3c &&
  PORT_OFFSET(NoticeFrameProc, W.HEIGHT) == 0x40)

// a rectangle without one of its corners (lbl_80293ADC). the frame has two columns and two rows. L_SHAPED leaves out the right
// column of the upper row, otherwise the left column of the lower row is missing
typedef struct NoticeLFrameWork {
  GXColor *COLORS;
  s32 X;
  s32 Y;
  s32 LEFT_WIDTH;
  s32 RIGHT_WIDTH;
  s32 UPPER_HEIGHT;
  s32 LOWER_HEIGHT;
  u8 L_SHAPED;
} NoticeLFrameWork;

PROC_VIEW(NoticeLFrameProc, NoticeLFrameWork)
PORT_LAYOUT(NoticeLFrameWorkLayout,
  PORT_OFFSET(NoticeLFrameProc, W.COLORS) == 0x30 &&
  PORT_OFFSET(NoticeLFrameProc, W.X) == 0x34 &&
  PORT_OFFSET(NoticeLFrameProc, W.Y) == 0x38 &&
  PORT_OFFSET(NoticeLFrameProc, W.LEFT_WIDTH) == 0x3c &&
  PORT_OFFSET(NoticeLFrameProc, W.RIGHT_WIDTH) == 0x40 &&
  PORT_OFFSET(NoticeLFrameProc, W.UPPER_HEIGHT) == 0x44 &&
  PORT_OFFSET(NoticeLFrameProc, W.LOWER_HEIGHT) == 0x48 &&
  PORT_OFFSET(NoticeLFrameProc, W.L_SHAPED) == 0x4c)

#endif
