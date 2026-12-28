#include "game/byte_pointer_vtbl.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/menu/order_menu_mode.h"
#include "game/native_vtbl.h"
#include "m2c/m2c_prelude.h"
#pragma push
#pragma cplusplus on
#include "game/menu/order_menu_items.h"
#pragma pop
#include "game/proto/Prim2D.h"
#include "game/proto/text_draw.h"
#include "game/proto/system_functions.h"
#include "game/menu/menu_vtables.h"
#include "game/ai/map_selection_work.h"
#include "game/proto/proc.h"
#include "game/proto/order_menu.h"
#include "game/proto/text_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/popup.h"
#include "game/proto/sound_manager.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_802826A0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "SFX_SYS_SELECT4";
  P[29] = "SFX_SYS_CANCEL1";
  P[30] = "JID_ARMOR";
  P[31] = "MMM_ORDER";
  P[32] = "MMM_DEMAND";
  P[33] = "DefaultMenu";
  P[34] = "SFX_SYS_MISS1";
  P[35] = "SFX_SYS_SELECT1";
  P[36] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[37] = "MM_OS";
  P[38] = "MM_DS";
  P[39] = "MH_OS";
  P[40] = "MH_DS";
  P[41] = "DefaultMenuItem";
  P[42] = "N/A";
  P[43] = "MM_OM";
  P[44] = "MM_DM";
  P[45] = "MH_OM";
  P[46] = "MH_DM";
  P[47] = "MM_ON";
  P[48] = "MM_DN";
  P[49] = "MH_ON";
  P[50] = "MH_DN";
  P[51] = "MM_DE";
  P[52] = "MH_DE";
  P[53] = "MM_OF";
  P[54] = "MH_OF";
  P[55] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
}

/* tu file OrderTileEnd */
/* tu file OrderTileUpdate */
/* tu file OrderTileInit */
/* tu file OrderMenuOpen */
/* tu file OrderMenuStaticInit */
/* tu file OrderMenuDepth */
/* tu file OrderMenuX */
/* tu file OrderMenuY */
/* tu file OrderMenuCancel */
/* tu file OrderMenuDraw */
#pragma push
/* tu file OrderTileEnd */
#pragma push
#pragma force_active on

#ifdef __MWERKS__
void BMSetCursor(void *, f32, f32);
#endif
PORT_C_BEGIN
void MoveLimitViewClose(void);
PORT_C_END
// the map after the tile for an order was picked: back to the unit that gives it
PORT_C_ENTRY void OrderTileEnd(void) {
  G802F99A8 *MIND = &lbl_802F99A8;
  BMSetCursor(&lbl_8033A708, MIND->X, MIND->Y);
  MoveLimitViewClose();
}
#pragma pop

/* tu file OrderTileUpdate */
#pragma push
// lbzu needs the addi to keep an object alias. the map extern must be over 0x10000 bytes so the addis offset stays in bounds, otherwise add propagation folds the addi
#include "game/map/map_grids.h"

#include "game/menu/menu_result.h"

#pragma force_active on
// the player picks the tile the army should go to. the order names the tile under the cursor all the time, and b puts the
// old one back
PORT_C_ENTRY void OrderTileUpdate(MapSelectionProc *PROC) {
  u32 PRESSED;
  s8 X;
  s8 Y;
  Selection800152E8 *ARMY_ORDER;

  PRESSED = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  UnitAtCursor();
  X = lbl_8033A708.GRID_X;
  Y = lbl_8033A708.GRID_Y;
  if (lbl_802D49F8.NO_STOP[X + (Y << 6)] != 0 || lbl_802D49F8.MOVE_STEPS[X + (Y << 6)] < 0) {
    PROC->W.SELECTION->ORDER = ORDER_NOTHING;
  } else {
    ARMY_ORDER = PROC->W.SELECTION;
    ARMY_ORDER->ORDER = ORDER_MOVE;
    if (X >= 0) {
      ARMY_ORDER->X = X;
    }
    if (Y >= 0) {
      ARMY_ORDER->Y = Y;
    }
  }
  if (PRESSED & PAD_KEY_A) {
    if (lbl_802D49F8.NO_STOP[X + (Y << 6)] == 0 && lbl_802D49F8.MOVE_STEPS[X + (Y << 6)] >= 0) {
      lbl_802F99A8.STARGET_X = X;
      lbl_803754DA = 0;
      lbl_802F99A8.STARGET_Y = Y;
      ProcGoto(PROC_OF(PROC), 0x63);
      SFXPlay("SFX_SYS_SELECT4", 100);
    }
  } else if (PRESSED & PAD_KEY_B) {
    lbl_803754DA = 9;
    lbl_802F99A8.MODE = MIND_NONE;
    CommandPlatesClose();
    ARMY_ORDER = PROC->W.SELECTION;
    ARMY_ORDER->ORDER = PROC->W.SAVED_ORDER;
    ARMY_ORDER->FACTION = PROC->W.SAVED_FACTION;
    ARMY_ORDER->X = PROC->W.SAVED_X;
    ARMY_ORDER->Y = PROC->W.SAVED_Y;
    ProcGoto(PROC_OF(PROC), 0x63);
    SFXPlay("SFX_SYS_CANCEL1", 100);
  }
}
#pragma pop

/* tu file OrderTileInit */
/* tu file OrderMenuOpen */
/* tu file OrderMenuStaticInit */
/* tu file OrderMenuDepth */
/* tu file OrderMenuX */
/* tu file OrderMenuY */
/* tu file OrderMenuCancel */
/* tu file OrderMenuDraw */
#pragma push
/* tu file OrderTileInit */
#pragma push
PORT_C_BEGIN
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
PORT_C_END
#ifdef __MWERKS__
void MapUseOwnGrid(void *, s32);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif
PORT_C_BEGIN
void MapSetClassCosts(Map802D49F8 *map, Unit802BB9C4Class *unit);
void MapSetBlockingArmies(Map802D49F8 *arg0, Unit802BB9C4Group *arg1);
PORT_C_END
#ifdef __MWERKS__
void MapMeasureSteps(void *, u8, u8, s32, s32, s32);
#else
#include "game/proto/map_route.h"
#endif
PORT_C_BEGIN
void MoveLimitViewOpen(void);
PORT_C_END

#pragma opt_common_subs off
#pragma force_active on
// marks every tile an armored knight can walk to from here, keeps the old order and puts the cursor on its tile, or on the
// unit when it has none it can reach
PORT_C_ENTRY void OrderTileInit(u8 *PROC) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  Selection800152E8 *ARMY_ORDER;
  u8 X;
  u8 Y;

  MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_MOVE);
  MapSetClassCosts(&lbl_802D49F8, JobGetByJID("JID_ARMOR"));
  MapSetBlockingArmies(&lbl_802D49F8, 0);
  MapMeasureSteps(&lbl_802D49F8, UNIT->UX, UNIT->UY, 0xC8, 0, 0);
  MoveLimitViewOpen();
  ARMY_ORDER = ((MapSelectionProc *)PROC)->W.SELECTION;
  ((MapSelectionProc *)PROC)->W.SAVED_ORDER = ARMY_ORDER->ORDER;
  ((MapSelectionProc *)PROC)->W.SAVED_FACTION = ARMY_ORDER->FACTION;
  ((MapSelectionProc *)PROC)->W.SAVED_X = ARMY_ORDER->X;
  ((MapSelectionProc *)PROC)->W.SAVED_Y = ARMY_ORDER->Y;
  ARMY_ORDER = ((MapSelectionProc *)PROC)->W.SELECTION;
  if ((s8)ARMY_ORDER->X < 0 || (s8)ARMY_ORDER->Y < 0 || lbl_802D49F8.MOVE_STEPS[(s8)ARMY_ORDER->X + ((s8)ARMY_ORDER->Y << 6)] < 0) {
    X = UNIT->UX;
    Y = UNIT->UY;
  } else {
    X = ARMY_ORDER->X;
    Y = ARMY_ORDER->Y;
  }
  BMSetCursor(&lbl_8033A708, (s8)X, (s8)Y);
}
#pragma pop

/* tu file OrderMenuOpen */
#pragma push
#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 lbl_803764B8[8];
PORT_C_END
#endif

PORT_C_BEGIN
void *MenuOpen(void *arg0, Proc802B0BB8 *arg1, u8 arg2);
PORT_C_END

#pragma force_active on
// opens the menu with the orders for the own army or for the partner's
void OrderMenuOpen(Proc802B0BB8 *PARENT) {
  lbl_803764A0 = lbl_802F99A8.MODE;
  if (lbl_802F99A8.MODE == MIND_ORDER) {
    CommandPlateOpen(MessageGet((char *)((u8 *)"MMM_ORDER")));
  } else {
    CommandPlateOpen(MessageGet((char *)((u8 *)"MMM_DEMAND")));
  }
  MenuOpen(&lbl_803764B8, PARENT, 0);
}
#pragma pop

/* tu file OrderMenuStaticInit */
#pragma push
#ifdef __MWERKS__
typedef struct {
  void *x0;
  void *x4;
} Obj8;

PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_8029F888[];
extern u8 lbl_8029F8E0[];
extern u8 lbl_8029F96C[];
extern u8 lbl_8029F9C4[];
extern u8 lbl_8029FA1C[];
extern u8 lbl_8029FA74[];
extern u8 lbl_8029FACC[];
#endif
extern void *lbl_803764A4;
extern void *lbl_803764A8;
extern void *lbl_803764AC;
extern void *lbl_803764B0;
extern void *lbl_803764B4;
PORT_C_END
#endif

#pragma push
#pragma force_active on
PORT_C_ENTRY void OrderMenuStaticInit(void) {
#ifdef __MWERKS__
  Obj8 *p = &(*(Obj8 (*))&lbl_803764B8);
  p->x4 = MENU_VTABLE8028E500(__vt__9V8028E500);
  p->x4 = lbl_802905FC;
  lbl_803764A4 = STATIC_VTABLE(lbl_8029FACC);
  lbl_803764A8 = STATIC_VTABLE(lbl_8029FA74);
  lbl_803764AC = STATIC_VTABLE(lbl_8029FA1C);
  lbl_803764B0 = STATIC_VTABLE(lbl_8029F9C4);
  lbl_803764B4 = STATIC_VTABLE(lbl_8029F96C);
  (*(Obj8 (*))&(*(Obj8 (*))&lbl_803764B8)).x0 = STATIC_VTABLE(lbl_8029F888);
  p->x4 = STATIC_VTABLE(lbl_8029F8E0);
#else
  port_init_order_menu();
#endif
}
#pragma pop

// its .ctors entry belongs to this unit
#pragma force_active on
PORT_CTOR_ENTRY static void *const OrderMenuStaticInit__ctor = (void *)OrderMenuStaticInit;
#pragma pop

/* tu file OrderMenuDepth */
#pragma push
#pragma force_active on
PORT_C_ENTRY f32 OrderMenuDepth(void) {
    return (95.0f);
}
#pragma pop

/* tu file OrderMenuX */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 OrderMenuX(void) {
    return 0x1B0;
}
#pragma pop

/* tu file OrderMenuY */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 OrderMenuY(void) {
    return 0x90;
}
#pragma pop

/* tu file OrderMenuCancel */
#pragma push
#pragma force_active on
// b takes the command back
PORT_C_ENTRY s32 OrderMenuCancel(void) {
  lbl_802F99A8.MODE = MIND_NONE;
  CommandPlateCloseLast();
  return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file OrderMenuDraw */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
void DrawMenuFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void DrawMenuGlow(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
}

#pragma force_active on
extern "C" {
// draws the window, with a light bar under the cursor
void OrderMenuDraw(Menu802905FC *MODEL, MenuProc *MENU) {
  s32 ROWS = MENU->W.ITEM_COUNT;
  MODEL->v32(MENU);
  DrawMenuFrame(0, 0, 0x90, (ROWS << 5) + 0x20, 3);
  if (MENU->W.CURSOR_Y >= 5) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth((-0.100000001f));
    Gfx2DStateEnd();
    ROWS = 0;
    if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
      ROWS = 1;
    }
    DrawMenuGlow(MODEL->v18() / 2, MENU->W.CURSOR_Y + TextLineHeight(-1, (1.0f)) / 2, (s32)((0.899999976f) * MODEL->v18()), 0x18, 0x19, 0x4B, ROWS);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.100000001f);
    Gfx2DStateEnd();
  }
}
#pragma force_active off
}
#pragma pop
#pragma pop
#pragma pop

/* tu file OrderSafetyLabel */
#pragma push
#pragma force_active on
// the orders. keep out of danger
PORT_C_ENTRY char *OrderSafetyLabel(void) {
  if (lbl_803764A0 == MIND_ORDER) {
    return MessageGet("MM_OS");
  } else {
    return MessageGet("MM_DS");
  }
}
#pragma pop

/* tu file OrderSafetyHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *OrderSafetyHelp(void) {
  if (lbl_803764A0 == MIND_ORDER) {
    return MessageGet("MH_OS");
  } else {
    return MessageGet("MH_DS");
  }
}
#pragma pop

/* tu file OrderSafetyId */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 OrderSafetyId(void) {
    return ORDER_SAFETY;
}
#pragma pop

/* tu file OrderColour */
#pragma push
#pragma cplusplus on

extern "C" {
u8 *BMGetOrder(void *p, u8 n);
}
#include "game/proto/text_color_get.h"

extern "C" {
static inline u8 army_of_menu(void) {
  s32 ARMY = FACTION_BROTHER;
  if (lbl_803764A0 == MIND_ORDER) {
    ARMY = FACTION_PLAYER;
  }
  return ARMY;
}

static inline u8 colour_of_menu(void) {
  s32 COLOUR = 6;
  if (lbl_803764A0 == MIND_ORDER) {
    COLOUR = 7;
  }
  return COLOUR;
}

#pragma push
#pragma force_active on
// the order that is given now has a colour of its own
void OrderColour(Item8029F96C *MODEL) {
  u8 *STATE = (u8 *)&lbl_8033A708;
  u8 ARMY = army_of_menu();
  u8 *ORDER = BMGetOrder(STATE, ARMY);
  if (ORDER != NULL) {
    u8 KIND = *ORDER;
    if (KIND == MODEL->v19()) {
      Gfx2DSetGXColor(*TextColorGet(colour_of_menu()));
    }
  }
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file OrderPick */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
s32 OrderPick(Item8029F96C *MODEL) {
  lbl_802F99A8.VALUE = MODEL->v19();
  CommandPlateOpen(MODEL->v1());
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file OrderMoveLabel */
#pragma push
#pragma force_active on
// go to a tile
PORT_C_ENTRY char *OrderMoveLabel(void) {
  if (lbl_803764A0 == MIND_ORDER) {
    return MessageGet("MM_OM");
  } else {
    return MessageGet("MM_DM");
  }
}
#pragma pop

/* tu file OrderMoveHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *OrderMoveHelp(void) {
  if (lbl_803764A0 == MIND_ORDER) {
    return MessageGet("MH_OM");
  } else {
    return MessageGet("MH_DM");
  }
}
#pragma pop

/* tu file OrderMoveId */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 OrderMoveId(void) {
    return ORDER_MOVE;
}
#pragma pop

/* tu file OrderNothingLabel */
#pragma push
#pragma force_active on
// nothing: the own army stays where it is
PORT_C_ENTRY char *OrderNothingLabel(void) {
  if (lbl_803764A0 == MIND_ORDER) {
    return MessageGet("MM_ON");
  } else {
    return MessageGet("MM_DN");
  }
}
#pragma pop

/* tu file OrderNothingHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *OrderNothingHelp(void) {
  if (lbl_803764A0 == MIND_ORDER) {
    return MessageGet("MH_ON");
  } else {
    return MessageGet("MH_DN");
  }
}
#pragma pop

/* tu file OrderNothingId */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 OrderNothingId(void) {
    return ORDER_NOTHING;
}
#pragma pop

/* tu file OrderEntrustLabel */
#pragma push
#pragma force_active on
// act as they like, only for the partner's army
PORT_C_ENTRY char *OrderEntrustLabel(void) {
    return MessageGet((char *)(((u8 *)"MM_DE")));
}
#pragma pop

/* tu file OrderEntrustHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *OrderEntrustHelp(void) {
    return MessageGet((char *)(((u8 *)"MH_DE")));
}
#pragma pop

/* tu file OrderEntrustId */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 OrderEntrustId(void) {
    return ORDER_ENTRUST;
}
#pragma pop

/* tu file OrderEntrustState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 OrderEntrustState(void) {
  if (lbl_803764A0 == MIND_DEMAND) {
    return MENU_ITEM_NORMAL;
  }
  return MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file OrderFollowLabel */
#pragma push
#pragma force_active on
// come along with ike, only for the own army
PORT_C_ENTRY char *OrderFollowLabel(void) {
    return MessageGet((char *)(((u8 *)"MM_OF")));
}
#pragma pop

/* tu file OrderFollowHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *OrderFollowHelp(void) {
    return MessageGet((char *)(((u8 *)"MH_OF")));
}
#pragma pop
