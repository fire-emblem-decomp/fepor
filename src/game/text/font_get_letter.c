#include "m2c/m2c_prelude.h"
#include "game/text/font_letters.h"
#include "game/proto/text_functions_apart.h"
#pragma use_lmw_stmw on

// the same without the width: the texture page of the first letter, its place there and how far it moves the pen
const char *FontGetLetter(const char *TEXT, u8 **PICTURE, s32 *U, s32 *V, s32 *ADVANCE) {
  FontCtx *FONT;
  const char *NEXT;
  u16 CODE;
  FontGlyph *LETTER;
  FontHdr *HEADER;

  FONT = CURRENT_FONT;
  CODE = read_letter(TEXT, &NEXT);
  LETTER = find_letter(FONT, CODE);
  *ADVANCE = LETTER->ADVANCE;
  HEADER = FONT->HEADER;
  *PICTURE = (u8 *)HEADER + HEADER->PAGES_AT + LETTER->PAGE * HEADER->PAGE_SIZE;
  *U = LETTER->U;
  *V = LETTER->V;
  return NEXT;
}
