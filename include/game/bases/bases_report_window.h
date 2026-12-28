#ifndef GAME_BASES_REPORT_WINDOW_H
#define GAME_BASES_REPORT_WINDOW_H
#include "game/menu/ui_constructors.h"

#define REPORT_ROW_HEIGHT 0x1C

// the report of the last chapter at the base: money, experience, the best unit, who joined and who fell. it scrolls by rows
struct Ctor801D6884 : V8029C298 {
  virtual ~Ctor801D6884();
#ifndef __MWERKS__
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();
  virtual void V4(BasesListProc *OWNER);
  void V7(BasesListProc *) override;
#endif
  virtual void V8();  // lays the window out
  virtual void draw_line(s16 Y);
  virtual void draw_frame(BasesListProc *OWNER);
  // the first column and the first row
  s16 TEXT_X, TEXT_Y;
  // how far the rows are moved, 0 or below
  s16 SCROLL;
  // the pixels a step still has to go, below 0 for one down
  f32 SLIDE;
  // the client area on the screen, the rows are cut off there
  Rect16 CLIP;
  V8029F5E0 UP_ARROW, DOWN_ARROW;
  Ctor801D6884(s32 X, s32 Y, s32 LAYER);
  s16 width() const { return CLIENT_RIGHT - CLIENT_LEFT; }
  s16 height() const { return CLIENT_BOTTOM - CLIENT_TOP; }
  // whether a row at Y shows, in part at least
  u8 is_visible(s16 Y) const {
    u8 VISIBLE = 0;
    if ((s16)(Y + REPORT_ROW_HEIGHT) > 0 && Y < height()) {
      VISIBLE = 1;
    }
    return VISIBLE;
  }
};

PORT_LAYOUT(Ctor801D6884Layout, sizeof(Ctor801D6884) == 0xA0 &&
  PORT_OFFSET(Ctor801D6884, TEXT_X) == 0x3C && PORT_OFFSET(Ctor801D6884, SLIDE) == 0x44 && PORT_OFFSET(Ctor801D6884, CLIP) == 0x48 &&
  PORT_OFFSET(Ctor801D6884, UP_ARROW) == 0x50 && PORT_OFFSET(Ctor801D6884, DOWN_ARROW) == 0x78)

#endif
