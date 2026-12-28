// how the font functions find a letter of the font that is set. for the small units of fonts only
#ifndef GAME_FONT_LETTERS_H
#define GAME_FONT_LETTERS_H

#include "game/text/missing_letter.h"
#include "game/text/font_file.h"
#include "game/proto/text_functions.h"
#include "game/text/wide_letter.h"

#define MISSING_LETTER 0x8199

// the code of the first letter of a text, two bytes in shift-jis
static inline u16 letter_code(const char *TEXT) {
  if (is_wide_letter((const u8 *)TEXT)) {
    return ((TEXT[0] << 8) & 0xFF00) | (TEXT[1] & 0xFF);
  }
  return (u8)TEXT[0];
}

// the same, NEXT is where the text goes on
static inline u16 read_letter(const char *TEXT, const char **NEXT) {
  if (is_wide_letter((const u8 *)TEXT)) {
    *NEXT = TEXT + 2;
    return ((TEXT[0] << 8) & 0xFF00) | (TEXT[1] & 0xFF);
  }
  *NEXT = TEXT + 1;
  return (u8)TEXT[0];
}

// goes to the letter of CODE in the font. a star stands for a code the font lacks, or its first letter when it lacks
// that too
static inline FontGlyph *find_letter(FontCtx *FONT, u16 CODE) {
  FontGlyph *FIRST;
  FontGlyph *END;
  if (FONT->LETTER->CODE != CODE) {
    FIRST = (FontGlyph *)((u8 *)FONT->HEADER + FONT->HEADER->LETTERS_AT);
    END = FIRST + FONT->COUNT;
    FONT->LETTER = FontLowerBound(FIRST, END, &CODE, FontLetterIsBelow);
    if (END == FONT->LETTER || FONT->LETTER->CODE != CODE) {
      FONT->LETTER = FontLowerBoundWord(FIRST, END, &lbl_80375120, FontLetterIsBelow);
      if (END == FONT->LETTER || FONT->LETTER->CODE != MISSING_LETTER) {
        FONT->LETTER = FIRST;
      }
    }
  }
  return FONT->LETTER;
}

#endif
