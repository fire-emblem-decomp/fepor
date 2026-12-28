#include "m2c/m2c_prelude.h"
#include "game/menu/menu_model_cxx.h"
#include "game/proto/help_window.h"
#include "game/proto/skill_text.h"
#include "game/proto/text_draw.h"
#include "game/proto/skill_set_find.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/menu.h"
#include "game/proto/unit_can_use_item.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_object_find.h"
#include "game/proto/unit_functions.h"
#include "game/menu/menu_item_at.h"
#include "game/menu/beast_accessory_script.h"
#include "game/menu/command_menu_objects.h"
#include "game/menu/menu_work.h"
#include "game/menu/menu_item_work.h"
#include "game/proto/text_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/unit_stats.h"
#include "game/proto/unit_action.h"
#include "game/proto/popup.h"
#include "game/proto/sound_manager.h"
#include "game/proto/order_menu.h"
#include "game/unit/unit_record.h"
#include "game/menu/full_bag_item.h"
#include "game/menu/full_bag_unit.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/menu/help_window_record.h"
#include "game/map/target_list.h"
#include "game/battle/battle_record.h"
#include "game/unit/unit_lists.h"
#include "game/map/map_objects_list.h"
#include "game/menu/item_menu_objects.h"
#include "game/port_wide.h"
#define MAP_MENU_TEXT_RESULT char *
#define MAP_MENU_TEXT(TEXT) return TEXT
#include "game/proto/item_equip_slots.h"
#include "game/menu/item_menu_classes_cxx.h"
#ifndef __MWERKS__
#include "game/proto/item_draw.h"
#include "game/proto/unit_can_use_it.h"
#include "game/proto/unit_equip_weapon.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_has_no_items.h"
#include "game/proto/unit_set_equip.h"
#endif
#define MAP_UNIT_SKILLS (lbl_802F99A8.UNIT->SKILLS)
#define MAP_UNIT_FIELD(FIELD) (lbl_802F99A8.UNIT->FIELD)
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80274EC8(const char **P) {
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
  P[28] = "MC_W1";
  P[29] = "MC_W2";
  P[30] = "MC_W3";
  P[31] = "MC_D1";
  P[32] = "MC_D2";
  P[33] = "MC_D3";
  P[34] = "DefaultMenu";
  P[35] = "SFX_SYS_CANCEL1";
  P[36] = "SFX_SYS_MISS1";
  P[37] = "SFX_SYS_SELECT1";
  P[38] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
  P[39] = "N/A";
  P[40] = "DefaultMenuItem";
  P[41] = "#P%03X%s";
  P[42] = "MNT_PREI";
  P[43] = "MNT_POSTSEND";
  P[44] = "MNT_POSTDROP";
  P[45] = "SFX_SYS_ATT_WINDOW_OPEN1";
  P[46] = "SFX_SYS_ATT_WINDOW_CLOSE1";
  P[47] = "SFX_SYS_SELECT3";
  P[48] = "SFX_SYS_SELECT4";
  P[49] = "MC_S1";
  P[50] = "MC_S2";
  P[51] = "MC_S3";
  P[52] = "MW_ST1";
  P[53] = "MW_ST2";
  P[54] = "MW_ST3";
  P[55] = "MD_INTR";
  P[56] = "MD_RA";
  P[57] = "MD_EA";
  P[58] = "MD_EA2";
  P[59] = "MD_AA";
  P[60] = "MD_A2";
  P[61] = "MD_CA";
  P[62] = "M_ASK_N";
  P[63] = "\203w\203\213\203v\203f\203t\203H\203\213\203g\217\356\225\361";
  P[64] = "M_ASK_Y";
  P[65] = "MD_DA";
  P[66] = "MMM_IDROP";
  P[67] = "MH_MMIDROP";
  P[68] = "MW_IPD";
  P[69] = "MW_IPTR";
  P[70] = "MMM_ITRADE";
  P[71] = "MH_MMITRADE";
  P[72] = "MMM_IDEQUIP";
  P[73] = "MH_MMIRM";
  P[74] = "MW_IPR";
  P[75] = "SFX_SYS_EQUIP_OFF1";
  P[76] = "MMM_IEQUIP";
  P[77] = "MH_MMIEQ";
  P[78] = "SFX_SYS_EQUIP_ON1";
  P[79] = "MMM_IUSE";
  P[80] = "MH_MMIUSE";
  P[81] = "M\227\216\220\316";
  P[82] = "MH\227\216\220\316";
  P[83] = "MMM_FLUTTER";
  P[84] = "MH\211H\202\316";
  P[85] = "IID_FLUTTER";
  P[86] = "M\231\364\232K";
  P[87] = "MH\231\364\232K";
  P[88] = "MW_SNARL";
  P[89] = "M\223V";
  P[90] = "MH\223V";
  P[91] = "IID_LIVE";
  P[92] = "M\222n";
  P[93] = "MH\222n";
  P[94] = "IID_REST";
  P[95] = "MMM_CHANT";
  P[96] = "MH_MMCHANT";
  P[97] = "MMM_DEMAND";
  P[98] = "MH_DEMAND";
  P[99] = "MMM_ORDER";
  P[100] = "MH_ORDER";
  P[101] = "MMM_ZOEN";
  P[102] = "MH_MMRF";
  P[103] = "MMM_STEAL";
  P[104] = "MH_MMSTEAL";
  P[105] = "MMM_ESC";
  P[106] = "MH_MMESC";
  P[107] = "MMM_DOOR";
  P[108] = "MH_DOOR";
  P[109] = "MW_DOOR";
  P[110] = "MW_TBOX";
  P[111] = "MMM_TBOX";
  P[112] = "MH_TBOX";
  P[113] = "MMM_VISIT";
  P[114] = "MH_MMVISIT";
  P[115] = "MMM_CRECV";
  P[116] = "MH_MMCR";
  P[117] = "MMM_CSEND";
  P[118] = "MH_MMCS";
  P[119] = "MID_Rod";
  P[120] = "MMM_ROD";
  P[121] = "MH_MMROD";
  P[122] = "MID_Dropoff";
  P[123] = "MMM_DROPOFF";
  P[124] = "MH_MMGOF";
  P[125] = "MID_Rescue";
  P[126] = "MMM_RESCUEP";
  P[127] = "MMM_RESCUE";
  P[128] = "MH_MMRESP";
  P[129] = "MH_MMRESC";
  P[130] = "MID_Tackle2";
  P[131] = "MMM_TACKLE2";
  P[132] = "MH_MMT2";
  P[133] = "MID_Tackle";
  P[134] = "MMM_TACKLE1";
  P[135] = "MH_MMT1";
  P[136] = "MMM_SH";
  P[137] = "MH_MMSH";
  P[138] = "MW_SHOOT";
  P[139] = "IID_ONAGER";
  P[140] = "MMM_GAMBLE";
  P[141] = "MH_MMGAM";
  P[142] = "MMM_DBR";
  P[143] = "MH_FRAG";
  P[144] = "MMM_ATTACK";
  P[145] = "MH_MMATK";
  P[146] = "MMM_ITEM";
  P[147] = "MH_MMI";
  P[148] = "MMM_TALK";
  P[149] = "MH_MMTALK";
  P[150] = "MW_TALK";
  P[151] = "MMM_ARR";
  P[152] = "MH_MMARR";
  P[153] = "MMM_CONQ";
  P[154] = "MH_MMCONQ";
  P[155] = "MMM_TAIKI";
  P[156] = "MH_MMTAIKI";
}

/* tu file FullBagDraw */
/* tu file FullBagItemState */
/* tu file FullBagItemPick */
/* tu file FullBagItemDraw */
/* tu file FullBagItemEnter */
/* tu file FullBagItemHelp */
/* tu file FullBagItemSlot */
/* tu file FullBagAskText */
/* tu file FullBagAskSecondLine */
/* tu file FullBagAskCancel */
/* tu file ChantSkillId */
/* tu file ChantSkillState */
/* tu file SkillCommandLabel */
/* tu file SkillCommandDefaultId */
/* tu file SkillCommandDraw */
/* tu file SkillCommandPick */
/* tu file SkillCommandState */
/* tu file HammerneMenuOpened */
/* tu file HammerneMenuDraw */
/* tu file HammerneMenuSelectSound */
/* tu file HammerneItemState */
/* tu file HammerneItemDraw */
/* tu file HammerneItemPick */
/* tu file HammerneItemSlot */
/* tu file StealMenuOpened */
/* tu file StealMenuDraw */
/* tu file StealItemSlot */
/* tu file StealItemState */
/* tu file StealItemPick */
/* tu file StealItemDraw */
/* tu file InterruptAskText */
/* tu file ReinforceAskText */
/* tu file ReinforceAskCancel */
/* tu file EscapeAskText */
/* tu file EscapeAskSecondLine */
/* tu file EscapeAskCancel */
/* tu file ArriveAskText */
/* tu file ArriveAskSecondLine */
/* tu file ArriveAskCancel */
/* tu file SeizeAskText */
/* tu file SeizeAskSecondLine */
/* tu file SeizeAskCancel */
/* tu file FullBagAskNoLabel */
/* tu file FullBagAskNoState */
/* tu file FullBagAskNoPick */
/* tu file CommandAskNoLabel */
/* tu file CommandAskNoState */
/* tu file CommandAskNoPick */
/* tu file AskYesLabel */
/* tu file AskYesState */
/* tu file AskYesPick */
/* tu file ItemDropAskText */
/* tu file ItemDropAskCancel */
/* tu file ItemDropNoLabel */
/* tu file ItemDropNoState */
/* tu file ItemDropNoPick */
/* tu file ItemDropYesLabel */
/* tu file ItemDropYesState */
/* tu file ItemDropYesPick */
/* tu file ItemMenuItemState */
/* tu file ItemMenuItemPick */
/* tu file ItemDropLabel */
/* tu file ItemDropHelp */
/* tu file ItemDropState */
/* tu file ItemDropPick */
/* tu file ItemTradeState */
/* tu file ItemTradePick */
/* tu file CmdTradeLabel */
/* tu file CmdTradeHelp */
/* tu file ItemUnequipLabel */
/* tu file ItemUnequipHelp */
/* tu file ItemUnequipState */
/* tu file ItemUnequipPick */
/* tu file ItemEquipLabel */
/* tu file ItemEquipHelp */
/* tu file ItemEquipState */
/* tu file ItemEquipPick */
/* tu file ItemUseLabel */
/* tu file ItemUseHelp */
/* tu file ItemUseState */
/* tu file ItemUsePick */
/* tu file StaffMenuItemState */
/* tu file StaffMenuItemPick */
/* tu file WeaponMenuDraw */
#pragma push
static const u32 lbl_80377698__raw = 0x437F0000;
#define lbl_80377698 (*(const f32 *)&lbl_80377698__raw)
static const u32 lbl_8037769C__raw = 0x41800000;
#define lbl_8037769C (*(const f32 *)&lbl_8037769C__raw)
static const u32 lbl_803776A0__raw = 0x420C0000;
#define lbl_803776A0 (*(const f32 *)&lbl_803776A0__raw)
static const u32 lbl_803776A4__raw = 0x43080000;
#define lbl_803776A4 (*(const f32 *)&lbl_803776A4__raw)
static const u32 lbl_803776A8__raw = 0x40000000;
#define lbl_803776A8 (*(const f32 *)&lbl_803776A8__raw)
static const u32 lbl_803776AC__raw = 0xC0000000;
#define lbl_803776AC (*(const f32 *)&lbl_803776AC__raw)
static const u32 lbl_803776B0__raw = 0xBDCCCCCD;
#define lbl_803776B0 (*(const f32 *)&lbl_803776B0__raw)
static const u32 lbl_803776B4__raw = 0x3F800000;
#define lbl_803776B4 (*(const f32 *)&lbl_803776B4__raw)
static const u32 lbl_803776B8__raw = 0x3F666666;
#define lbl_803776B8 (*(const f32 *)&lbl_803776B8__raw)
static const u32 lbl_803776BC__raw = 0x3DCCCCCD;
#define lbl_803776BC (*(const f32 *)&lbl_803776BC__raw)
static const u32 lbl_803776C8__raw = 0x00000000;
#define lbl_803776C8 (*(const f32 *)&lbl_803776C8__raw)
static const u32 lbl_803776CC__raw = 0x439C0000;
#define lbl_803776CC (*(const f32 *)&lbl_803776CC__raw)
static const u32 lbl_803776D0__raw = 0x438D0000;
#define lbl_803776D0 (*(const f32 *)&lbl_803776D0__raw)
static const u32 lbl_803776D4__raw = 0x43FA0000;
#define lbl_803776D4 (*(const f32 *)&lbl_803776D4__raw)
static const u32 lbl_803776D8__raw = 0x43540000;
#define lbl_803776D8 (*(const f32 *)&lbl_803776D8__raw)

/* tu file FullBagDraw */
/* tu file FullBagItemState */
/* tu file FullBagItemPick */
/* tu file FullBagItemDraw */
/* tu file FullBagItemEnter */
/* tu file FullBagItemHelp */
/* tu file FullBagItemSlot */
/* tu file FullBagAskText */
/* tu file FullBagAskSecondLine */
/* tu file FullBagAskCancel */
/* tu file ChantSkillId */
/* tu file ChantSkillState */
/* tu file SkillCommandLabel */
/* tu file SkillCommandDefaultId */
/* tu file SkillCommandDraw */
/* tu file SkillCommandPick */
/* tu file SkillCommandState */
/* tu file HammerneMenuOpened */
/* tu file HammerneMenuDraw */
/* tu file HammerneMenuSelectSound */
/* tu file HammerneItemState */
/* tu file HammerneItemDraw */
/* tu file HammerneItemPick */
/* tu file HammerneItemSlot */
/* tu file StealMenuOpened */
/* tu file StealMenuDraw */
/* tu file StealItemSlot */
/* tu file StealItemState */
#pragma push
#pragma force_active on

/* tu file FullBagDraw */
#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/proto/menu.h"
extern "C" {
void Gfx2DStateBegin(void);
void Gfx2DStateAlpha(s32 arg0);
void Gfx2DStateEnd(void);
}
// the floats come before the unit, mwcc evaluates the arguments in declaration order
extern "C" {
void BagMenuDrawUnit(Menu80290490 *MODEL, f32 X, f32 Y, Unit802BB9C4 *UNIT);
void BagMenuDrawPanel(Menu80290490 *MODEL, MenuProc *MENU, f32 X, f32 Y, Unit802BB9C4 *UNIT, u8 MODE);
void DrawMoveDepth(f32 farg0);
void DrawArmyItemsPanel(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, u8 ARMY, u8 ALPHA);
void Gfx2DStateMoveDepth(f32 farg0);
void DrawMenuGlow(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 BMHasConvoy(void *arg0);

}

#pragma force_active on
extern "C" {
// the menu of a full bag: draws the window with the unit, its items of the new one's kind and the new item itself. the
// prompt says send while there is a convoy and drop before that
PORT_C_ENTRY void FullBagDraw(Menu80290490 *MODEL, MenuProc *MENU) {
  f32 X;
  s32 PULSES;

  // X holds how far the menu is open first, 0 to 1. the window slides in with it
  X = MenuGetOpenShare(MENU);
  MENU->W.X = 0;
  MENU->W.Y = 0;
  Gfx2DStateBegin();
  Gfx2DStateAlpha((s32)(lbl_80377698 * X));
  Gfx2DStateEnd();
  X = lbl_8037769C * X + lbl_8037769C;
  BagMenuDrawUnit(MODEL, X, lbl_803776A0, MODEL->UNIT);
  BagMenuDrawPanel(MODEL, MENU, X, lbl_803776A4, MODEL->UNIT, 3);
  DrawMoveDepth(lbl_803776A8);
  DrawArmyItemsPanel((s32)PORT_HUD_LEFT(X), 0x88, 0, 0xA6, MODEL->UNIT->pal->id, 0x9A);
  DrawMoveDepth(lbl_803776AC);
  if (MENU->W.CURSOR_Y >= 5) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_803776B0);
    Gfx2DStateEnd();
    PULSES = 0;
    if (PROC_OF(MENU)->HOLD == 0 && PROC_OF(MENU)->FREEZE == 0) {
      PULSES = 1;
    }
    DrawMenuGlow(PORT_HUD_LEFT_INT(MODEL->v18() / 2 + 0x28), MENU->W.CURSOR_Y + TextLineHeight(-1, lbl_803776B4) / 2, lbl_803776B8 * MODEL->v18(), 0x18, 0x19, 0x4B, PULSES);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_803776BC);
    Gfx2DStateEnd();
  }
  if (BMHasConvoy(&lbl_8033A708)) {
    DrawInstructions(PORT_HUD_RIGHT_INT(0x138), 0xA0, "MC_W1", "MC_W2", "MC_W3");
  } else {
    DrawInstructions(PORT_HUD_RIGHT_INT(0x138), 0xA0, "MC_D1", "MC_D2", "MC_D3");
  }
}
#pragma force_active off
}
#pragma pop

/* tu file FullBagItemState */
#pragma push
PORT_C_ENTRY u64 *ItemGetFlags(ItemSlot *SLOT);

// a row of the full bag: a weapon slot or one of the bag, whichever the new item needs, and the new item as the fifth
static inline ItemSlot *full_bag_slot(s32 INDEX) {
  u64 *FLAGS;
  s32 FIRST;
  if (INDEX == 4) {
    return MENU_TEMP_ITEM;
  }
  FLAGS = ItemGetFlags(MENU_TEMP_ITEM);
  FIRST = (*FLAGS & (ITEM_WEAPON | ITEM_STAFF)) ? 0 : 4;
  return UnitGetItemChecked(lbl_80375730, FIRST + INDEX);
}

// state of the row: a laguz keeps its own weapon, and an ITEM_VALUABLE stays until there is a convoy (BMHasConvoy)
PORT_C_ENTRY s32 FullBagItemState(struct Item802913F4 *MODEL, void *SELF, u8 INDEX) {
  s32 ROW = INDEX;
  if (*ItemGetFlags(full_bag_slot(ROW)) & ITEM_FANG) {
    return MENU_ITEM_GREY;
  }
  if (!BMHasConvoy(&lbl_8033A708)) {
    if (*ItemGetFlags(full_bag_slot(ROW)) & ITEM_VALUABLE) {
      return MENU_ITEM_GREY;
    }
  }
  if (INDEX == 4) {
    return MENU_ITEM_FIRST;
  }
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file FullBagItemPick */
#pragma push
// asks whether this item should go
#ifdef __MWERKS__
PORT_C_ENTRY s32 FullBagItemPick(void *MODEL, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return MENU_SOUND_MISS;
  }
  lbl_802F99A8.SLOT = ITEM->W.SOURCE_INDEX;
  MenuOpen(lbl_8031C6B4, MENU, 0);
#else
PORT_C_ENTRY s32 FullBagItemPick(Item802905A8 *MODEL, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return MENU_SOUND_MISS;
  }
  lbl_802F99A8.SLOT = ITEM->W.SOURCE_INDEX;
  port_menu_open(&lbl_8031C6B4, MENU, 0);
#endif
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file FullBagItemDraw */
#pragma push
#pragma cplusplus on

#include "game/vslots.h"

#ifdef __MWERKS__
extern "C" {
void DrawItem(void *, bool, s16, s16);
}
#endif

#pragma force_active on
// draws the item of a row, grey when it can't go
extern "C" void FullBagItemDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  MODEL->v17(MENU);
  DrawItem(full_bag_slot(ITEM->W.SOURCE_INDEX), ITEM->W.STATE == MENU_ITEM_NORMAL, ITEM->W.X, ITEM->W.Y);
}
#pragma pop

/* tu file FullBagItemEnter */
#pragma push
// the cursor on a row changes nothing
PORT_C_ENTRY s32 FullBagItemEnter(void) {
    return 0;
}
#pragma pop

/* tu file FullBagItemHelp */
#pragma push
// no help text of its own, the item in the slot has one
PORT_C_ENTRY s32 FullBagItemHelp(void) {
    return 0;
}
#pragma pop

/* tu file FullBagItemSlot */
#pragma push
#pragma cplusplus on
#pragma force_active on
extern "C" ItemSlot *FullBagItemSlot(Item802913F4 *MODEL, MenuItemProc *ITEM) {
  return full_bag_slot(ITEM->W.SOURCE_INDEX);
}
#pragma pop

/* tu file FullBagAskText */
#pragma push
#ifdef __MWERKS__
u8 *ItemSlotGetName(void *arg0);
#else
PORT_C_ENTRY char *ItemSlotGetName(ItemSlot *SLOT);
#endif

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif
PORT_C_BEGIN
extern char lbl_8031C6D0[];
PORT_C_END

// the question before an item of the full bag goes, with its icon and name
PORT_C_ENTRY MAP_MENU_TEXT_RESULT FullBagAskText(void) {
  ItemSlot *SLOT;
  u64 *FLAGS;
  s32 FIRST;
  s32 INDEX;
  u8 ICON;

  INDEX = lbl_802F99A8.SSLOT;
  if (INDEX == 4) {
    SLOT = (ItemSlot *)MENU_TEMP_ITEM;
  } else {
    FLAGS = ItemGetFlags(MENU_TEMP_ITEM);
    FIRST = 0;
    FIRST = (*FLAGS & (ITEM_WEAPON | ITEM_STAFF)) ? 0 : 4;
    SLOT = UnitGetItemChecked(lbl_80375730, FIRST + INDEX);
  }
  if (SLOT->ITEM != NULL) {
    ICON = SLOT->ITEM->ICON;
  } else {
    ICON = 0;
  }
  sprintf(lbl_8031C6D0, "#P%03X%s", ICON + 0x60, ItemSlotGetName(SLOT));
  MessageSetVariable(0, lbl_8031C6D0);
  return MessageGet("MNT_PREI");
}
#pragma pop

/* tu file FullBagAskSecondLine */
#pragma push
// and where it goes: to the convoy or away
PORT_C_ENTRY MAP_MENU_TEXT_RESULT FullBagAskSecondLine(void) {
  if (BMHasConvoy(&lbl_8033A708)) {
    return MessageGet("MNT_POSTSEND");
  } else {
    return MessageGet("MNT_POSTDROP");
  }
}
#pragma pop

/* tu file FullBagAskCancel */
#pragma push
PORT_C_ENTRY s32 FullBagAskCancel(void) {
    return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file ChantSkillId */
#pragma push
// a row of the list of skills that are used by command: v19 is its skill, this class is the chant
PORT_C_ENTRY s32 ChantSkillId(void) {
    return SID_CHANT;
}
#pragma pop

/* tu file ChantSkillState */
#pragma push
PORT_C_ENTRY s32 ChantSkillState(void) {
  if (!UnitTstSkill(MAP_UNIT_SKILLS, SID_CHANT)) {
    return MENU_ITEM_HIDDEN;
  }
  CollectChantTargets(lbl_802F99A8.UNIT);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_GREY;
}
#pragma pop

/* tu file SkillCommandLabel */
#pragma push
#pragma cplusplus on

extern "C" {
void *SkillGet(u8 arg0);
}

#pragma force_active on
extern "C" {
char *SkillCommandLabel(Item802914D8 *MODEL) {
  return SkillGetName(SkillGet(MODEL->v19()));
}
#pragma force_active off
}
#pragma pop

/* tu file SkillCommandDefaultId */
#pragma push
// the skill of the base class, none
PORT_C_ENTRY s32 SkillCommandDefaultId(void) {
    return 0;
}
#pragma pop

/* tu file SkillCommandDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#ifdef __MWERKS__
void TextQueueStyled(s16 arg0, s16 arg1, s32 arg2, u8 arg3, u8 arg4, const char *fmt, f32 farg0, f32 farg1, ...);
#else
void TextQueueStyled(s16 arg0, s16 arg1, s32 arg2, u8 arg3, u8 arg4, const char *fmt, f32 farg0, f32 farg1, ...);
#endif
}

#pragma force_active on
extern "C" {
void SkillCommandDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  bool FLAG = ITEM->W.STATE == MENU_ITEM_NORMAL;
  MODEL->v17(MENU);
  TextQueueStyled(ITEM->W.X, ITEM->W.Y, FLAG, 1, 0, MODEL->v1(), lbl_803776B4, lbl_803776C8);
}
#pragma force_active off
}
#pragma pop

/* tu file SkillCommandPick */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" s32 SkillCommandPick(Item802914D8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) return MENU_SOUND_MISS;
  lbl_802F99A8.SSLOT = ITEM->W.SOURCE_INDEX;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file SkillCommandState */
#pragma push
#pragma cplusplus on

struct SkillCommand {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void *v19();
};

#pragma force_active on
// state of any other such skill: the unit has it and stands next to someone of its army
extern "C" s32 SkillCommandState(SkillCommand *MODEL) {
  u8 *SKILLS = MAP_UNIT_SKILLS;

  if ((*(u8 (*)(void *, void *))&(*(u8 (*)(void *, void *))&UnitTstSkill))(SKILLS, MODEL->v19()) == 0) {
    return MENU_ITEM_HIDDEN;
  }
  CollectAdjacentArmy(lbl_802F99A8.UNIT);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_GREY;
}
#pragma pop

/* tu file HammerneMenuOpened */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the menu for a hammerne: the first four slots of the unit it is used on
extern "C" void HammerneMenuOpened(Menu80290490 *MODEL) {
  MODEL->UNIT = lbl_802F99A8.TARGET;
}
#pragma pop

/* tu file HammerneMenuDraw */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
void HammerneMenuDraw(Menu80290490 *MODEL, MenuProc *MENU) {
    f32 OPEN;
    f32 X;
    s32 WIDTH;

    OPEN = MenuGetOpenShare(MENU);
    MENU->W.X = 0;
    MENU->W.Y = 0;
    Gfx2DStateBegin();
    (*(void (*)(u8))&(*(void (*)(u8))&Gfx2DStateAlpha))((u8) (lbl_80377698 * OPEN));
    Gfx2DStateEnd();
    X = (lbl_8037769C * OPEN) + lbl_8037769C;
    BagMenuDrawUnit(MODEL, X, lbl_803776A0, MODEL->UNIT);
    BagMenuDrawPanel(MODEL, MENU, X, lbl_803776A4, MODEL->UNIT, 1);
    if (MENU->W.CURSOR_Y >= 5) {
        Gfx2DStateBegin();
        Gfx2DStateMoveDepth(lbl_803776B0);
        Gfx2DStateEnd();
        WIDTH = (s32) (lbl_803776B8 * (f32) MODEL->v18());
        DrawMenuGlow(PORT_HUD_LEFT_INT(MODEL->v18() / 2 + 0x28), MENU->W.CURSOR_Y + TextLineHeight(-1, lbl_803776B4) / 2, WIDTH, 0x18, 0x19, 0x4B, 1);
        Gfx2DStateBegin();
        Gfx2DStateMoveDepth(lbl_803776BC);
        Gfx2DStateEnd();
    }
}
#pragma force_active off
}
#pragma pop

/* tu file HammerneMenuSelectSound */
#pragma push
PORT_C_ENTRY char *HammerneMenuSelectSound(void) {
  return "SFX_SYS_SELECT4";
}
#pragma pop

/* tu file HammerneItemState */
#pragma push
PORT_C_BEGIN
s32 ItemCanRepair(void *arg0);
PORT_C_END

// state of the row: grey when there is nothing to repair
PORT_C_ENTRY s32 HammerneItemState(struct Item80291614 *MODEL, void *SELF, s32 INDEX) {
  ItemSlot *SLOT;

  SLOT = UnitGetItemChecked(lbl_802F99A8.TARGET, (u8)INDEX);
  if (SLOT->ITEM == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  return !(u8)ItemCanRepair(SLOT) ? MENU_ITEM_GREY : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file HammerneItemDraw */
#pragma push
#pragma cplusplus on
#pragma force_active on
extern "C" {
void HammerneItemDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  MODEL->v17(MENU);
  DrawItem(UnitGetItemChecked(lbl_802F99A8.TARGET, ITEM->W.SOURCE_INDEX), ITEM->W.STATE == MENU_ITEM_NORMAL, ITEM->W.X, ITEM->W.Y);
}
#pragma force_active off
}
#pragma pop

/* tu file HammerneItemPick */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" s32 HammerneItemPick(Item80291614 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) return MENU_SOUND_MISS;
  lbl_802F99A8.VALUE = ITEM->W.SOURCE_INDEX;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file HammerneItemSlot */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" ItemSlot *HammerneItemSlot(Item80291614 *MODEL, MenuItemProc *ITEM) {
  return UnitGetItemChecked(lbl_802F99A8.TARGET, ITEM->W.SOURCE_INDEX);
}
#pragma pop

/* tu file StealMenuOpened */
#pragma push
#pragma cplusplus on

#pragma force_active on
// the menu for a theft: everything the victim carries
extern "C" void StealMenuOpened(Menu80290490 *MODEL) {
  MODEL->UNIT = lbl_802F99A8.TARGET;
}
#pragma pop

/* tu file StealMenuDraw */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
void StealMenuDraw(Menu80290490 *MODEL, MenuProc *MENU) {
  f32 X;
  s32 WIDTH;

  X = MenuGetOpenShare(MENU);
  MENU->W.X = 0;
  MENU->W.Y = 0;
  Gfx2DStateBegin();
  Gfx2DStateAlpha(lbl_80377698 * X);
  Gfx2DStateEnd();
  X = lbl_8037769C * X + lbl_8037769C;
  BagMenuDrawUnit(MODEL, X, lbl_803776A0, MODEL->UNIT);
  BagMenuDrawPanel(MODEL, MENU, X, lbl_803776A4, MODEL->UNIT, 0);
  if (MENU->W.CURSOR_Y >= 5) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_803776B0);
    Gfx2DStateEnd();
    WIDTH = lbl_803776B8 * MODEL->v18();
    DrawMenuGlow(PORT_HUD_LEFT_INT(MODEL->v18() / 2 + 0x28), MENU->W.CURSOR_Y + TextLineHeight(-1, lbl_803776B4) / 2, WIDTH, 0x17, 0x19, 0x4B, 1);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_803776BC);
    Gfx2DStateEnd();
  }
  DrawInstructions(PORT_HUD_RIGHT_INT(0x138), 0xA0, "MC_S1", "MC_S2", "MC_S3");
}
#pragma force_active off
}
#pragma pop

/* tu file StealItemSlot */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" ItemSlot *StealItemSlot(Item802916F4 *MODEL, MenuItemProc *ITEM) {
  return UnitGetItemChecked(lbl_802F99A8.TARGET, ITEM->W.SOURCE_INDEX);
}
#pragma pop

/* tu file StealItemState */
#pragma push
// state of the row: grey for what the thief can't take
PORT_C_ENTRY s32 StealItemState(struct Item802916F4 *MODEL, void *SELF, s32 INDEX) {
  ItemSlot *SLOT = UnitGetItemChecked(lbl_802F99A8.TARGET, (u8)INDEX);
  if (SLOT->ITEM == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  return !(u8)UnitCanSteal(lbl_802F99A8.UNIT, SLOT) ? MENU_ITEM_GREY : MENU_ITEM_NORMAL;
}
#pragma pop
#pragma pop

/* tu file StealItemPick */
#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on

extern "C" {
// why the thief can't take an item
static inline u8 theft_obstacle(char *&TEXT, void *SLOT) { TEXT = 0; return UnitGetStealObstacle(lbl_802F99A8.UNIT, SLOT); }
}
#pragma force_active on
extern "C" {
// a on a row: takes the item, or says that it is too heavy, equipped or that there is no room for it
s32 StealItemPick(Item802916F4 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
    s16 Y;
    s16 X;
    Menu8028E500 *OWNER;
    char *TEXT;

    if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
        switch (theft_obstacle(TEXT, UnitGetItemChecked(lbl_802F99A8.TARGET, ITEM->W.SOURCE_INDEX))) {
        case 1:
            TEXT = "MW_ST1";
            break;
        case 2:
            TEXT = "MW_ST2";
            break;
        case 3:
            TEXT = "MW_ST3";
            break;
        }
        Y = ITEM->W.Y;
        X = ITEM->W.X;
        OWNER = MENU->W.MODEL;
        HelpOpenNote(OWNER->v21() - -X, Y, MessageGet(TEXT), MENU);
        return 0;
    }
    lbl_802F99A8.SSLOT = ITEM->W.SOURCE_INDEX;
    return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma force_active off
}
#pragma pop

/* tu file StealItemDraw */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" {
void StealItemDraw(Item802905A8 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  MODEL->v17(MENU);
  DrawItem(UnitGetItemChecked(lbl_802F99A8.TARGET, ITEM->W.SOURCE_INDEX), ITEM->W.STATE == MENU_ITEM_NORMAL, ITEM->W.X, ITEM->W.Y);
}
#pragma force_active off
}
#pragma pop

/* tu file InterruptAskText */
#pragma push
#pragma force_active on
// the question MD_INTR, which nothing opens
PORT_C_ENTRY char *InterruptAskText(void) {
  return MessageGet("MD_INTR");
}
#pragma pop

/* tu file ReinforceAskText */
#pragma push
#pragma force_active on
// reinforcements
PORT_C_ENTRY char *ReinforceAskText(void) {
  return MessageGet("MD_RA");
}
#pragma pop

/* tu file ReinforceAskCancel */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ReinforceAskCancel(void) { lbl_802F99A8.MODE = MIND_NONE; return MENU_CLOSE | MENU_SOUND_CANCEL; }
#pragma pop

/* tu file EscapeAskText */
#pragma push
#pragma force_active on
// escape
PORT_C_ENTRY char *EscapeAskText(void) {
  return MessageGet("MD_EA");
}
#pragma pop

/* tu file EscapeAskSecondLine */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *EscapeAskSecondLine(void) {
  return MessageGet("MD_EA2");
}
#pragma pop

/* tu file EscapeAskCancel */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 EscapeAskCancel(void) { lbl_802F99A8.MODE = MIND_NONE; return MENU_CLOSE | MENU_SOUND_CANCEL; }
#pragma pop

/* tu file ArriveAskText */
#pragma push
#pragma force_active on
// arrive
PORT_C_ENTRY char *ArriveAskText(void) {
  return MessageGet("MD_AA");
}
#pragma pop

/* tu file ArriveAskSecondLine */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *ArriveAskSecondLine(void) {
  return MessageGet("MD_A2");
}
#pragma pop

/* tu file ArriveAskCancel */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ArriveAskCancel(void) {
  lbl_802F99A8.MODE = MIND_NONE;
  return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file SeizeAskText */
#pragma push
#pragma force_active on
// seize
PORT_C_ENTRY char *SeizeAskText(void) {
  return MessageGet("MD_CA");
}
#pragma pop

/* tu file SeizeAskSecondLine */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *SeizeAskSecondLine(void) {
  return MessageGet("MD_A2");
}
#pragma pop

/* tu file SeizeAskCancel */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 SeizeAskCancel(void) {
  lbl_802F99A8.MODE = MIND_NONE;
  return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file FullBagAskNoLabel */
#pragma push
#pragma force_active on
// the no of the full bag, which leaves the mind as it is
PORT_C_ENTRY char *FullBagAskNoLabel(void) {
  return MessageGet("M_ASK_N");
}
#pragma pop

/* tu file FullBagAskNoState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 FullBagAskNoState(void) {
    return MENU_ITEM_FIRST;
}
#pragma pop

/* tu file FullBagAskNoPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 FullBagAskNoPick(void) {
    return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file CommandAskNoLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *CommandAskNoLabel(void) {
  return MessageGet("M_ASK_N");
}
#pragma pop

/* tu file CommandAskNoState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CommandAskNoState(void) {
    return MENU_ITEM_FIRST;
}
#pragma pop

/* tu file CommandAskNoPick */
#pragma push
#pragma force_active on
// a on no: the command is taken back
PORT_C_ENTRY s32 CommandAskNoPick(void) {
  lbl_802F99A8.MODE = MIND_NONE;
  return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file AskYesLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *AskYesLabel(void) {
  return MessageGet("M_ASK_Y");
}
#pragma pop

/* tu file AskYesState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 AskYesState(void) {
    return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file AskYesPick */
#pragma push
#pragma force_active on
// a on yes: closes every menu
PORT_C_ENTRY s32 AskYesPick(void) {
    return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ItemDropAskText */
#pragma push
#pragma force_active on
// the question before an item is dropped from the item menu
PORT_C_ENTRY char *ItemDropAskText(void) {
  return MessageGet("MD_DA");
}
#pragma pop

/* tu file ItemDropAskCancel */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ItemDropAskCancel(void) {
    CommandPlateCloseLast();
    return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file ItemDropNoLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *ItemDropNoLabel(void) {
  return MessageGet("M_ASK_N");
}
#pragma pop

/* tu file ItemDropNoState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ItemDropNoState(void) {
    return MENU_ITEM_FIRST;
}
#pragma pop

/* tu file ItemDropNoPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ItemDropNoPick(void) {
  SFXPlay((char *)(((u8 *)"SFX_SYS_SELECT1")), 0x64);
  return MENU_CLOSE;
}
#pragma pop

/* tu file ItemDropYesLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *ItemDropYesLabel(void) {
  return MessageGet("M_ASK_Y");
}
#pragma pop

/* tu file ItemDropYesState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ItemDropYesState(void) {
    return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file ItemDropYesPick */
#pragma push
#ifdef __MWERKS__
void UnitDelItem(Unit802BB9C4 *arg0, s32 arg1);
#else
PORT_C_ENTRY void UnitDelItem(Unit802BB9C4 *UNIT, s8 VALUE);
#endif
#ifdef __MWERKS__
u8 UnitHasNoItems(Unit802BB9C4 *arg0);
#else
PORT_C_BEGIN
bool UnitHasNoItems(void *p);
PORT_C_END
#endif

#ifdef __MWERKS__
void MenuRefresh(void *arg0);
#else
PORT_C_ENTRY void MenuRefresh(MenuProc *MENU);
#endif

#pragma force_active on
// yes, drop it. with the last item all the menus close, otherwise the item menu is built again. a laguz loses the beast
// form it had from an accessory
PORT_C_ENTRY s32 ItemDropYesPick(struct Item80291BEC *MODEL, Proc802B0BB8 *MENU) {
    u8 LOSES_FORM = 0;

    if ((*ItemGetFlags(MindGetItemSlot(&lbl_802F99A8)) & ITEM_BEASTSAMUL) && (lbl_802F99A8.UNIT->FLAGS & UNIT_BEAST_ACCESSORY)) {
        LOSES_FORM = 1;
    }
    UnitDelItem(PORT_CAST(Unit802BB9C4 *, ((Unit802BB9C4 *)lbl_802F99A8.UNIT)), lbl_802F99A8.SLOT);
    if (UnitHasNoItems(((Unit802BB9C4 *)lbl_802F99A8.UNIT))) {
        lbl_802F99A8.MODE = MIND_NONE;
        if (LOSES_FORM) {
            ProcStartBlocking(lbl_80291260, MenuGetFirst(MENU)->PARENT);
        }
        return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
    }
    MenuRefresh(PORT_CAST(MenuProc *, MENU->PARENT->PARENT));
    ProcWake(MENU->PARENT);
    if (LOSES_FORM) {
        ProcStartBlocking(lbl_80291260, MENU->PARENT);
    }
    return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ItemMenuItemState */
#pragma push
#ifdef __MWERKS__
u8 UnitCanUseIt(void *, void *);
#else
PORT_C_ENTRY u8 UnitCanUseIt(u8 *UNIT, ItemRec *ITEM);
#endif

static inline u8 kind_of(ItemRec *ITEM) {
  return ITEM ? ITEM->TYPE : ITEM_KIND_NONE;
}

#pragma force_active on
// a row of the item menu: grey for staves and for what the unit can't use
PORT_C_ENTRY s32 ItemMenuItemState(struct Item80291C40 *MODEL, void *SELF, s32 INDEX) {
  ItemRec *ITEM;

  ITEM = UnitGetItemChecked(lbl_802F99A8.UNIT, (u8)INDEX)->ITEM;
  if (ITEM == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  if (kind_of(ITEM) == ITEM_KIND_ROD) {
    return MENU_ITEM_GREY;
  }
  return !UnitCanUseIt(PORT_CAST(u8 *, lbl_802F99A8.UNIT), ITEM) ? MENU_ITEM_GREY : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file ItemMenuItemPick */
#pragma push
PORT_C_BEGIN
void UnitNoteBeastAccessory(void *arg0);
PORT_C_END

#pragma force_active on
// opens the menu with what can be done with the item
PORT_C_ENTRY s32 ItemMenuItemPick(struct Item80291C40 *MODEL, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  MenuProc *ACTIONS;
  lbl_802F99A8.SLOT = ITEM->W.SOURCE_INDEX;
  UnitNoteBeastAccessory(lbl_802F99A8.UNIT);
  ACTIONS = (MenuProc *)MenuOpen(&lbl_80375704, MENU, 0);
  ACTIONS->W.X = 0x180;
  ACTIONS->W.Y = 0x46;
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ItemDropLabel */
#pragma push
#pragma force_active on
// what can be done with an item: drop it
PORT_C_ENTRY char *ItemDropLabel(void) {
  return MessageGet("MMM_IDROP");
}
#pragma pop

/* tu file ItemDropHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *ItemDropHelp(void) {
  return MessageGet("MH_MMIDROP");
}
#pragma pop

/* tu file ItemDropState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ItemDropState(void) {
  if (*ItemGetFlags(MindGetItemSlot(&lbl_802F99A8)) & ITEM_VALUABLE) {
    return MENU_ITEM_GREY;
  }
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file ItemDropPick */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
#ifdef __MWERKS__
extern u8 lbl_8031C640[];
#endif
}

#pragma force_active on
extern "C" {
s32 ItemDropPick(struct Item80291CE8 *MODEL, Proc802B0BB8 *PROC, void *ITEM_PROC) {
  MenuProc *MENU = PROC_VIEW_OF(MenuProc, PROC);
  MenuItemProc *ITEM = (MenuItemProc *)ITEM_PROC;
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    s16 Y;
    s16 X;
    Menu8028E500 *OWNER = MENU->W.MODEL;
    Y = ITEM->W.Y;
    X = ITEM->W.X;
    HelpOpenNote(OWNER->v21() - -X, OWNER->v22() - -Y + -0x3c, MessageGet("MW_IPD"), PROC);
    return 0;
  }
  MenuOpen(&lbl_8031C640, PROC, 0);
  return MENU_SOUND_SELECT;
}
#pragma force_active off
}
#pragma pop

/* tu file ItemTradeState */
#pragma push
#pragma force_active on
// trade it: a laguz can't hand over its own weapon
PORT_C_ENTRY s32 ItemTradeState(void) {
  if (lbl_802F99A8.GOES_ON) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.USED & USED_TRADE) {
    return MENU_ITEM_HIDDEN;
  }
  CollectTradeTargets(PORT_CAST(Unit802BB9C4 *, lbl_802F99A8.UNIT), lbl_802F99A8.SLOT);
  if (lbl_802F99C0.count == 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (*ItemGetFlags(MindGetItemSlot(&lbl_802F99A8)) & ITEM_FANG) {
    return MENU_ITEM_GREY;
  }
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file ItemTradePick */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#pragma force_active on
extern "C" {
s32 ItemTradePick(struct Item80291D3C *MODEL, Proc802B0BB8 *PROC, void *ITEM_PROC) {
  MenuProc *MENU = PROC_VIEW_OF(MenuProc, PROC);
  MenuItemProc *ITEM = (MenuItemProc *)ITEM_PROC;
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    s16 Y;
    s16 X;
    Menu8028E500 *OWNER = MENU->W.MODEL;
    Y = ITEM->W.Y;
    X = ITEM->W.X;
    HelpOpenNote(OWNER->v21() - -X, OWNER->v22() - -Y + -0x3c, MessageGet("MW_IPTR"), PROC);
    return 0;
  }
  lbl_802F99A8.MODE = MIND_ITEM_TRADE;
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma force_active off
}
#pragma pop

/* tu file CmdTradeLabel */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdTradeLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_ITRADE"));
}
#pragma pop

/* tu file CmdTradeHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdTradeHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMITRADE"));
}
#pragma pop

/* tu file ItemUnequipLabel */
#pragma push
#pragma force_active on
// take it off
PORT_C_ENTRY MAP_MENU_TEXT_RESULT ItemUnequipLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_IDEQUIP"));
}
#pragma pop

/* tu file ItemUnequipHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT ItemUnequipHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMIRM"));
}
#pragma pop

/* tu file ItemUnequipState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ItemUnequipState(void) {
  ItemSlot *SLOT = MindGetItemSlot(&lbl_802F99A8);

  if (!SLOT->EQUIPPED) {
    return MENU_ITEM_HIDDEN;
  }
  if (*ItemGetFlags(SLOT) & ITEM_FANG) {
    return MENU_ITEM_GREY;
  }
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file ItemUnequipPick */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/item/item_slot.h"

extern "C" {
static inline s32 gives_beast_form(u64 *FLAGS) {
    return (*FLAGS & ITEM_BEASTSAMUL) != 0;
}

static inline void say_no(MenuProc *MENU, MenuItemProc *ITEM) {
    Menu8028E500 *OWNER;
    s16 Y;
    s16 X;
    OWNER = MENU->W.MODEL;
    Y = ITEM->W.Y;
    X = ITEM->W.X;
    HelpOpenNote(OWNER->v21() - -X, OWNER->v22() - -Y + -0x3C, MessageGet("MW_IPR"), MENU);
}
}

#pragma force_active on
extern "C" {
s32 ItemUnequipPick(Item80291D90 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
    MenuProc *ITEMS;
    u8 CURSOR;
    if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
        say_no(MENU, ITEM);
        return 0;
    }
    SFXPlay("SFX_SYS_EQUIP_OFF1", 0x64);
    { ItemSlot *SLOT = MindGetItemSlot(&lbl_802F99A8); SLOT->EQUIPPED = 0; }
    if (gives_beast_form(ItemGetFlags(MindGetItemSlot(&lbl_802F99A8)))) {
        ProcStartBlocking(lbl_80291260, PROC_OF(MENU)->PARENT);
    }
    // the item menu is built again, the cursor stays where it was
    ITEMS = PROC_VIEW_OF(MenuProc, PROC_OF(MENU)->PARENT);
    CURSOR = ITEMS->W.CURSOR;
    MenuRefresh(ITEMS);
    ITEMS->W.CURSOR = CURSOR;
    return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma force_active off
}
#pragma pop

/* tu file ItemEquipLabel */
#pragma push
#pragma force_active on
// equip it
PORT_C_ENTRY MAP_MENU_TEXT_RESULT ItemEquipLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_IEQUIP"));
}
#pragma pop

/* tu file ItemEquipHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT ItemEquipHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMIEQ"));
}
#pragma pop

/* tu file ItemEquipState */
#pragma push
PORT_C_BEGIN
u8 UnitCanEquip(void *arg0, void *arg1);
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 ItemEquipState(void) {
  ItemSlot *SLOT = MindGetItemSlot(&lbl_802F99A8);
  sptr ITEM = (sptr)SLOT->ITEM;
  sptr UNIT = (sptr)lbl_802F99A8.UNIT;
  if (SLOT->EQUIPPED) return MENU_ITEM_HIDDEN;
  if (*ItemGetFlags((ItemSlot *)SLOT) & ITEM_STAFF) return MENU_ITEM_HIDDEN;
  return UnitCanEquip((void *)UNIT, (void *)ITEM) ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file ItemEquipPick */
#pragma push
PORT_C_BEGIN
ItemSlot *UnitSetEquip(Unit802BB9C4 *arg0, s32 arg1);
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 ItemEquipPick(struct Item80291DE4 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  MenuProc *ITEMS;
  u8 CURSOR;
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return MENU_SOUND_MISS;
  }
  SFXPlay("SFX_SYS_EQUIP_ON1", 100);
  UnitSetEquip(lbl_802F99A8.UNIT, lbl_802F99A8.SSLOT);
  if (lbl_802F99A8.SSLOT < 4) {
    // the cursor goes with the weapon to the slot it has now
    MenuProc *ITEMS_BEFORE = PROC_VIEW_OF(MenuProc, PROC_OF(MENU)->PARENT);
    ITEMS_BEFORE->W.CURSOR = UnitGetEquipWepI(lbl_802F99A8.UNIT);
  }
  if ((lbl_802F99A8.UNIT->FLAGS & UNIT_BEAST_ACCESSORY) || (*ItemGetFlags(MindGetItemSlot(&lbl_802F99A8)) & ITEM_BEASTSAMUL)) {
    ProcStartBlocking(lbl_80291260, PROC_OF(MENU)->PARENT);
  }
  ITEMS = PROC_VIEW_OF(MenuProc, PROC_OF(MENU)->PARENT);
  CURSOR = ITEMS->W.CURSOR;
  MenuRefresh(ITEMS);
  ITEMS->W.CURSOR = CURSOR;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ItemUseLabel */
#pragma push
#pragma force_active on
// use it
PORT_C_ENTRY char *ItemUseLabel(void) {
  return MessageGet("MMM_IUSE");
}
#pragma pop

/* tu file ItemUseHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *ItemUseHelp(void) {
  return MessageGet("MH_MMIUSE");
}
#pragma pop

/* tu file ItemUseState */
#pragma push
#ifdef __MWERKS__
u8 ItemIsConsumable(sptr a, void *b);
#else
PORT_C_ENTRY s32 ItemIsConsumable(void *UNIT, const ItemRec *ITEM);
#endif

#pragma force_active on
// grey for an item that the unit could use and has no need for now
PORT_C_ENTRY s32 ItemUseState(void) {
  sptr UNIT;
  ItemRec *ITEM;
  u8 KIND;
  ITEM = MindGetItemSlot(&lbl_802F99A8)->ITEM;
  UNIT = (sptr)lbl_802F99A8.UNIT;
  if (ITEM != NULL) {
    KIND = ITEM->TYPE;
  } else {
    KIND = ITEM_KIND_NONE;
  }
  if (KIND == ITEM_KIND_ROD) {
    return MENU_ITEM_HIDDEN;
  }
  if ((u8)UnitCanUseItem(UNIT, ITEM)) {
    return MENU_ITEM_NORMAL;
  }
  return ItemIsConsumable(PORT_CAST(void *, UNIT), ITEM) ? MENU_ITEM_GREY : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file ItemUsePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 ItemUsePick(struct Item80291E38 *MODEL, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return MENU_SOUND_MISS;
  }
  lbl_802F99A8.MODE = MIND_USE;
  return MENU_CLOSE_ALL | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file StaffMenuItemState */
#pragma push
PORT_C_BEGIN
s32 UnitCanUseStaff(Unit802BB9C4 *a, ItemRec *b);
PORT_C_END

#pragma force_active on
// a row of the staff menu: grey when there is nobody to use the staff on
PORT_C_ENTRY s32 StaffMenuItemState(struct Item80291E8C *MODEL, void *SELF, s32 INDEX) {
  ItemSlot *SLOT = UnitGetItem(lbl_802F99A8.UNIT, (u8)INDEX);
  if (SLOT->ITEM == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  return !(u8)UnitCanUseStaff(lbl_802F99A8.UNIT, SLOT->ITEM) + 1;
}
#pragma pop

/* tu file StaffMenuItemPick */
#pragma push
#pragma cplusplus on

#pragma force_active on
extern "C" s32 StaffMenuItemPick(Item80291E8C *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE == MENU_ITEM_GREY) return MENU_SOUND_MISS;
#ifdef __MWERKS__
  // the identity mask schedules the store after the return value load
  lbl_802F99A8.SLOT = ITEM->W.SOURCE_INDEX & 0xFFFFFFFFFFFFFFFFu;
#else
  lbl_802F99A8.SLOT = ITEM->W.SOURCE_INDEX;
#endif
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file WeaponMenuDraw */
#pragma push
void SEED_BIAS_76D8C(s32 VALUE, f32 *OUT) { *OUT = (f32)VALUE; }
#pragma cplusplus on
extern "C" {
void BagMenuDrawValues(Menu80290490 *MODEL, struct Battle8033AEAC *BATTLE, f32 X, f32 Y);
void BagMenuDrawTriangle(Menu80290490 *MODEL, struct Battle8033AEAC *BATTLE, f32 X, f32 Y);
}

#pragma force_active on
extern "C" {
// the weapon menu of an attack: the unit, its weapons, the values with the one under the cursor and where that stands in
// the weapon triangle
void WeaponMenuDraw(Menu80290490 *MODEL, MenuProc *MENU) {
  f32 X;

  X = MenuGetOpenShare(MENU);
  MENU->W.X = 0;
  MENU->W.Y = 0;
  Gfx2DStateBegin();
  Gfx2DStateAlpha(lbl_80377698 * X);
  Gfx2DStateEnd();
  X = lbl_8037769C * X + lbl_8037769C;
  BagMenuDrawUnit(MODEL, X, lbl_803776A0, MODEL->UNIT);
  BagMenuDrawPanel(MODEL, MENU, X, lbl_803776A4, MODEL->UNIT, 1);
  if (MENU->W.CURSOR_Y >= 5) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_803776B0);
    Gfx2DStateEnd();
    DrawMenuGlow(PORT_HUD_LEFT_INT(MODEL->v18() / 2 + 0x28), MENU->W.CURSOR_Y + TextLineHeight(-1, lbl_803776B4) / 2, (s32)(lbl_803776B8 * MODEL->v18()), 0x18, 0x19, 0x4B, 1);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(lbl_803776BC);
    Gfx2DStateEnd();
  }
  BagMenuDrawValues(MODEL, &lbl_8033AEAC, PORT_HUD_RIGHT(lbl_803776CC), lbl_803776D0);
  BagMenuDrawTriangle(MODEL, &lbl_8033AEAC, PORT_HUD_RIGHT(lbl_803776D4), lbl_803776D8);
}
#pragma force_active off
}
#pragma pop
#pragma pop

/* tu file ShooterMenuItemState */
#pragma push
#ifdef __MWERKS__
EvEntry80335B58 *MapObjectFind(void *LIST, s32 X, s32 Y, s32 TYPE);
#endif
static inline u8 y_of(Unit802BB9C4 *UNIT) { return UNIT->UY; }
static inline u8 x_of(Unit802BB9C4 *UNIT) { return UNIT->UX; }
#pragma force_active on
// the only row of the weapon menu at a shooter: the shooter itself
PORT_C_ENTRY s32 ShooterMenuItemState(void) {
  MapObjectFind(&MAP_OBJECTS, x_of(lbl_802F99A8.UNIT), y_of(lbl_802F99A8.UNIT), MAP_EVENT_SHOOTER);
  return MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file ShooterMenuItemPick */
#pragma push
#pragma cplusplus on
#pragma force_active on
extern "C" s32 ShooterMenuItemPick(Item80291F6C *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  return ITEM->W.STATE == MENU_ITEM_GREY ? MENU_SOUND_MISS : MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file ShooterMenuItemSlot */
#pragma push
#pragma force_active on
#ifdef __MWERKS__
PORT_C_ENTRY void *ShooterMenuItemSlot(void *SELF, u8 *CONTEXT) {
  return MapShooterWeapon(MapObjectFind(&MAP_OBJECTS, x_of(lbl_802F99A8.UNIT), y_of(lbl_802F99A8.UNIT), MAP_EVENT_SHOOTER));
}
#else
PORT_C_ENTRY ItemSlot *ShooterMenuItemSlot(void) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  return static_cast<ItemSlot *>(MapShooterWeapon(MapObjectFind(&MAP_OBJECTS, x_of(UNIT), y_of(UNIT), MAP_EVENT_SHOOTER)));
}
#endif
#pragma pop

/* tu file ShooterMenuItemEnter */
#pragma push
struct Obj__34;
PORT_C_BEGIN
#ifdef __MWERKS__
s32 BagMenuItemEnter(struct Obj__34 *, void *, MenuItemProc *);
#else
s32 BagMenuItemEnter(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM);
#endif
void *ItemGetByIndex(s32 ID);
PORT_C_END
PORT_C_ENTRY s32 ItemGetMaxRange(void *ITEM);
#ifdef __MWERKS__
void MapMarkWeaponRange(void *, u8, u8, u8, s32);
#else
#include "game/proto/map_route.h"
#endif
#ifdef __MWERKS__
void MapCutShooterRange(void *, u8, u8, u8);
#else
#include "game/proto/item_functions.h"
#include "game/proto/map_cut_shooter_range.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions_apart.h"
#endif
PORT_C_BEGIN
void MoveLimitViewOpen(void);
PORT_C_END

#pragma force_active on
// the cursor is on it: shows its range on the map
#ifdef __MWERKS__
PORT_C_ENTRY s32 ShooterMenuItemEnter(void *MODEL, void *MENU, MenuItemProc *ITEM) {
  EvEntry80335B58 *SHOOTER;
  ItemRec *WEAPON;
  u8 MIN_RANGE;
  u8 AT_Y;
  u8 AT_X;
  BagMenuItemEnter((struct Obj__34 *)MODEL, MENU, ITEM);
  SHOOTER = MapObjectFind(&MAP_OBJECTS, lbl_802F99A8.UX, lbl_802F99A8.UY, MAP_EVENT_SHOOTER);
  WEAPON = (ItemRec *)ItemGetByIndex(SHOOTER->ITEM);
  MIN_RANGE = WEAPON->COMBAT[ITEM_MIN_RANGE];
  AT_Y = SHOOTER->uy;
  AT_X = SHOOTER->ux;
  MapMarkWeaponRange(&lbl_802D49F8, AT_X, AT_Y, MIN_RANGE, ItemGetMaxRange(WEAPON));
  MapCutShooterRange(&lbl_802D49F8, SHOOTER->ux, SHOOTER->uy, SHOOTER->arg);
  MoveLimitViewOpen();
  return 0;
}
#else
PORT_C_ENTRY s32 ShooterMenuItemEnter(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  BagMenuItemEnter(MODEL, MENU, ITEM);
  const EvEntry80335B58 *SHOOTER = MapObjectFind(&MAP_OBJECTS, lbl_802F99A8.UX, lbl_802F99A8.UY, MAP_EVENT_SHOOTER);
  ItemRec *WEAPON = static_cast<ItemRec *>(ItemGetByIndex(SHOOTER->ITEM));
  MapMarkWeaponRange(&lbl_802D49F8, SHOOTER->x, SHOOTER->y, WEAPON->COMBAT[ITEM_MIN_RANGE], ItemGetMaxRange(WEAPON));
  MapCutShooterRange(&lbl_802D49F8, SHOOTER->x, SHOOTER->y, SHOOTER->arg);
  MoveLimitViewOpen();
  return 0;
}
#endif
#pragma pop

/* tu file ShooterMenuItemLeave */
#pragma push
PORT_C_BEGIN
void MoveLimitViewClose(void);
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 ShooterMenuItemLeave(void) {
    MoveLimitViewClose();
    return 0;
}
#pragma pop

/* tu file WeaponMenuItemState */
#pragma push
u8 UnitCanWield(Unit802BB9C4 *, ItemRec *);

#pragma force_active on
// a row of the weapon menu: grey when the weapon reaches no target, which is an object when something is to be broken
PORT_C_ENTRY s32 WeaponMenuItemState(struct Item80291FC0 *MODEL, void *SELF, s32 INDEX) {
  ItemSlot *SLOT;

  SLOT = UnitGetItem(lbl_802F99A8.UNIT, (u8)INDEX);
  if (SLOT->ITEM == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  if (!UnitCanWield(lbl_802F99A8.UNIT, SLOT->ITEM)) {
    return MENU_ITEM_GREY;
  }
  if (lbl_802F99A8.MODE == MIND_BREAK) {
    CollectBreakTargets(lbl_802F99A8.UNIT, SLOT->ITEM);
  } else {
    CollectAttackTargets(lbl_802F99A8.UNIT, SLOT->ITEM);
  }
  if (lbl_802F99C0.count == 0) {
    return MENU_ITEM_GREY;
  }
  return MENU_ITEM_FIRST;
}
#pragma pop

/* tu file WeaponMenuItemPick */
#pragma push
#pragma cplusplus on

extern "C" {
ItemSlot *UnitEquipWeapon(Unit802BB9C4 *arg0, s32 arg1);
}

#pragma force_active on
extern "C" s32 WeaponMenuItemPick(Item80291FC0 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE == MENU_ITEM_GREY) return MENU_SOUND_MISS;
  UnitEquipWeapon(lbl_802F99A8.UNIT, ITEM->W.SOURCE_INDEX);
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file WeaponMenuItemEnter */
#pragma push
#ifdef __MWERKS__
void MapFillGrid(void *arg0, s32 arg1, s32 arg2);
#else
PORT_C_ENTRY void MapFillGrid(struct Map802D49F8 *MAP, u32 GRID, u16 VALUE);
#endif
#ifdef __MWERKS__
void MapUseOwnGrid(void *arg0, s32 arg1);
#else
PORT_C_ENTRY void MapUseOwnGrid(struct Map802D49F8 *MAP, s32 GRID);
#endif

static inline u8 min_range(ItemRec *ITEM) {
  return ITEM != NULL ? ITEM->COMBAT[ITEM_MIN_RANGE] : 0;
}

static inline u8 max_range(ItemRec *ITEM) {
  return ITEM != NULL ? (u8)ItemGetMaxRange(ITEM) : 0;
}

#pragma force_active on
// the cursor is on it: shows the range of the weapon on the map
#ifdef __MWERKS__
PORT_C_ENTRY s32 WeaponMenuItemEnter(void *MODEL, void *MENU, MenuItemProc *ITEM) {
  Unit802BB9C4 *UNIT;
  ItemRec *WEAPON;
  u8 MIN_RANGE;
  u8 MAX_RANGE;

  BagMenuItemEnter((struct Obj__34 *)MODEL, MENU, ITEM);
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return 0;
  }
  UNIT = lbl_802F99A8.UNIT;
  WEAPON = UnitGetItem(UNIT, (u8)ITEM->W.SOURCE_INDEX)->ITEM;
  MIN_RANGE = min_range(WEAPON);
  MAX_RANGE = max_range(WEAPON);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_MOVE, -1);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  (*(void (*)(void *, u8, u8, u8, u8))&MapMarkWeaponRange)(&lbl_802D49F8, UNIT->UX, UNIT->UY, MIN_RANGE, MAX_RANGE);
  MoveLimitViewOpen();
  return 0;
}
#else
PORT_C_ENTRY s32 WeaponMenuItemEnter(Item80291FC0Base *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  BagMenuItemEnter(MODEL, MENU, ITEM);
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) return 0;

  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  ItemRec *WEAPON = UnitGetItem(UNIT, ITEM->W.SOURCE_INDEX)->ITEM;
  const u8 MIN_RANGE = WEAPON == NULL ? 0 : WEAPON->COMBAT[ITEM_MIN_RANGE];
  const u8 MAX_RANGE = WEAPON == NULL ? 0 : ItemGetMaxRange(WEAPON);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_MOVE, -1);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  MapMarkWeaponRange(&lbl_802D49F8, UNIT->UX, UNIT->UY, MIN_RANGE, MAX_RANGE);
  MoveLimitViewOpen();
  return 0;
}
#endif
#pragma pop

/* tu file WeaponMenuItemLeave */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 WeaponMenuItemLeave(void) {
    MoveLimitViewClose();
    return 0;
}
#pragma pop

/* tu file CommandMenuCancel */
#pragma push
#pragma force_active on
// b in the command menu: closes the help, or the menu to take the move back. after a talk, a trade or a change of
// passengers that is only possible for a unit that can move again
PORT_C_ENTRY s32 CommandMenuCancel(void) {
  if ((u8)HelpIsOpen(&lbl_8033AD68)) {
    return MENU_HELP_CLOSE;
  }
  if (!(u8)MindCanMoveAgain(&lbl_802F99A8) && lbl_802F99A8.USED != 0) {
    return MENU_SOUND_MISS;
  }
  return MENU_CLOSE | MENU_SOUND_CANCEL;
}
#pragma pop

/* tu file CmdPushRockLabel */
#pragma push
#pragma force_active on
// the commands of a unit after its move. each class has its label, its help text, its state and what a does. push a rock
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdPushRockLabel(void) {
  MAP_MENU_TEXT(MessageGet("M\227\216\220\316"));
}
#pragma pop

/* tu file CmdPushRockHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdPushRockHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH\227\216\220\316"));
}
#pragma pop

/* tu file CmdPushRockState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdPushRockState(void) {
  if (lbl_802F99A8.GOES_ON) {
    return MENU_ITEM_HIDDEN;
  }
  return MapObjectFind(&MAP_OBJECTS, lbl_802F99A8.UX, lbl_802F99A8.UY, MAP_EVENT_ROCK) ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdPushRockPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdPushRockPick(void) {
  lbl_802F99A8.MODE = MIND_PUSH_ROCK;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdVortexLabel */
#pragma push
#pragma force_active on
// vortex
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdVortexLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_FLUTTER"));
}
#pragma pop

/* tu file CmdVortexHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdVortexHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH\211H\202\316"));
}
#pragma pop

/* tu file CmdVortexState */
#pragma push
#ifdef __MWERKS__
void *ItemGetByIID(char *);
#else
PORT_C_ENTRY void *ItemGetByIID(const char *);
#endif

#pragma force_active on
// the item IID_FLUTTER is the weapon of the vortex
PORT_C_ENTRY s32 CmdVortexState(void) {
  Unit802BB9C4 *UNIT;
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_FLUTTER) == 0) {
    return MENU_ITEM_HIDDEN;
  }
  UNIT = lbl_802F99A8.UNIT;
  CollectAttackTargets(UNIT, ItemGetByIID("IID_FLUTTER"));
  return (lbl_802F99C0.count == 0) ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdVortexPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdVortexPick(struct Item802920F4 *MODEL, Proc802B0BB8 *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    return MENU_SOUND_MISS;
  }
  lbl_802F99A8.MODE = MIND_VORTEX;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdVortexEnter */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdVortexEnter(void) {
  UnitMarkVortexReach(lbl_802F99A8.UNIT);
  MoveLimitViewOpen();
  return 0;
}
#pragma pop

/* tu file CmdVortexLeave */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdVortexLeave(void) {
    MoveLimitViewClose();
    return 0;
}
#pragma pop

/* tu file CmdRoarLabel */
#pragma push
#pragma force_active on
// roar
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdRoarLabel(void) {
  MAP_MENU_TEXT(MessageGet("M\231\364\232K"));
}
#pragma pop

/* tu file CmdRoarHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdRoarHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH\231\364\232K"));
}
#pragma pop

/* tu file CmdRoarState */
#pragma push
#pragma force_active on
// grey once the unit has roared
PORT_C_ENTRY s32 CmdRoarState(void) {
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_SNARL) == 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (MAP_UNIT_FIELD(FLAGS) & UNIT_ROARED) {
    return MENU_ITEM_GREY;
  }
  CollectRoarTargets(lbl_802F99A8.UNIT);
  return (lbl_802F99C0.count == 0) ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdRoarPick */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
#pragma push
#pragma force_active on
s32 CmdRoarPick(struct Item80292148 *MODEL, Proc802B0BB8 *PROC, void *ITEM_PROC) {
  MenuProc *MENU = PROC_VIEW_OF(MenuProc, PROC);
  const MenuItemProc *ITEM = (const MenuItemProc *)ITEM_PROC;
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    s32 Y;
    s32 X;
    Menu8028E500 *OWNER = MENU->W.MODEL;
    Y = ITEM->W.Y;
    X = ITEM->W.X;
    HelpOpenNote(OWNER->v21() - -X, OWNER->v22() - -Y, MessageGet("MW_SNARL"), PROC);
    return 0;
  }
  lbl_802F99A8.MODE = MIND_ROAR;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file CmdBlessingLabel */
#pragma push
#pragma force_active on
// blessing
PORT_C_ENTRY char *CmdBlessingLabel(void) {
  return MessageGet("M\223V");
}
#pragma pop

/* tu file CmdBlessingHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *CmdBlessingHelp(void) {
  return MessageGet("MH\223V");
}
#pragma pop

/* tu file CmdBlessingState */
#pragma push
#pragma force_active on
// it reaches the hurt friends a heal staff would
PORT_C_ENTRY s32 CmdBlessingState(void) {
  void *UNIT;
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_SKYBLESSING) == 0) {
    return MENU_ITEM_HIDDEN;
  }
  UNIT = lbl_802F99A8.UNIT;
  CollectHealTargets(UNIT, ItemGetByIID("IID_LIVE"));
  return (lbl_802F99C0.count == 0) ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdBlessingPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdBlessingPick(void) {
  lbl_802F99A8.MODE = MIND_BLESSING;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdBoonLabel */
#pragma push
#pragma force_active on
// boon
PORT_C_ENTRY char *CmdBoonLabel(void) {
  return MessageGet("M\222n");
}
#pragma pop

/* tu file CmdBoonHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *CmdBoonHelp(void) {
  return MessageGet("MH\222n");
}
#pragma pop

/* tu file CmdBoonState */
#pragma push
#pragma force_active on
// it reaches the friends in any state a restore staff would
PORT_C_ENTRY s32 CmdBoonState(void) {
  void *UNIT;
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_EARTHBLESSING) == 0) {
    return MENU_ITEM_HIDDEN;
  }
  UNIT = lbl_802F99A8.UNIT;
  CollectRestTargets(UNIT, ItemGetByIID("IID_REST"));
  return (lbl_802F99C0.count == 0) ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdBoonPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdBoonPick(void) {
  lbl_802F99A8.MODE = MIND_BOON;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdChantLabel */
#pragma push
#pragma force_active on
// chant
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdChantLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_CHANT"));
}
#pragma pop

/* tu file CmdChantHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdChantHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMCHANT"));
}
#pragma pop

/* tu file CmdChantState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdChantState(void) {
  if (lbl_802F99A8.GOES_ON) return MENU_ITEM_HIDDEN;
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_CHANT)) {
    CollectChantTargets(lbl_802F99A8.UNIT);
    if (lbl_802F99C0.count) return MENU_ITEM_NORMAL;
  }
  return MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdChantPick */
#pragma push
#pragma force_active on
// a singer in beast form chants for everyone around it
PORT_C_ENTRY s32 CmdChantPick(void) {
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_LYCANTHROPE)) {
    lbl_802F99A8.MODE = MIND_CHANT_ALL;
  } else {
    lbl_802F99A8.MODE = MIND_CHANT;
  }
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdTradePick */
#pragma push
#pragma force_active on
// trade
PORT_C_ENTRY s32 CmdTradePick(void) {
  lbl_802F99A8.MODE = MIND_TRADE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdTradeState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdTradeState(void) {
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.USED & USED_TRADE) {
    return MENU_ITEM_HIDDEN;
  }
  CollectTradeTargets(PORT_CAST(Unit802BB9C4 *, lbl_802F99A8.UNIT), -1);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdDemandLabel */
#pragma push
#pragma force_active on
// demand, what the hero asks of the partner's army
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdDemandLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_DEMAND"));
}
#pragma pop

/* tu file CmdDemandHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdDemandHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_DEMAND"));
}
#pragma pop

/* tu file CmdDemandState */
#pragma push
PORT_C_ENTRY s32 ForceGetCount(UnitList802D4744 *LIST);
#ifdef __MWERKS__
u8 BMHasOrders(void *);
#else
PORT_C_ENTRY s32 BMHasOrders(void *);
#endif

#pragma force_active on
PORT_C_ENTRY s32 CmdDemandState(void) {
  if (!UnitTstSkill(MAP_UNIT_SKILLS, SID_HERO)) {
    return MENU_ITEM_HIDDEN;
  }
  if (ForceGetCount(lbl_802D4744 + FACTION_BROTHER) == 0) {
    return MENU_ITEM_HIDDEN;
  }
  return BMHasOrders(&lbl_8033A708) == 0 ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdDemandColour */
#pragma push
#ifdef __MWERKS__
M2C_UNK Gfx2DSetGXColor(s32 *);
s32 *TextColorGet(u8 idx);
#else
#include "game/proto/text_color_get.h"
PORT_C_ENTRY void Gfx2DSetGXColor(GXColor COLOR);
#endif

#pragma force_active on
// the colour of its label
PORT_C_ENTRY void CmdDemandColour(void) {
  #ifdef __MWERKS__
  s32 COLOR;

    COLOR = *TextColorGet(6);
    Gfx2DSetGXColor(&COLOR);
#else
    Gfx2DSetGXColor(*TextColorGet(6));
#endif
}
#pragma pop

/* tu file CmdDemandPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdDemandPick(struct Item802922EC *MODEL, Proc802B0BB8 *MENU) {
  lbl_802F99A8.MODE = MIND_DEMAND;
  OrderMenuOpen(MENU);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdOrderLabel */
#pragma push
#pragma force_active on
// order, what the hero tells its own army
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdOrderLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_ORDER"));
}
#pragma pop

/* tu file CmdOrderHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdOrderHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_ORDER"));
}
#pragma pop

/* tu file CmdOrderState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdOrderState(void) {
  if (!UnitTstSkill(MAP_UNIT_SKILLS, SID_HERO)) {
    return MENU_ITEM_HIDDEN;
  }
  if (ForceGetCount(lbl_802D4744) <= 1) {
    return MENU_ITEM_HIDDEN;
  }
  return BMHasOrders(&lbl_8033A708) == 0 ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdOrderColour */
#pragma push
#pragma force_active on
// the colour of its label
PORT_C_ENTRY void CmdOrderColour(void) {
  #ifdef __MWERKS__
  s32 COLOR;

    COLOR = *TextColorGet(7);
    Gfx2DSetGXColor(&COLOR);
#else
    Gfx2DSetGXColor(*TextColorGet(7));
#endif
}
#pragma pop

/* tu file CmdOrderPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdOrderPick(struct Item80292340 *MODEL, Proc802B0BB8 *MENU) {
  lbl_802F99A8.MODE = MIND_ORDER;
  OrderMenuOpen(MENU);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdReinforceLabel */
#pragma push
#pragma force_active on
// reinforcements, which come twice at most
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdReinforceLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_ZOEN"));
}
#pragma pop

/* tu file CmdReinforceHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdReinforceHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMRF"));
}
#pragma pop

/* tu file CmdReinforceState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdReinforceState(void) {
  if (!UnitTstSkill(MAP_UNIT_SKILLS, SID_REINFORCEMENTS)) return MENU_ITEM_HIDDEN;
  if (lbl_8033A708.F50 >= 2) return MENU_ITEM_HIDDEN;
  if (lbl_802F99A8.GOES_ON != 0) return MENU_ITEM_HIDDEN;
  return MapGetReinforcements(0) == 0 ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdReinforcePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdReinforcePick(struct Item80292394 *MODEL, Proc802B0BB8 *MENU) {
  lbl_802F99A8.MODE = MIND_REINFORCE;
  MenuOpen(&lbl_8031C670, MENU, 0);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdStealLabel */
#pragma push
#pragma force_active on
// steal
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdStealLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_STEAL"));
}
#pragma pop

/* tu file CmdStealHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdStealHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMSTEAL"));
}
#pragma pop

/* tu file CmdStealState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdStealState(void) {
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_STEAL) == 0) {
    return MENU_ITEM_HIDDEN;
  }
  CollectStealTargets(lbl_802F99A8.UNIT);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdStealPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdStealPick(void) {
  lbl_802F99A8.MODE = MIND_STEAL;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdEscapeLabel */
#pragma push
#pragma force_active on
// escape
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdEscapeLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_ESC"));
}
#pragma pop

/* tu file CmdEscapeHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdEscapeHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMESC")));
}
#pragma pop

/* tu file CmdEscapeState */
#pragma push
#ifdef __MWERKS__
u8 EventHasPoke(s32 arg0, u8 arg1, u8 arg2);
#else
#include "game/proto/event_runner.h"
#endif

#pragma force_active on
PORT_C_ENTRY s32 CmdEscapeState(void) {
  if (lbl_802F99A8.GOES_ON) {
    return MENU_ITEM_HIDDEN;
  }
  return !EventHasPoke(MIND_ESCAPE, MAP_UNIT_FIELD(UX), MAP_UNIT_FIELD(UY)) ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdEscapePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdEscapePick(struct Item8029243C *MODEL, Proc802B0BB8 *MENU) {
  lbl_802F99A8.MODE = MIND_ESCAPE;
  MenuOpen(&lbl_8031C664, MENU, 0);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdDoorLabel */
#pragma push
#pragma force_active on
// open a door
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdDoorLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_DOOR")));
}
#pragma pop

/* tu file CmdDoorHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdDoorHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_DOOR")));
}
#pragma pop

/* tu file CmdDoorGreyText */
#pragma push
#pragma force_active on
// what the menu says when it is grey
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdDoorGreyText(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MW_DOOR")));
}
#pragma pop

/* tu file CmdDoorMind */
#pragma push
#pragma force_active on
// the mind it sets and what the key has to open
PORT_C_ENTRY s32 CmdDoorMind(void) {
    return MIND_OPEN_DOOR;
}
#pragma pop

/* tu file CmdDoorOpens */
#pragma push
#pragma force_active on
PORT_C_ENTRY void CmdDoorOpens(s8 *OPENS) {
    *OPENS = OPENS_DOORS;
}
#pragma pop

/* tu file CmdOpenState */
#pragma push
#pragma cplusplus on

// the OPENS bits as the native code hands them over
struct OpensBits {
    u8 f;
    OpensBits() {}
    OpensBits(const OpensBits &o) : f(o.f) {}
};

// Item80292490 for mwcc
struct KeyCommand {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual char *v19();
    virtual s8 v20();
    virtual OpensBits v21();
};

extern "C" {
#ifdef __MWERKS__
OpensBits UnitGetKeyKinds(void *arg0);
void CollectLocksForKey(void *arg0, const OpensBits &arg1);
#else
void CollectLocksForKey(Unit802BB9C4 *arg0, u8 arg1);
#endif

#pragma push
#pragma force_active on
// state of the commands for doors and chests: hidden with nothing to open or no way to open it, grey when only the gold is
// missing
#ifdef __MWERKS__
s32 CmdOpenState(KeyCommand *MODEL) {
    OpensBits CAN_OPEN;
    void *UNIT;

    if (lbl_802F99A8.GOES_ON != 0) {
        return MENU_ITEM_HIDDEN;
    }
    CAN_OPEN = UnitGetKeyKinds(lbl_802F99A8.UNIT);
    if (!(CAN_OPEN.f & (OPENS_FREE | OPENS_FOR_GOLD | OPENS_NO_GOLD)) && !(u8)(CAN_OPEN.f & MODEL->v21().f)) {
        return MENU_ITEM_HIDDEN;
    }
    UNIT = lbl_802F99A8.UNIT;
    CollectLocksForKey(UNIT, MODEL->v21());
    if (lbl_802F99C0.count == 0) {
        return MENU_ITEM_HIDDEN;
    }
    if ((CAN_OPEN.f & OPENS_NO_GOLD) && !(u8)(CAN_OPEN.f & MODEL->v21().f)) {
        return MENU_ITEM_GREY;
    }
    return MENU_ITEM_NORMAL;
}
#else
s32 CmdOpenState(Item80292490 *MODEL) {
  if (lbl_802F99A8.GOES_ON != 0) return MENU_ITEM_HIDDEN;
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  u8 FLAGS;
  const s8 KIND = MODEL->v21().f;
  UnitGetKeyKinds(&FLAGS, UNIT);
  if (!(FLAGS & (OPENS_FREE | OPENS_FOR_GOLD | OPENS_NO_GOLD)) && !(FLAGS & KIND)) return MENU_ITEM_HIDDEN;
  CollectLocksForKey(UNIT, KIND);
  if (lbl_802F99C0.count == 0) return MENU_ITEM_HIDDEN;
  return (FLAGS & OPENS_NO_GOLD) && !(FLAGS & KIND) ? MENU_ITEM_GREY : MENU_ITEM_NORMAL;
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file CmdChestOpens */
#pragma push
#pragma force_active on
PORT_C_ENTRY void CmdChestOpens(s8 *OPENS) {
    *OPENS = OPENS_CHESTS;
}
#pragma pop

/* tu file CmdOpenPick */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/menu/vslots_ui.h"

extern "C" {
#ifdef __MWERKS__
s32 UnitFindKey(u8 *arg0, OpensBits arg1);
#endif

// notes the mind, what the unit can open and the bag slot of the key, -1 when it needs none
#ifdef __MWERKS__
s32 CmdOpenPick(KeyCommand *MODEL, UiOwner23 *MENU, UiEvent *ITEM) {
    s32 KEY;
    OpensBits CAN_OPEN;
    s16 Y;
    s16 X;
    u8 *UNIT;
    VSlots23 *OWNER;

    if (ITEM->f39 != 0) {
        OWNER = MENU->f3C;
        Y = ITEM->y;
        X = ITEM->x;
        HelpOpenNote(OWNER->v21() - -X, OWNER->v22() - -Y, MODEL->v19(), MENU);
        return 0;
    }
    lbl_802F99A8.MODE = MODEL->v20();
    CAN_OPEN = (*(OpensBits (*)(Unit802BB9C4 *))&UnitGetKeyKinds)(lbl_802F99A8.UNIT);
    (*(void (*)(G802F99A8 *, OpensBits))&MindSetKey)(&lbl_802F99A8, CAN_OPEN);
    {
        G802F99A8 *MIND = &lbl_802F99A8;
        UNIT = (u8 *)MIND->UNIT;
        KEY = UnitFindKey(UNIT, MODEL->v21());
    }
    lbl_802F99A8.SSLOT = KEY >= 0 ? KEY + 4 : -1;
    return MENU_CLOSE | MENU_SOUND_SELECT;
}
#else
s32 CmdOpenPick(Item80292490 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    HelpOpenNote(MENU->W.MODEL->v21() + ITEM->W.X, MENU->W.MODEL->v22() + ITEM->W.Y, MODEL->v19(), MENU);
    return 0;
  }
  u8 FLAGS;
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  lbl_802F99A8.MODE = MODEL->v20();
  UnitGetKeyKinds(&FLAGS, UNIT);
  MindSetKey(&lbl_802F99A8, &FLAGS);
  const u8 OPENS = MODEL->v21().f;
  const s32 KEY = UnitFindKey(UNIT, &OPENS);
  lbl_802F99A8.SSLOT = KEY >= 0 ? KEY + 4 : -1;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#endif
#pragma force_active off
}
#pragma pop

/* tu file CmdChestMind */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdChestMind(void) {
    return MIND_OPEN_CHEST;
}
#pragma pop

/* tu file CmdChestGreyText */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdChestGreyText(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MW_TBOX")));
}
#pragma pop

/* tu file CmdChestLabel */
#pragma push
#pragma force_active on
// open a chest
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdChestLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_TBOX")));
}
#pragma pop

/* tu file CmdChestHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdChestHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_TBOX")));
}
#pragma pop

/* tu file CmdVisitLabel */
#pragma push
#pragma force_active on
// visit
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdVisitLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_VISIT")));
}
#pragma pop

/* tu file CmdVisitHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdVisitHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMVISIT")));
}
#pragma pop

/* tu file CmdVisitState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdVisitState(void) {
  if (lbl_802F99A8.GOES_ON) {
    return MENU_ITEM_HIDDEN;
  }
  return !EventHasPoke(MIND_VISIT, MAP_UNIT_FIELD(UX), MAP_UNIT_FIELD(UY)) ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdVisitPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdVisitPick(void) {
  lbl_802F99A8.MODE = MIND_VISIT;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdTakeIcon */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdTakeIcon(void) {
    return 0;
}
#pragma pop

/* tu file CmdTakeLabel */
#pragma push
#pragma force_active on
// take over the passenger of a neighbour
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdTakeLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_CRECV")));
}
#pragma pop

/* tu file CmdTakeHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdTakeHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMCR")));
}
#pragma pop

/* tu file CmdTakeState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdTakeState(void) {
  if (lbl_802F99A8.USED & USED_PASSENGER) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (MAP_UNIT_FIELD(FLAGS) & UNIT_CARRIES) {
    return MENU_ITEM_HIDDEN;
  }
  CollectTakeTargets(lbl_802F99A8.UNIT);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdTakePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdTakePick(void) {
  lbl_802F99A8.MODE = MIND_TAKE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdGiveIcon */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdGiveIcon(void) {
    return 0;
}
#pragma pop

/* tu file CmdGiveLabel */
#pragma push
#pragma force_active on
// hand the passenger to a neighbour
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdGiveLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_CSEND")));
}
#pragma pop

/* tu file CmdGiveHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdGiveHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMCS")));
}
#pragma pop

/* tu file CmdGiveState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdGiveState(void) {
  s32 UNIT_FLAGS;
  if (lbl_802F99A8.USED & USED_PASSENGER) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  UNIT_FLAGS = MAP_UNIT_FIELD(FLAGS);
  if (!(UNIT_FLAGS & UNIT_CARRIES)) {
    return MENU_ITEM_HIDDEN;
  }
  if (UNIT_FLAGS & UNIT_KEEPS_PASSENGER) {
    return MENU_ITEM_HIDDEN;
  }
  CollectGiveTargets(lbl_802F99A8.UNIT);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdGivePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdGivePick(void) {
  lbl_802F99A8.MODE = MIND_GIVE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdStaffMessageId */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *CmdStaffMessageId(void) {
  return "MID_Rod";
}
#pragma pop

/* tu file CmdStaffIcon */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdStaffIcon(void) {
    return 0;
}
#pragma pop

/* tu file CmdStaffLabel */
#pragma push
#pragma force_active on
// use a staff
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdStaffLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_ROD")));
}
#pragma pop

/* tu file CmdStaffHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdStaffHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMROD")));
}
#pragma pop

/* tu file CmdStaffState */
#pragma push
u8 UnitCanCast(Unit802BB9C4 *, ItemRec *);
PORT_C_BEGIN
s32 ItemIsUseful(void *arg0, char **arg1);
PORT_C_END

#pragma force_active on
PORT_C_ENTRY s32 CmdStaffState(void) {
  Unit802BB9C4 *UNIT;
  s32 i;
  ItemSlot *SLOT;
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  UNIT = lbl_802F99A8.UNIT;
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if (UnitCanCast(UNIT, SLOT->ITEM) && (u8)ItemIsUseful(lbl_802F99A8.UNIT, (char **)SLOT->ITEM)) {
      return MENU_ITEM_NORMAL;
    }
  }
  return MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdStaffPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdStaffPick(void) {
  lbl_802F99A8.MODE = MIND_STAFF;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdDropMessageId */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *CmdDropMessageId(void) {
  return "MID_Dropoff";
}
#pragma pop

/* tu file CmdDropIcon */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdDropIcon(void) {
    return 0;
}
#pragma pop

/* tu file CmdDropLabel */
#pragma push
#pragma force_active on
// set the passenger down
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdDropLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_DROPOFF")));
}
#pragma pop

/* tu file CmdDropHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdDropHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMGOF")));
}
#pragma pop

/* tu file CmdDropState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdDropState(void) {
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.UNIT->LINK == 0) {
    return MENU_ITEM_HIDDEN;
  }
  if (MAP_UNIT_FIELD(FLAGS) & UNIT_KEEPS_PASSENGER) {
    return MENU_ITEM_HIDDEN;
  }
  CollectDropTiles(lbl_802F99A8.UNIT);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdDropPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdDropPick(void) {
  lbl_802F99A8.MODE = MIND_DROP;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdRescueMessageId */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *CmdRescueMessageId(void) {
  return "MID_Rescue";
}
#pragma pop

/* tu file CmdRescueIcon */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdRescueIcon(void) {
    return 0;
}
#pragma pop

/* tu file CmdRescueLabel */
#pragma push
#pragma force_active on
// rescue. the skill savior has words of its own
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdRescueLabel(void) {
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_RESCUEP)) {
    MAP_MENU_TEXT(MessageGet("MMM_RESCUEP"));
  } else {
    MAP_MENU_TEXT(MessageGet("MMM_RESCUE"));
  }
}
#pragma pop

/* tu file CmdRescueHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdRescueHelp(void) {
  if (UnitTstSkill(MAP_UNIT_SKILLS, SID_RESCUEP)) {
    MAP_MENU_TEXT(MessageGet("MH_MMRESP"));
  } else {
    MAP_MENU_TEXT(MessageGet("MH_MMRESC"));
  }
}
#pragma pop

/* tu file CmdRescueState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdRescueState(void) {
  if (lbl_802F99A8.GOES_ON) {
    return MENU_ITEM_HIDDEN;
  }
  if (MAP_UNIT_FIELD(FLAGS) & (UNIT_CARRIES | UNIT_CARRIED)) {
    return MENU_ITEM_HIDDEN;
  }
  CollectRescueTargets(lbl_802F99A8.UNIT);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdRescuePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdRescuePick(void) {
  lbl_802F99A8.MODE = MIND_RESCUE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdSmiteMessageId */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *CmdSmiteMessageId(void) {
  return "MID_Tackle2";
}
#pragma pop

/* tu file CmdSmiteIcon */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdSmiteIcon(void) {
    return 0;
}
#pragma pop

/* tu file CmdSmiteLabel */
#pragma push
#pragma force_active on
// smite, a shove by two tiles
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdSmiteLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_TACKLE2")));
}
#pragma pop

/* tu file CmdSmiteHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdSmiteHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMT2")));
}
#pragma pop

/* tu file CmdSmiteState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdSmiteState(void) {
  if (!UnitTstSkill(MAP_UNIT_SKILLS, SID_TACKLE2)) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  CollectShoveTargets(lbl_802F99A8.UNIT, 2);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdSmitePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdSmitePick(void) {
  lbl_802F99A8.MODE = MIND_SMITE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdShoveMessageId */
#pragma push
#pragma force_active on
PORT_C_ENTRY char *CmdShoveMessageId(void) {
  return "MID_Tackle";
}
#pragma pop

/* tu file CmdShoveLabel */
#pragma push
#pragma force_active on
// shove
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdShoveLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_TACKLE1")));
}
#pragma pop

/* tu file CmdShoveHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdShoveHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMT1")));
}
#pragma pop

/* tu file CmdShoveState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdShoveState(void) {
  if (!UnitTstSkill(MAP_UNIT_SKILLS, SID_TACKLE)) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  CollectShoveTargets(lbl_802F99A8.UNIT, 1);
  return lbl_802F99C0.count ? MENU_ITEM_NORMAL : MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdShovePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdShovePick(void) {
  lbl_802F99A8.MODE = MIND_SHOVE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdShooterLabel */
#pragma push
#pragma force_active on
// fire a shooter
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdShooterLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_SH")));
}
#pragma pop

/* tu file CmdShooterHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdShooterHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMSH")));
}
#pragma pop

/* tu file CmdShooterState */
#pragma push
#ifdef __MWERKS__
void CollectShooterTargets(Unit802BB9C4 *, EvEntry80335B58 *);
#endif

#pragma force_active on
// grey when it has no shots left
PORT_C_ENTRY s32 CmdShooterState(void) {
  Unit802BB9C4 *UNIT;
  EvEntry80335B58 *SHOOTER;

  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  UNIT = lbl_802F99A8.UNIT;
  if (!UnitTstSkill(UNIT->SKILLS, SID_SHOOT)) {
    return MENU_ITEM_HIDDEN;
  }
  SHOOTER = MapObjectFind(&MAP_OBJECTS, UNIT->UX, UNIT->UY, MAP_EVENT_SHOOTER);
  if (SHOOTER == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  CollectShooterTargets(lbl_802F99A8.UNIT, SHOOTER);
  if (lbl_802F99C0.count == 0) {
    return MENU_ITEM_HIDDEN;
  }
  return SHOOTER->SHOTS == 0 ? MENU_ITEM_GREY : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdShooterPick */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

// an onager is aimed at a tile, the others at a unit
#pragma force_active on
extern "C" s32 CmdShooterPick(struct Item802927F0 *MODEL, MenuProc *MENU, MenuItemProc *ITEM) {
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    s16 Y;
    s16 X;
    Menu8028E500 *OWNER = MENU->W.MODEL;
    Y = ITEM->W.Y;
    X = ITEM->W.X;
    HelpOpenNote(OWNER->v21() - -X, OWNER->v22() - -Y, MessageGet("MW_SHOOT"), MENU);
    return 0;
  } else {
    EvEntry80335B58 *SHOOTER = MapObjectFind(&MAP_OBJECTS, x_of(lbl_802F99A8.UNIT), y_of(lbl_802F99A8.UNIT), MAP_EVENT_SHOOTER);
    ItemRec *ONAGER = (ItemRec *)ItemGetByIID("IID_ONAGER");
    if (SHOOTER->ITEM == ONAGER->uidx) {
      lbl_802F99A8.MODE = MIND_SHOOTER_TILE;
    } else {
      lbl_802F99A8.MODE = MIND_SHOOTER;
    }
    return MENU_CLOSE | MENU_SOUND_SELECT;
  }
}
#pragma pop

/* tu file CmdShooterEnter */
#pragma push
#pragma force_active on
// the cursor is on it: shows its range on the map
PORT_C_ENTRY s32 CmdShooterEnter(void) {
  EvEntry80335B58 *SHOOTER;
  ItemRec *WEAPON;
  u8 MIN_RANGE;
  u8 AT_Y;
  u8 AT_X;

  MapFillGrid(&lbl_802D49F8, MAP_GRID_MOVE, -1);
  MapFillGrid(&lbl_802D49F8, MAP_GRID_REACH, 0);
  MapUseOwnGrid(&lbl_802D49F8, MAP_GRID_COST);
  SHOOTER = MapObjectFind(&MAP_OBJECTS, lbl_802F99A8.UX, lbl_802F99A8.UY, MAP_EVENT_SHOOTER);
  WEAPON = (ItemRec *)ItemGetByIndex(SHOOTER->ITEM);
  MIN_RANGE = WEAPON->COMBAT[ITEM_MIN_RANGE];
  AT_Y = SHOOTER->uy;
  AT_X = SHOOTER->ux;
  MapMarkWeaponRange(&lbl_802D49F8, AT_X, AT_Y, MIN_RANGE, ItemGetMaxRange(WEAPON));
  MapCutShooterRange(&lbl_802D49F8, SHOOTER->ux, SHOOTER->uy, SHOOTER->arg);
  MoveLimitViewOpen();
  return 0;
}
#pragma pop

/* tu file CmdShooterLeave */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdShooterLeave(void) {
    MoveLimitViewClose();
    return 0;
}
#pragma pop

/* tu file CmdGambleLabel */
#pragma push
#pragma force_active on
// gamble
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdGambleLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_GAMBLE")));
}
#pragma pop

/* tu file CmdGambleHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdGambleHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMGAM")));
}
#pragma pop

/* tu file CmdGamblePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdGamblePick(void) {
  lbl_802F99A8.MODE = MIND_GAMBLE;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdGambleState */
#pragma push
#pragma force_active on
// needs the skill and a weapon that reaches an enemy
PORT_C_ENTRY s32 CmdGambleState(void) {
  s32 i;
  ItemSlot *SLOT;

  if (lbl_802F99A8.GOES_ON) {
    return MENU_ITEM_HIDDEN;
  }
  if (!UnitTstSkill(MAP_UNIT_SKILLS, SID_GAMBLE)) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.GOES_ON) {
    return MENU_ITEM_HIDDEN;
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(lbl_802F99A8.UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if ((*ItemGetFlags(SLOT) & ITEM_WEAPON) && UnitCanWield(lbl_802F99A8.UNIT, SLOT->ITEM)) {
      CollectAttackTargets(lbl_802F99A8.UNIT, SLOT->ITEM);
      if (lbl_802F99C0.count != 0) {
        return MENU_ITEM_NORMAL;
      }
    }
  }
  return MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdAttackEnter */
#pragma push
#pragma force_active on
// the cursor is on it: shows how far the unit can attack from here
PORT_C_ENTRY s32 CmdAttackEnter(void) {
  UnitMarkStrikesHere(lbl_802F99A8.UNIT);
  MoveLimitViewOpen();
  return 0;
}
#pragma pop

/* tu file CmdAttackLeave */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdAttackLeave(void) {
    MoveLimitViewClose();
    return 0;
}
#pragma pop

/* tu file CmdBreakLabel */
#pragma push
#pragma force_active on
// break a wall, a door or another object
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdBreakLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_DBR")));
}
#pragma pop

/* tu file CmdBreakHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdBreakHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_FRAG")));
}
#pragma pop

/* tu file CmdBreakPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdBreakPick(void) {
  lbl_802F99A8.MODE = MIND_BREAK;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdBreakState */
#pragma push
#pragma force_active on
// needs a weapon that reaches such an object
PORT_C_ENTRY s32 CmdBreakState(void) {
  ItemSlot *SLOT;
  s32 i;

  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(lbl_802F99A8.UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if ((*ItemGetFlags(SLOT) & ITEM_WEAPON) && UnitCanWield(lbl_802F99A8.UNIT, SLOT->ITEM)) {
      CollectBreakTargets(lbl_802F99A8.UNIT, SLOT->ITEM);
      if (lbl_802F99C0.count != 0) {
        return MENU_ITEM_NORMAL;
      }
    }
  }
  return MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdAttackLabel */
#pragma push
#pragma force_active on
// attack
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdAttackLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_ATTACK")));
}
#pragma pop

/* tu file CmdAttackHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdAttackHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMATK")));
}
#pragma pop

/* tu file CmdAttackPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdAttackPick(void) {
  lbl_802F99A8.MODE = MIND_ATTACK;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdAttackState */
#pragma push
#pragma force_active on
// needs a weapon that reaches an enemy
PORT_C_ENTRY s32 CmdAttackState(void) {
  ItemSlot *SLOT;
  s32 i;

  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  for (i = 0; i < 4; i++) {
    SLOT = UnitGetItem(lbl_802F99A8.UNIT, i);
    if (SLOT->ITEM == NULL) {
      break;
    }
    if ((*ItemGetFlags(SLOT) & ITEM_WEAPON) && UnitCanWield(lbl_802F99A8.UNIT, SLOT->ITEM)) {
      CollectAttackTargets(lbl_802F99A8.UNIT, SLOT->ITEM);
      if (lbl_802F99C0.count != 0) {
        return MENU_ITEM_NORMAL;
      }
    }
  }
  return MENU_ITEM_HIDDEN;
}
#pragma pop

/* tu file CmdItemsLabel */
#pragma push
#pragma force_active on
// items
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdItemsLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_ITEM")));
}
#pragma pop

/* tu file CmdItemsHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdItemsHelp(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MH_MMI")));
}
#pragma pop

/* tu file CmdItemsState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdItemsState(void) {
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  return UnitHasNoItems((Unit802BB9C4 *)lbl_802F99A8.UNIT) ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdItemsPick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdItemsPick(void) {
  lbl_802F99A8.MODE = MIND_ITEMS;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdTalkLabel */
#pragma push
#pragma force_active on
// talk
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdTalkLabel(void) {
  MAP_MENU_TEXT(MessageGet((char *)((u8 *)"MMM_TALK")));
}
#pragma pop

/* tu file CmdTalkHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdTalkHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMTALK"));
}
#pragma pop

/* tu file CmdTalkState */
#pragma push
#pragma force_active on
// grey under silence
PORT_C_ENTRY s32 CmdTalkState(void) {
  if (lbl_802F99A8.USED & USED_TALK) {
    return MENU_ITEM_HIDDEN;
  }
  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  CollectTalkTargets(lbl_802F99A8.UNIT);
  if (lbl_802F99C0.count == 0) {
    return MENU_ITEM_HIDDEN;
  }
  return lbl_802F99A8.UNIT->ST.SILENCE ? MENU_ITEM_GREY : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdTalkPick */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
#pragma push
#pragma force_active on
s32 CmdTalkPick(struct Item80292994 *MODEL, Proc802B0BB8 *PROC, void *ITEM_PROC) {
  MenuProc *MENU = PROC_VIEW_OF(MenuProc, PROC);
  const MenuItemProc *ITEM = (const MenuItemProc *)ITEM_PROC;
  if (ITEM->W.STATE != MENU_ITEM_NORMAL) {
    s32 Y;
    s32 X;
    Menu8028E500 *OWNER = MENU->W.MODEL;
    Y = ITEM->W.Y;
    X = ITEM->W.X;
    HelpOpenNote(OWNER->v21() - -X, OWNER->v22() - -Y, MessageGet("MW_TALK"), PROC);
    return 0;
  }
  lbl_802F99A8.MODE = MIND_TALK;
  return MENU_CLOSE | MENU_SOUND_SELECT;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file CmdArriveLabel */
#pragma push
#pragma force_active on
// arrive
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdArriveLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_ARR"));
}
#pragma pop

/* tu file CmdArriveHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdArriveHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMARR"));
}
#pragma pop

/* tu file CmdArriveState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdArriveState(void) {
  if (lbl_802F99A8.GOES_ON) {
    return MENU_ITEM_HIDDEN;
  }
  return !EventHasPoke(MIND_ARRIVE, MAP_UNIT_FIELD(UX), MAP_UNIT_FIELD(UY)) ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdArrivePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdArrivePick(struct Item802929E8 *MODEL, Proc802B0BB8 *MENU) {
  lbl_802F99A8.MODE = MIND_ARRIVE;
  MenuOpen(&lbl_8031C658, MENU, 0);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdSeizeLabel */
#pragma push
#pragma force_active on
// seize, for the hero only
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdSeizeLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_CONQ"));
}
#pragma pop

/* tu file CmdSeizeHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdSeizeHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMCONQ"));
}
#pragma pop

/* tu file CmdSeizeState */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdSeizeState(void) {
  Unit802BB9C4 *UNIT;

  if (lbl_802F99A8.GOES_ON != 0) {
    return MENU_ITEM_HIDDEN;
  }
  UNIT = lbl_802F99A8.UNIT;
  if (SkillSetFind(UNIT->SKILLW, SID_HERO) == NULL) {
    return MENU_ITEM_HIDDEN;
  }
  return EventHasPoke(MIND_SEIZE, UNIT->UX, UNIT->UY) == 0 ? MENU_ITEM_HIDDEN : MENU_ITEM_NORMAL;
}
#pragma pop

/* tu file CmdSeizePick */
#pragma push
#pragma force_active on
PORT_C_ENTRY s32 CmdSeizePick(struct Item80292A3C *MODEL, Proc802B0BB8 *MENU) {
  lbl_802F99A8.MODE = MIND_SEIZE;
  MenuOpen(&lbl_8031C64C, MENU, 0);
  return MENU_SOUND_SELECT;
}
#pragma pop

/* tu file CmdWaitLabel */
#pragma push
#pragma force_active on
// wait
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdWaitLabel(void) {
  MAP_MENU_TEXT(MessageGet("MMM_TAIKI"));
}
#pragma pop

/* tu file CmdWaitHelp */
#pragma push
#pragma force_active on
PORT_C_ENTRY MAP_MENU_TEXT_RESULT CmdWaitHelp(void) {
  MAP_MENU_TEXT(MessageGet("MH_MMTAIKI"));
}
#pragma pop
