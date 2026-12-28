#ifndef GAME_FORGE_ITEM_WINDOW_H
#define GAME_FORGE_ITEM_WINDOW_H

#include "game/item/item_slot.h"

// the rows of the forge's stats. the last one ends the forging
typedef enum ForgeRow { FORGE_ATTACK, FORGE_HIT, FORGE_CRITICAL, FORGE_WEIGHT, FORGE_END } ForgeRow;
// what one step is worth. it is 1 for the attack, and 1 less for the weight
#define FORGE_HIT_STEP 5
#define FORGE_CRITICAL_STEP 3
// what up and down do, the MODE of the window
typedef enum ForgeMode { FORGE_PICKS_ROW, FORGE_CHANGES_STAT } ForgeMode;

typedef struct ForgeItemWindow ForgeItemWindow;
#ifdef __cplusplus
#include "game/bases/item_grid_window.h"

// the four stats of the weapon that is forged
struct ForgeItemWindow : V8029B814 {
  ForgeItemWindow(s32 X, s32 Y, s32 W, s32 H, s32 LAYER);
#ifndef __MWERKS__
  ~ForgeItemWindow() override;
  void V4(BasesListProc *) override;
  void V5(BasesListProc *) override;
  void V6() override;
  void V7(BasesListProc *) override;
  CtorSize V9_80135A54() const override;
  s16 V10_8029B844() const override;
  void V11_80135A00(s16 X, s16 Y, s16 W, s16 H, u8 MODE) override;
  void V12_80135988(BasesListProc *OWNER) override;
  const char *help() const;
#endif

  s32 MODE;
  u8 EDITING;
  // by ForgeRow, the steps away from the plain weapon and how far they can go
  s8 ADJUSTMENT[4];
  s8 UPPER[4];
  s8 LOWER[4];
  ItemSlot ITEM;
};
PORT_LAYOUT(ForgeItemWindowFields, PORT_OFFSET(ForgeItemWindow, MODE) == 0x4C &&
  PORT_OFFSET(ForgeItemWindow, ITEM) == 0x60)

extern "C" {
#ifndef __MWERKS__
ForgeItemWindow *ForgeStatsNew(s32 X, s32 Y, s32 W, s32 H, s32 LAYER);
#endif
// slots 11 and 12 of the native table: the row highlight and the frame with its row lines and End prompt
void ForgeStatDrawRowPanel(void *WINDOW, s16 X, s16 Y, s16 W, s16 H, s32 FOCUS);
void ForgeStatDrawFrame(ForgeItemWindow *WINDOW, BasesListProc *OWNER);
void ForgeStatSetItem(ForgeItemWindow *WINDOW, ItemSlot *ITEM);
}
#endif
#endif
