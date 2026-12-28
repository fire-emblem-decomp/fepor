// the caption widget class CaptionCreate constructs (address-based name): the window widget plus the "text", "nega",
// "center" and "size" keys of its layout entry. it sets the window's width from the text length
#ifndef GAME_CAPTION_WIDGET_H
#define GAME_CAPTION_WIDGET_H
#include "game/widget/desktop_widget.h"

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget800DBB84 : Win800E4ED4 {
  Widget800DBB84(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Widget800DBB84();
  virtual void v3(void *CONTEXT);
#else
typedef struct Widget800DBB84 {
  Win800E4ED4 BASE;
#endif
  StrRaw TEXT;  // 0xAC "text"
  u8 NEGA;      // 0xB8 "nega", set when its first value is not zero
  u8 CENTER;    // 0xB9 "center", the same
  u8 PADBA[2];
  s32 SIZE;     // 0xBC "size", 0x10 when the key is zero
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Widget800DBB84;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Widget800DBB84SizeCheck, sizeof(Widget800DBB84) == 0xC0)
#endif
#endif
