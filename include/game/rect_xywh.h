// 16-bit rectangle in origin and size form (address-based name), the scissor boxes the ui code hands to
// GXSetScissor. rect16.h has the corner form
#ifndef GAME_RECT_XYWH_H
#define GAME_RECT_XYWH_H
typedef struct RectXYWH16 {
  s16 x;
  s16 y;
  s16 w;
  s16 h;
} RectXYWH16;

PORT_C_BEGIN
extern RectXYWH16 lbl_8037653C;
extern RectXYWH16 lbl_80376548;
PORT_C_END
#endif
