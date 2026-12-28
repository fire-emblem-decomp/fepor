#ifndef GAME_CTRL_INFO_COLORS_H
#define GAME_CTRL_INFO_COLORS_H

typedef struct Color8037A9F8 {
  u8 R;
  u8 G;
  u8 B;
  u8 A;
} Color8037A9F8;

// the strip under the button hints: clear black at the top, solid black at the bottom
PORT_C_BEGIN
extern const Color8037A9F8 lbl_8037A9F8;
extern const Color8037A9F8 lbl_8037A9FC;
extern const Color8037A9F8 lbl_80379130;
extern const Color8037A9F8 lbl_80379134;
PORT_C_END

#endif
