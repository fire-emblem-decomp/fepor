// the desktop widget class ChildWindowConstruct constructs (address-based name, "desktop" is the factory name): the pos and
// colour widget plus a parent found through the "parentClass" and "parent" keys, the "size" key and a child list.
// the button and combobox widgets (button_widget.h, drop_box_record.h) extend it
#ifndef GAME_DESKTOP_WIDGET_H
#define GAME_DESKTOP_WIDGET_H
#include "game/widget/placed_widget.h"

typedef struct Win800E4ED4 Win800E4ED4;

// the members the class adds to the pos widget, one list for the host class, the struct and the flattened views
#define WIN800E4ED4_FIELDS(CHILDREN_T) \
  s32 HOMEX;     /* 0x58 copy of X */ \
  s32 HOMEY;     /* 0x5C copy of Y */ \
  s32 W;         /* 0x60 first value of "size" */ \
  s32 H;         /* 0x64 second value */ \
  s32 TEXTX;     /* 0x68 text offset, ButtonDraw adds it to X (4 here) */ \
  s32 TEXTY;     /* 0x6C text offset added to Y (4 here) */ \
  u8 PAD70; \
  u8 PRESSED;    /* 0x71 the button went down on it (ChildWindowBeginPress) and is not up yet (ChildWindowEndPress) */ \
  u8 RELEASED; \
  u8 OVER;       /* the pointer is over it, a list box then listens to the pad */ \
  s32 PRESS_X;   /* 0x74 where the pointer was when the button went down */ \
  s32 PRESS_Y; \
  s32 PRESS_LEFT;     /* 0x7C HOMEX and HOMEY at that time. a list box keeps THUMB_Y in the second */ \
  s32 PRESS_SCROLL_Y; \
  s32 PLACE_X;   /* 0x84 among its siblings, -1 for every place. ChildWindowGetFront looks for the child whose place */ \
  s32 PLACE_Y;   /* is SHOWN_X and SHOWN_Y of the parent. nothing in the dol sets the four */ \
  s32 SHOWN_X; \
  s32 SHOWN_Y; \
  u8 PAD94[8]; \
  u8 FOCUSED;        /* 0x9C it has the focus, drawn in another colour */ \
  u8 PAD9D[3]; \
  CHILDREN_T CHILDREN;  /* 0xA0 created on demand by ChildWindowAddChild */ \
  s32 (*ON_CLICK)(Win800E4ED4 *, s32, s32);  /* 0xA4 called by ChildWindowEndPress after the virtual call, the result is ignored */ \
  s32 (*ON_HOLD)(Win800E4ED4 *, s32, s32);  /* 0xA8 second handler of the preview NEXT and PREVIOUS buttons, nothing in the dol calls it */
// parent widget at 0x54, null when the entry has none. CHILDREN names the c++ class List800E0A14 only in c++ mode
#define WIN800E4ED4_MEMBERS(CHILDREN_T) \
  Win800E4ED4 *PARENT; \
  WIN800E4ED4_FIELDS(CHILDREN_T)
#define WIN800E4ED4_OWN WIN800E4ED4_MEMBERS(void *)
// everything the class inherits and adds, for the records built on it that name the members directly
#define WIN800E4ED4_ALL WIDGET800DFFEC_OWN WIDGET800E3540_OWN WIN800E4ED4_OWN

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Win800E4ED4 : Widget800E3540 {
  Win800E4ED4(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Win800E4ED4();
  virtual void v0();  // follows its parent
  virtual void v5(void *CONTEXT);
  virtual void v8(const Point800E3540 *POSITION);
  virtual void v9(s32 X, s32 Y);  // position from the parent
  virtual void v12(s32 X, s32 Y);  // pressed
  virtual void v13(s32 X, s32 Y);  // dragged
  virtual void v14(s32 X, s32 Y);  // clicked, before CB
  virtual void v15(s32 X, s32 Y);  // the pointer is over it
  virtual void v16(s32 X, s32 Y);  // the pointer is not over it
  virtual Win800E4ED4 *v17(s32 X, s32 Y);  // the window under a point, a child before its parent
  virtual void v18(const Point800E3540 *POSITION);  // v17 with a point
  virtual Win800E4ED4 *v19();  // the child in front, itself without one
  virtual void v20(s32 X, s32 Y, u32 KEY);  // the pad, as buttons held, pressed and repeated
  void add_child(Win800E4ED4 *CHILD);
  WIN800E4ED4_MEMBERS(struct List800E0A14 *)
};
PORT_CPP_END
// a record derived from the window passed where the window is expected: the class converts, the struct names its base
#define WIN800E4ED4_BASE_OF(P) (P)
#else
// the inherited members are also named directly, the union overlays them on BASE
struct Win800E4ED4 {
#ifdef __cplusplus
  Widget800E3540 BASE;
  WIN800E4ED4_MEMBERS(struct List800E0A14 *)
#else
  union {
    Widget800E3540 BASE;
    struct { WIDGET800DFFEC_OWN WIDGET800E3540_OWN };
  };
  WIN800E4ED4_OWN
#endif
};
#define WIN800E4ED4_BASE_OF(P) (&(P)->BASE)
#endif

#ifdef __MWERKS__
#ifdef __cplusplus
// the slots of a widget and of a window for the calls under mwcc, what they do is written at the host classes
struct Win800E4ED4Input {
  u8 PREFIX[PORT_OFFSET(Widget800DFFEC, VT)];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3(s32 CONTEXT);
  virtual void v4(s32 FLAGS);
  virtual void v5(s32 CONTEXT);
  virtual void v6(s32 X, s32 Y, void *TEXT, s32 SHADOW, s32 FONT, f32 SIZE);
  virtual void v7();
  virtual void v8();
  virtual void v9(s32 X, s32 Y);
  virtual void v10();
  virtual void v11();
  virtual void v12(s32 X, s32 Y);
  virtual void v13(s32 X, s32 Y);
  virtual void v14(s32 X, s32 Y);
  virtual void v15(s32 X, s32 Y);
  virtual void v16(s32 X, s32 Y);
  virtual Win800E4ED4 *v17(s32 X, s32 Y);
};
#endif
PORT_LAYOUT(Win800E4ED4SizeCheck, sizeof(Win800E4ED4) == 0xAC)
#endif
#ifdef __MWERKS__
PORT_LAYOUT(Win800E4ED4MemberOffsets,
  PORT_OFFSET(Win800E4ED4, PARENT) == 0x54 &&
  PORT_OFFSET(Win800E4ED4, HOMEX) == 0x58 &&
  PORT_OFFSET(Win800E4ED4, HOMEY) == 0x5c &&
  PORT_OFFSET(Win800E4ED4, W) == 0x60 &&
  PORT_OFFSET(Win800E4ED4, PRESSED) == 0x71 &&
  PORT_OFFSET(Win800E4ED4, RELEASED) == 0x72 &&
  PORT_OFFSET(Win800E4ED4, PRESS_X) == 0x74 &&
  PORT_OFFSET(Win800E4ED4, PRESS_Y) == 0x78 &&
  PORT_OFFSET(Win800E4ED4, PRESS_LEFT) == 0x7c &&
  PORT_OFFSET(Win800E4ED4, PRESS_SCROLL_Y) == 0x80 &&
  PORT_OFFSET(Win800E4ED4, CHILDREN) == 0xa0 &&
  PORT_OFFSET(Win800E4ED4, ON_CLICK) == 0xa4)
// the inherited members named directly sit on the base (mwcc c++ mode has no anonymous structs, so c mode only)
#ifndef __cplusplus
PORT_LAYOUT(Win800E4ED4FlatOffsets,
  PORT_OFFSET(Win800E4ED4, RES) == 0x0 &&
  PORT_OFFSET(Win800E4ED4, X) == 0x48 &&
  PORT_OFFSET(Win800E4ED4, Y) == 0x4c &&
  PORT_OFFSET(Win800E4ED4, H) == 0x64 &&
  PORT_OFFSET(Win800E4ED4, OVER) == 0x73)
#endif
#endif
#if !defined(__MWERKS__) && !defined(__cplusplus)
PORT_LAYOUT(Win800E4ED4FlatBase,
  PORT_OFFSET(Win800E4ED4, RES) == PORT_OFFSET(Win800E4ED4, BASE.BASE.RES) &&
  PORT_OFFSET(Win800E4ED4, X) == PORT_OFFSET(Win800E4ED4, BASE.X) &&
  PORT_OFFSET(Win800E4ED4, Y) == PORT_OFFSET(Win800E4ED4, BASE.Y))
#endif

#endif
