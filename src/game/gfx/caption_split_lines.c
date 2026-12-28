#include "m2c/m2c_prelude.h"
#include "game/gfx/movie_caption_work.h"
#include "game/proto/gfx_functions.h"

// takes the lines of a caption apart
void CaptionSplitLines(MovieCaptionProc *PROC) {
  s32 i;
  u32 j;
  u32 COUNT;
  s32 BREAKS;
  char *TEXT;
  char *LINE;
  s32 LENGTH;

  if (PROC->W.TEXT != NULL) {
    BREAKS = 0;
    for (j = 0; j < CAPTION_LINES; j++) PROC->W.LINES->LINES[j][0] = 0;
    for (TEXT = PROC->W.TEXT; *TEXT != 0; TEXT++) {
      if (*TEXT == '\n') BREAKS++;
    }
    COUNT = BREAKS + 1;
    PROC->W.LINES->COUNT = COUNT;
    LENGTH = 0;
    TEXT = PROC->W.TEXT;
    for (i = 0; i < COUNT; i++, TEXT++) {
      LINE = PROC->W.LINES->LINES[i];
      while (1) {
        switch (*TEXT) {
        case 0:
          LINE[LENGTH] = 0;
          return;
        case '\n':
          LINE[LENGTH] = 0;
          LENGTH = 0;
          break;
        default:
          LINE[LENGTH] = *TEXT;
          break;
        }
        if (*TEXT == '\n') break;
        TEXT++;
        LENGTH++;
      }
      LENGTH = 0;
    }
  }
}
