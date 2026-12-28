#ifdef __MWERKS__
#include "m2c/m2c_prelude.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/proto/text_draw.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gxcolor.h"
#pragma force_active off
#pragma push
#pragma cplusplus on
#include "game/menu/ui_constructors.h"
#include "game/menu/window_record_view.h"

extern "C" {

char *MessageGet(void *);
void Gfx2DStateBegin(void);
void Gfx2DStateSetCall(sptr arg0, void *arg1);
void Gfx2DCallSetClip(void *arg0, void *arg1);
void Gfx2DStateMoveDepth(f32 farg0);
void Gfx2DStateTexture(Gfx2DWords8 *arg0, u16 arg1);
void Gfx2DStateEnd(void);
void Gfx2DBeginDraw(u8 type);
void Gfx2DSetTextPosition(f32 farg0, f32 farg1);
void Gfx2DSetGXColor(u32 *arg0);
#ifdef __MWERKS__
void Gfx2DSetText(char *s);
#else
void Gfx2DSetText(const char *s);
#endif
void Gfx2DEndDraw(void);
void Gfx2DStateClearCall(void);

extern char lbl_802800F8[];
extern const f32 lbl_80378A88;
extern const f32 lbl_80378A8C;

static inline void set_clip(V8029C1E0 *WINDOW, s16 WIDTH, s16 HEIGHT) {
  WINDOW->P48.X = 0;
  WINDOW->P48.Y = 0;
  WINDOW->P4C.X = WIDTH;
  WINDOW->P4C.Y = HEIGHT;
}

#pragma push
#pragma force_active on
// draws the line in the middle of the box, cut off at its client area
void TextLineWindowDrawText(V8029C1E0 *WINDOW, BasesListProc *OWNER) {
  u32 COLOR;
  s16 X;
  s16 Y;
  char *LINE;
  s16 TEXT_WIDTH;
  s16 WIDTH;

  WINDOW->V3(OWNER);
  X = WINDOW->TEXT_X + 0;
  Y = WINDOW->TEXT_Y + 0;
  Y = (Y + (0x40 - TextLineHeight(-1, lbl_80378A88))) >> 1;
  LINE = WINDOW->TEXT != NULL ? MessageGet(WINDOW->TEXT) : lbl_802800F8;
  if (LINE != NULL) {
    TEXT_WIDTH = TextWidth(LINE, -1, lbl_80378A88);
    WIDTH = WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT;
    X = X + ((WIDTH - TEXT_WIDTH) >> 1);
    set_clip(WINDOW, WIDTH, WINDOW->CLIENT_BOTTOM - WINDOW->CLIENT_TOP);
    WindowToScreen(window_record(WINDOW), &WINDOW->P48, &WINDOW->P48);
    WindowToScreen(window_record(WINDOW), &WINDOW->P4C, &WINDOW->P4C);
    Gfx2DStateBegin();
#ifdef __MWERKS__
    Gfx2DStateSetCall((sptr)Gfx2DCallSetClip, &WINDOW->P48);
#else
    port_gfx2d_clip(&WINDOW->P48);
#endif
    Gfx2DStateMoveDepth(lbl_80378A8C);
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, (u16)(WINDOW->DRAW_FLAGS | 3));
    Gfx2DStateEnd();
    Gfx2DBeginDraw(6);
    Gfx2DSetTextPosition(X, Y);
    COLOR = PORT_GXCOLOR_TO_WORD(WINDOW->TEXT_COLOR);
    Gfx2DSetGXColor(&COLOR);
    Gfx2DSetText(LINE);
    Gfx2DEndDraw();
    Gfx2DStateBegin();
    Gfx2DStateClearCall();
    Gfx2DStateEnd();
  }
}
#pragma pop
}
#pragma pop
#endif
