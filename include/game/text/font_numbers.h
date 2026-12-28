#ifndef GAME_FONT_NUMBERS_H
#define GAME_FONT_NUMBERS_H

// the fonts by number, "#F02" in a text switches to the talk font. -1 stands for the default where a function takes one
enum FontNumber {
  FONT_DEFAULT,
  FONT_FE,
  FONT_TALK,
  FONT_BIGKANA,
  FONT_ALPHA,
  FONTS
};

PORT_C_BEGIN
extern void *lbl_802B9300[FONTS];
PORT_C_END
#ifdef __cplusplus
extern "C" {
#endif
void *FontSetCurrent(void *FONT);
#ifdef __cplusplus
}
#endif

// switches to a font and gives the number of the one before, -1 when it is none of these
static inline s32 set_font(s32 NUMBER) {
  void *BEFORE;
  s32 i;
  if (NUMBER == -1) {
    NUMBER = FONT_DEFAULT;
  }
  BEFORE = FontSetCurrent(lbl_802B9300[NUMBER]);
  for (i = 0; i < FONTS; i++) {
    if (lbl_802B9300[i] == BEFORE) {
      return i;
    }
  }
  return -1;
}

#endif
