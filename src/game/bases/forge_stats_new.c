#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/item/item_slot.h"
#include "game/bases/forge_stats_vtbl.h"

#ifdef __MWERKS__
#pragma cplusplus on
#include "game/bases/forge_item_window.h"

extern "C" {
void *__ct__9V8029B814Flllll(void *WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER);

// the constructor of the window with the four stats of the forge. the host has it in forge_lists.c
ForgeItemWindow *ForgeStatsNew(ForgeItemWindow *WINDOW, s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 LAYER) {
  __ct__9V8029B814Flllll(WINDOW, X, Y, WIDTH, HEIGHT, LAYER);
  *(void **)WINDOW = lbl_8029B760;
  WINDOW->MODE = FORGE_PICKS_ROW;
  WINDOW->EDITING = 1;
  ItemSlotConstruct(&WINDOW->ITEM);
  WINDOW->setInner(2, 8, (s16)(WINDOW->RIGHT - WINDOW->LEFT) - 2, (s16)(WINDOW->BOTTOM - WINDOW->TOP) - 8);
  return WINDOW;
}
}
#endif
