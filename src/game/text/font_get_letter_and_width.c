#include "m2c/m2c_prelude.h"
#include "game/text/font_letters.h"
#pragma use_lmw_stmw on

// what it takes to draw the first letter of a text: its texture page, its place there, how far it moves the pen, and the WIDTH
// of its cell, four fifths of a cell for a letter of one byte. gives where the text goes on
const u8 *FontGetLetterAndWidth(const u8 *TEXT, void **PICTURE, s32 *U, s32 *V, s32 *ADVANCE, s32 *WIDTH) {
  FontCtx *FONT;
  const char *NEXT;
  u16 CODE;
  FontGlyph *LETTER;
  FontHdr *HEADER;

  FONT = CURRENT_FONT;
  CODE = read_letter((const char *)TEXT, &NEXT);
  LETTER = find_letter(FONT, CODE);
  *ADVANCE = LETTER->ADVANCE;
  HEADER = FONT->HEADER;
  *PICTURE = (u8 *)HEADER + HEADER->PAGES_AT + LETTER->PAGE * HEADER->PAGE_SIZE;
  *U = LETTER->U;
  *V = LETTER->V;
  *WIDTH = (CURRENT_FONT->LETTER->CODE & 0xFF00) ? (f32)*ADVANCE : 0.8f * (s32)CURRENT_FONT->HEADER->CELL_WIDTH;
  return (const u8 *)NEXT;
}
