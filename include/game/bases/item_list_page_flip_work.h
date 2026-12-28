#ifndef GAME_ITEM_LIST_PAGE_FLIP_WORK_H
#define GAME_ITEM_LIST_PAGE_FLIP_WORK_H

#include "game/bases/bases_work.h"

// the side the new page comes from
typedef enum PageFlip { FLIP_FROM_RIGHT, FLIP_FROM_LEFT, FLIP_FROM_BELOW, FLIP_FROM_ABOVE } PageFlip;

typedef struct ItemListPageFlipWork {
  // the grid is its only window
  BasesListWork CHILDREN;
  // counts from 0 while the old page goes out, and again while the new one comes in
  s16 FRAME;
  // the new page, and a PageFlip
  s32 PAGE;
  s32 DIRECTION;
} ItemListPageFlipWork;

PROC_VIEW(ItemListPageFlipProc, ItemListPageFlipWork)

#endif
