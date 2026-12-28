// the menu process views the menu units share. the menu process holds the ids of its item processes. c++ only, so a c unit
// includes it again after its first c++ pragma
#ifdef __cplusplus
#ifndef GAME_MENU_ITEM_AT_H
#define GAME_MENU_ITEM_AT_H
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/proto/proc.h"

// ProcByNumber returns the generic process record, and the item id table holds menu item processes. the macro keeps the
// index expression at the use, which mwcc needs where the inline function changes an add's operand order
#define MENU_ITEM_AT(MENU, INDEX) PROC_VIEW_OF(MenuItemProc, ProcByNumber((MENU)->W.ITEM_INDICES[INDEX]))
static inline MenuItemProc *menu_item_at(const MenuProc *MENU, s32 INDEX) {
  return MENU_ITEM_AT(MENU, INDEX);
}

// the item the cursor is on
static inline MenuItemProc *menu_cursor_item(MenuProc *MENU) {
  return MENU_ITEM_AT(MENU, MENU->W.CURSOR);
}

// the menu process kind starts with the generic process header, so its record is also the generic process record
static inline Proc802B0BB8 *menu_process(MenuProc *MENU) {
  return PROC_OF(MENU);
}

static inline const Proc802B0BB8 *menu_process(const MenuProc *MENU) {
  return PROC_OF(MENU);
}
#endif
#endif
