#ifndef GAME_FORGE_CATALOG_WINDOW_H
#define GAME_FORGE_CATALOG_WINDOW_H

// how many weapons a chapter's list (FSHOP_ITEMS_C01) has for each family, with gaps
#define FORGE_WARES 9

#ifdef __MWERKS__
#ifdef __cplusplus
#include "game/bases/item_grid_window.h"

// a weapon on sale: the item, and the message with its word
typedef struct ForgeWare {
  char *ITEM;
  char *LABEL;
} ForgeWare;

struct ForgeCatalogWindow : V8029B814 {
  s32 FAMILY;
  ForgeWare (*WARES)[FORGE_WARES];
};
#endif
#else
#include "game/item/item_record.h"
typedef struct ForgeCatalogWindow ForgeCatalogWindow;
typedef struct ForgeFamilyWindow ForgeFamilyWindow;

#ifdef __cplusplus
#include "game/bases/item_grid_window.h"

// what the two windows to pick from share
struct ForgeSelectionWindow : V8029B814 {
  using V8029B814::V8029B814;
  void V6() override;
};

// the weapons of one family
struct ForgeCatalogWindow : ForgeSelectionWindow {
  ForgeCatalogWindow(s32 FAMILY, s32 X, s32 Y, s32 W, s32 H, s32 LAYER);
  void V4(BasesListProc *) override;
  s16 V10_8029B844() const override;
  const ItemRec *selected() const;
  const char *name(s32 INDEX) const;
  const char *label(s32 INDEX) const;

  s32 FAMILY;
  const void *MODULE;
};

// swords, lances, axes, bows and magic
struct ForgeFamilyWindow : ForgeSelectionWindow {
  using ForgeSelectionWindow::ForgeSelectionWindow;
  void V4(BasesListProc *) override;
  s32 V8_80135E20() override;
  s16 V10_8029B844() const override;
};
#endif

PORT_C_BEGIN
ForgeCatalogWindow *ForgeCatalogConstruct(s32 FAMILY, s32 X, s32 Y, s32 W, s32 H, s32 LAYER);
ForgeFamilyWindow *ForgeFamiliesNew(s32 X, s32 Y, s32 W, s32 H, s32 LAYER);
PORT_C_END
#endif

#endif
