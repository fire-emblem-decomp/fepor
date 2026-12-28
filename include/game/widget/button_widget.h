// the button widget class ButtonConstruct constructs (address-based name): the desktop widget plus a text string ("text"
// key) and a flag ("current" key). ButtonDraw draws it
#ifndef GAME_BUTTON_WIDGET_H
#define GAME_BUTTON_WIDGET_H
#include "game/widget/desktop_widget.h"

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget800E90F4 : Win800E4ED4 {
  Widget800E90F4(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Widget800E90F4();
  virtual void v3(void *CONTEXT);
#else
typedef struct Widget800E90F4 {
  Win800E4ED4 BASE;
#endif
  StrRaw TEXT;  // 0xAC
  u8 CURRENT;   // 0xB8
  u8 PADB9[3];
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Widget800E90F4;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Widget800E90F4SizeCheck, sizeof(Widget800E90F4) == 0xBC)
#endif
#endif
