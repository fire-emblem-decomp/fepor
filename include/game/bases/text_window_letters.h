// the letters of the text window in string_editor_windows.h
#ifndef GAME_TEXT_WINDOW_LETTERS_H
#define GAME_TEXT_WINDOW_LETTERS_H

// one letter, two bytes for a shift-jis one. W is 0 behind the last one
typedef union Char802A28F0 {
  u8 C[4];
  u32 W;
} Char802A28F0;

// how many the player can enter, and room for the end
#define TEXT_LETTERS 12
#define TEXT_CELLS (TEXT_LETTERS + 1)

// the space for each letter, for the icon before them, and around both
#define TEXT_LETTER_WIDTH 0x16
#define TEXT_ICON_WIDTH 0x18
#define TEXT_MARGIN_X 0x10
#define TEXT_MARGIN_Y 8
#define TEXT_HEIGHT 0x20
#endif
