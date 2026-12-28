// the window of the forge that turns the model of the weapon around, its table is __vt__9V802A0350
#ifndef GAME_FORGE_PREVIEW_WINDOW_H
#define GAME_FORGE_PREVIEW_WINDOW_H
#include "game/item/item_slot.h"

#ifdef __cplusplus
#include "game/menu/ui_constructors.h"
#include "game/menu/window_point.h"

struct GNode;

struct V802A0350 : V8029C298 {
  V802A0350();
  virtual ~V802A0350();
  virtual void V8();
  // ForgePreviewDrawFrame, the frame
  virtual void V9(BasesListProc *OWNER);
  // ForgePreviewDrawModel, the model
  virtual void V10(BasesListProc *OWNER);
#ifndef __MWERKS__
  void V4(BasesListProc *OWNER) override;
#endif
  const ItemSlot *WEAPON;
  GNode *MODEL;
  u8 SHOW_FRAME;
  s16 MARGIN_X, MARGIN_Y;
  // the client area on the screen
  Pt8014071C CLIP_START, CLIP_END;
  // the packed file with the model
  void *FILE;
};
PORT_LAYOUT(ForgePreviewClassLayout, sizeof(V802A0350) == 0x58 && PORT_OFFSET(V802A0350, WEAPON) == 0x3C &&
  PORT_OFFSET(V802A0350, MODEL) == 0x40 && PORT_OFFSET(V802A0350, FILE) == 0x54)

extern "C" void ForgePreviewSetWeapon(V802A0350 *WINDOW, const ItemSlot *SLOT);
#endif

#endif
