#ifndef GAME_RECT16_H
#define GAME_RECT16_H

// 16-bit rectangle in corner form (x0, y0, x1, y1), built zeroed with the size in x1, y1 by TutorialInit
typedef struct { s16 x0, y0, x1, y1; } Rect16;

PORT_C_BEGIN
extern Rect16 lbl_803765AC;
PORT_C_END
PORT_C_BEGIN
extern Rect16 lbl_803765BC;
PORT_C_END
PORT_C_BEGIN
extern Rect16 lbl_803765EC;
extern Rect16 lbl_803765B4;
extern Rect16 lbl_803765C4;
extern Rect16 lbl_803765CC;
extern Rect16 lbl_803765D4;
extern Rect16 lbl_803765DC;
extern Rect16 lbl_803765E4;
extern Rect16 lbl_803765F4;
extern Rect16 lbl_803765FC;
extern Rect16 lbl_80376604;
PORT_C_END
#endif
