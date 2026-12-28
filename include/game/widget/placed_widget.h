// the ui widget class PlacedWidgetConstruct constructs (address-based name): the widget base plus the "pos" and "rgba" keys of
// its layout entry. the desktop class (desktop_widget.h) and the rect class (rect_widget.h) extend it
#ifndef GAME_PLACED_WIDGET_H
#define GAME_PLACED_WIDGET_H
#include "game/widget/widget_record.h"
#ifndef __MWERKS__
#include "game/rect32.h"
#endif

// the members the class adds to the base, one list for the host class, the struct and the flattened views
#define WIDGET800E3540_OWN \
  s32 F44;  /* 0x44 its depth among the 2d draws, the layout counts it up while it draws */ \
  s32 X;    /* 0x48 first value of "pos" */ \
  s32 Y;    /* 0x4C second value of "pos" */ \
  /* 0x50 "rgba", the gauge draw reads the bytes unsigned */ \
  union { s8 R; u8 UR; }; \
  union { s8 G; u8 UG; }; \
  union { s8 B; u8 UB; }; \
  union { s8 A; u8 UA; };

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Point800E3540 { s32 X, Y; };

struct Widget800E3540 : Widget800DFFEC {
  Widget800E3540(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual void v5(void *CONTEXT);
  virtual void v6(s32 X, s32 Y, const StrRaw *TEXT, u8 SHADOW, u8 FONT, f32 SIZE);  // draws text
  virtual void v7(Rect32 RECT, s32 R, s32 G, s32 B, s32 A);  // fills a rectangle
  virtual void v8(const Point800E3540 *POSITION);  // position
  virtual void v9(s32 X, s32 Y);  // position
  virtual Point800E3540 v10();  // where it is
  virtual void v11(s8 R, s8 G, s8 B, s8 A);  // colour
  WIDGET800E3540_OWN
};
PORT_CPP_END
#else
// the base members are also named directly, the union overlays them on BASE
typedef struct Widget800E3540 {
#ifdef __cplusplus
  Widget800DFFEC BASE;
#else
  union {
    Widget800DFFEC BASE;
    struct { WIDGET800DFFEC_OWN };
  };
#endif
  WIDGET800E3540_OWN
} Widget800E3540;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Widget800E3540SizeCheck, sizeof(Widget800E3540) == 0x54)
#endif

#ifndef __MWERKS__
#include "game/rect32.h"
PORT_C_BEGIN
void WidgetFillRect(Widget800E3540 *WIDGET, Rect32 RECT, s32 R, s32 G, s32 B, s32 A);
void WidgetDrawText(Widget800E3540 *WIDGET, s32 X, s32 Y, const StrRaw *TEXT, u8 SHADOW, u8 FONT, f32 SIZE);
PORT_C_END
#endif
#endif
