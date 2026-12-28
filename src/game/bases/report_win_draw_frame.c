#include "m2c/m2c_prelude.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/bases/bases_report_window.h"

// the board behind the report
extern "C" void ReportWinDrawFrame(Ctor801D6884 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  ReportBoardDraw(0, 0, 0x10);
}

#ifndef __MWERKS__
void Ctor801D6884::draw_frame(BasesListProc *OWNER) { ReportWinDrawFrame(this, OWNER); }
#endif
