// the texture widget class TextureConstruct constructs (address-based name, the factory calls it "texture"): the widget
// base plus a texture loaded from the "fileName" key with ".tpl" appended, a cell grid ("cellSize") and a source
// position ("srcPos")
#ifndef GAME_TEXTURE_WIDGET_H
#define GAME_TEXTURE_WIDGET_H
#include "game/widget/widget_record.h"

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget800E4084 : Widget800DFFEC {
  Widget800E4084(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Widget800E4084();
#else
typedef struct Widget800E4084 {
  Widget800DFFEC BASE;
#endif
  u8 PAD44[4];
  struct ResFixHdr *TEX;
  s32 W;      // 0x4C image width, copied from the first image
  s32 H;      // 0x50 image height
  s32 CELLW;  // 0x54 first value of "cellSize", the image width when zero
  s32 CELLH;  // 0x58 second value, the image height when zero
  s32 COLS;   // 0x5C W / CELLW
  s32 CELLS;  // 0x60 COLS * (H / CELLH)
  s32 SRCX;   // 0x64 first value of "srcPos"
  s32 SRCY;   // 0x68 second value
  s32 F6C;    // 0x6C 0x21 when "add" is set, 0x11 otherwise
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Widget800E4084;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Widget800E4084SizeCheck, sizeof(Widget800E4084) == 0x70)
#endif
#endif
