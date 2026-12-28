#ifndef GAME_MAP_PICTURE_VIEW_H
#define GAME_MAP_PICTURE_VIEW_H

PORT_C_BEGIN
extern const f32 lbl_80377210;
PORT_C_END

// the copy-to-texture view built by MapPictureOpen (0x20 bytes). x and y are the origin, w and h
// the visible area scaled to the texture aspect, texW and texH the texture size and buf the
// texture buffer. field meanings are inferred from the callers
typedef struct View80375548 {
  f32 x;
  f32 y;
  f32 w;
  f32 h;
  f32 texW;
  f32 texH;
  u8 pad18[4];
  void *buf;
} View80375548;

PORT_C_BEGIN
extern View80375548 *lbl_80375548;
PORT_C_END

#endif
