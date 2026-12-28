// makes the help line of a screen of the base. needs c++ mode
#ifndef GAME_ADD_HELP_LINE_H
#define GAME_ADD_HELP_LINE_H
#include "game/bases/help_line.h"
#ifdef __MWERKS__
#include "game/proto/tex_db.h"
extern "C" {
void *__nw__FUl(u32 SIZE);
u32 strlen(const char *TEXT);
}
#endif

// adds the line to a screen, still empty
static inline void add_help_line(BasesListProc *PROC, s16 LAYER) {
#ifdef __MWERKS__
  V8029DD78 *HELP = (V8029DD78 *)__nw__FUl(sizeof(V8029DD78));
  if (HELP != NULL) {
    init_help_line(HELP, LAYER);
  }
  HELP->ID = HELP_LINE_ID;
  HELP->ALIGN = LABEL_CENTER;
  StrAssignChars(&HELP->LABEL, (sptr)"", strlen(""));
  HELP->DRAW_FLAGS |= 0x10;
  HELP->STYLE = 1;
  WindowAdd(PROC, HELP);
#else
  WindowAdd(PROC, new BasesHelpWindow(LAYER, 1.0f));
#endif
}
#endif
