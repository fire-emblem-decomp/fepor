#ifndef GAME_KOUHO_OWNER_H
#define GAME_KOUHO_OWNER_H

#include "game/map/kouho_selector_work.h"
#include "game/item/item_slot.h"

// the owner of a target selector (E_KouhoSelector, KouhoSelectorOpen)
struct Obj8002F0B0 {
  // since the cursor came to its target
  s32 TICKS;
  virtual void v0(s32 *X, s32 *Y, s32 *ALPHA) = 0;  // how the window about the target comes in
  virtual void v1(void *CURSOR) = 0;  // opens
  virtual void v2(void *CURSOR) = 0;  // closes
  virtual u8 v3(void *CURSOR) = 0;  // a pressed, answers with MENU_CLOSE and the others
  virtual u8 v4(void *CURSOR) = 0;  // b pressed
  virtual void v5(void *CURSOR) = 0;  // the cursor came to another tile
  virtual void v6() = 0;
  virtual void v7(void *CURSOR) = 0;  // moves the cursor
  virtual void v8(void *CURSOR) = 0;  // every tick, shows the cursor
  virtual void v9(void *CURSOR) = 0;  // draws
  virtual char *v10() = 0;  // the sound of a
  s32 PAD8;
};

// a selector that shows the forecast of an attack
struct AttackKouhoSelector : Obj8002F0B0 {
  virtual ItemSlot *v11() = 0;  // the weapon of the attack
};

// the selector of a healing staff, with the hp the staff gives back
struct HealKouhoSelector : Obj8002F0B0 {
  s32 HEAL;
};

PORT_C_BEGIN
void TargetSelectClose(void *OWNER, KouhoSelectorProc *SELECTOR);
void TargetSelectMoveCursor(Obj8002F0B0 *OWNER, KouhoSelectorProc *SELECTOR);
PORT_C_END

#endif
