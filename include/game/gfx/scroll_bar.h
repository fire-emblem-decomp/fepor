#ifndef GAME_SCROLL_BAR_H
#define GAME_SCROLL_BAR_H

#include "game/gfx/scroll_arrow_record.h"

typedef struct TutorialScrollBar TutorialScrollBar;

typedef struct ScrollBarTable {
  void *HEADER[2];
  s32 (*INDEX[6])(void);
  TutorialScrollBar *(*DISPOSE)(TutorialScrollBar *, s16);
} ScrollBarTable;

// the base table has a zero word after the dispose slot
typedef struct ScrollBarBaseTable {
  ScrollBarTable TABLE;
  void *END;
} ScrollBarBaseTable;

struct TutorialScrollBar {
  struct ResFixHdr *TEXTURE;
  f32 X;
  f32 Y;
  f32 Z;
  s32 HEIGHT;
  s32 TOTAL;
  s32 VISIBLE;
  s32 POSITION;
  s32 PREVIOUS;
  Arrow80057BE4 *UP;
  Arrow80057BE4 *DOWN;
  const ScrollBarTable *VT;
};

#ifndef __MWERKS__
PORT_C_BEGIN
void ListBarDraw(TutorialScrollBar *BAR);
void ListBarSetArrows(TutorialScrollBar *BAR, u8 ENABLED);
PORT_C_END

static inline void port_scrollbar_delete(TutorialScrollBar *BAR) {
  if (BAR != NULL) {
    BAR->VT->DISPOSE(BAR, 1);
  }
}
#endif

#endif
