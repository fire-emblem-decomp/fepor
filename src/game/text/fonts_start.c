#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/text_draw.h"

extern void *lbl_803753A8;

// makes the default font and keeps its file for drawing
void FontsStart(void) {
  FontInitDefault();
  lbl_803753A8 = FontGetCurrentFile();
}
