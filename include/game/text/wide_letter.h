// texts are shift-jis, where a letter has one byte or two
#ifndef GAME_WIDE_LETTER_H
#define GAME_WIDE_LETTER_H

// whether two bytes of a shift-jis text are one letter
static inline u8 is_wide_letter(const u8 *TEXT) {
  // rule: bytes begin classify shift-jis lead and trail bytes
  if (((TEXT[0] >= 0x81 && TEXT[0] <= 0x9F) || (TEXT[0] >= 0xE0 && TEXT[0] <= 0xFC)) &&
      ((TEXT[1] >= 0x40 && TEXT[1] <= 0x7E) || (TEXT[1] >= 0x80 && TEXT[1] <= 0xFC))) {
    return 1;
  }
  // rule: bytes end
  return 0;
}

#endif
