#include "m2c/m2c_prelude.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/bases/bases_report_window.h"
#include "game/gxcolor.h"

// the line under a row of the report
extern "C" void ReportWinDrawLine(Ctor801D6884 *WINDOW, s16 Y) {
  GXColor COLOR;
  s16 WIDTH = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
  s16 END_X = WIDTH - 0x10;
  COLOR.r = 0x80;
  COLOR.g = 0x78;
  COLOR.b = 0x50;
  COLOR.a = 0xE6;
  LineDraw(0x10, Y, END_X, Y, 0x10, &COLOR);
}

#ifndef __MWERKS__
void Ctor801D6884::draw_line(s16 Y) { ReportWinDrawLine(this, Y); }
#endif
