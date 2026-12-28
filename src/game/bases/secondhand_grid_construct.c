#include "m2c/m2c_prelude.h"
#include "game/bases/secondhand_grid_vtbl.h"
#include "game/bases/item_grid_record.h"
#include "game/proto/bases_functions.h"
#ifdef __MWERKS__
void *ItemListConstruct(Win8017B60C *GRID, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);

// the constructor of the secondhand shop's list, an item list with tabs and prices. the host has the class
// SecondhandItemGridWindow
Win8017B60C *SecondhandGridConstruct(Win8017B60C *GRID, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER) {
  ItemListConstruct(GRID, X, Y, WIDTH, HEIGHT, LAYER);
  GRID->BASE.BASE.VT = lbl_8029C448;
  GRID->ITEMS_X = 12;
  GRID->ITEMS_Y = 0;
  GRID->VISIBLE_ROWS = (HEIGHT - (GRID->ITEMS_Y + 12)) / 32;
  return GRID;
}
#endif
