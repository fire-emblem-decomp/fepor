#ifndef GAME_REPORT_WORK_H
#define GAME_REPORT_WORK_H

#include "game/system/proc_view.h"

struct ReportData;

typedef struct ReportWork {
  struct ReportData *DATA;
} ReportWork;

PROC_VIEW(ReportProc, ReportWork)
PORT_LAYOUT(ReportWorkLayout,
  PORT_OFFSET(ReportProc, W.DATA) == 0x30)

#endif
