#ifndef GAME_ICON_COLOR_H
#define GAME_ICON_COLOR_H

typedef union Col802FA7E8 {
  struct {
    u8 r, g, b, a;
  } c;
  u32 w;
} Col802FA7E8;

PORT_LAYOUT(IconColorNativeSize, sizeof(Col802FA7E8) == 4)

PORT_C_BEGIN
extern const Col802FA7E8 lbl_8037A938;
PORT_C_END

#endif
