#ifndef GAME_TRADE_CELLS_H
#define GAME_TRADE_CELLS_H

// the slots of the trade screen, eight for each of the two units. one shared type keeps direct field reads when the
// files are merged into one tu (a cast through a pointer changes the code)
#include "game/item/item_slot.h"
typedef ItemSlot CellRef;

typedef struct Cell {
  // where its item is drawn
  s16 X;
  s16 Y;
  CellRef REF;
  // the hand can go there
  u8 ACTIVE;
  u8 PADD[3];
} Cell;
PORT_LAYOUT(CellNativeSize, sizeof(Cell) == 0x10)

extern Cell TRADE_CELLS[2][8];

#endif
