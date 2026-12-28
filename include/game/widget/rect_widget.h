// the rect widget class RectWidgetConstruct constructs (address-based name): the pos and colour widget plus the "rect" and
// "deep" keys of its layout entry
#ifndef GAME_RECT_WIDGET_H
#define GAME_RECT_WIDGET_H
#include "game/widget/placed_widget.h"

typedef struct Quad800E30D0 {
  s32 A;
  s32 B;
  s32 C;
  s32 D;
} Quad800E30D0;

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget800E30D0 : Widget800E3540 {
  Widget800E30D0(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual void v3(void *CONTEXT);
#else
typedef struct Widget800E30D0 {
  Widget800E3540 BASE;
#endif
  Quad800E30D0 RECT;  // 0x54 "rect"
  u8 DEEP;            // 0x64 "deep", set when its first value is not zero
  u8 PAD65[3];
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Widget800E30D0;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Widget800E30D0SizeCheck, sizeof(Widget800E30D0) == 0x68)
#endif
#endif
