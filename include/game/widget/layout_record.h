// the ui layout manager LayoutConstruct constructs (address-based name, c++ only). it is a pointer list of the widgets
// it owns (List800E0A14) with two name strings and two flags added. LayoutDestroy is its destructor. the widgets
// reach it through their first field, which they use as the resource source for finding the layer and parent
#include "game/strraw.h"
#include "game/widget/widget_list.h"
#if defined(__cplusplus) && !defined(GAME_LAYOUT_RECORD_H_CPP)
#define GAME_LAYOUT_RECORD_H_CPP
#ifdef __MWERKS__
struct Layout800E8D50 : List800E0A14 {
  StrRaw PATH;          // the file it was read from
  s32 NEXT_LAYER;       // the number of the next layer without one
  s32 CONTEXT;          // handed to every draw slot
  s32 NEXT_DEPTH;       // counts up from 500 while it draws
  u8 PAD_USED;          // a list box has taken the pad in this tick
  u8 PAD2D[3];
  StrRaw MOTION_PREFIX; // its models only load the motions that start with this, empty for all
  u8 SHAKES;            // LayoutShake and LayoutEndShake work
  u8 CAMERA_ANIMATED;   // LayoutPlayCamera works
  u8 PAD3E[2];
  s32 BUFFER_SIZE;      // "buffSize" of a layout file that begins with a VBox
  s32 TICKS;              // ticks since it was made
  virtual ~Layout800E8D50();
  virtual s32 v10(void *LIST, const char *CLASS, s32 X);
  virtual void *v11(void *CONFIG);
  virtual s32 v12(const StrRaw *PATH);
  virtual void v13(s32 CONTEXT);  // updates the widgets
  virtual void v14();  // puts them in place
  virtual void v15();  // after the draw
  virtual void v16(s32 X, s32 Y);  // draws them, from the last to the first
};
#else
struct Rec800C9A50;
PORT_CPP_BEGIN
struct Layout800E8D50 : List800E0A14 {
  Layout800E8D50(s32 DRAW_CONTEXT, const StrRaw &FILE);
  virtual ~Layout800E8D50();
  virtual void v5(Widget800DFFEC *WIDGET);
  virtual s32 v10(List800E0A14 *RESULT, const char *KIND, const char *NAME);  // lists the widgets of a class, NAME may be NULL
  virtual Widget800DFFEC *v11(Rec800C9A50 *CONFIG);  // makes the widget an entry of the file describes
  virtual s32 v12(const StrRaw *FILE);  // reads a layout file and adds its widgets

  StrRaw PATH;
  s32 NEXT_LAYER;
  s32 CONTEXT;
  u8 PAD_USED;
  StrRaw MOTION_PREFIX;
  u8 SHAKES;
  u8 CAMERA_ANIMATED;
  s32 BUFFER_SIZE;
  s32 TICKS;

  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();
};
PORT_CPP_END
#endif
#endif
