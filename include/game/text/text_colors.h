// the colours text is drawn in, the index into the table at 0x802A01B0 that TextColorGet takes. "#C0b" in a text switches to
// colour 0x0B
#ifndef GAME_TEXT_COLORS_H
#define GAME_TEXT_COLORS_H

typedef enum TextColor {
  TEXT_GREY,
  TEXT_WHITE,
  TEXT_BLACK,
  TEXT_PINK,
  TEXT_GREEN,
  TEXT_BLUE,
  TEXT_YELLOW,
  TEXT_CYAN,
  TEXT_BROWN,
  // the titles in the unit window
  TEXT_STEEL_BLUE,
  TEXT_MID_GREEN,
  TEXT_RED,
  TEXT_DARK_GREEN,
  // the names in the log of the conversations
  TEXT_LOG_NAME = 0x0D,
  // the brown again, for the labels in the windows of the base
  TEXT_LABEL = 0x0F,
  TEXT_GOLD = 0x10,
  // the pink and the gold again: the skills of a class, and other skills that take no capacity
  TEXT_CLASS_SKILL = 0x11,
  TEXT_FREE_SKILL = 0x12,
  // these three go between a darker and a lighter green all the time, the second one from the darkest
  TEXT_GREEN_PULSING = 0x13,
  TEXT_DEEP_GREEN_PULSING = 0x14,
  // the names of the groups in the guide
  TEXT_TEAL = 0x15,
  TEXT_DARK_TEAL = 0x16,
  TEXT_DARK_GREEN_PULSING = 0x22
} TextColor;

#endif
