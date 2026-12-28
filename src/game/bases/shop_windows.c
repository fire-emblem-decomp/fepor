#include "m2c/m2c_prelude.h"
#include "game/proto/item.h"
#include "game/proto/item_accessors.h"
#include "game/proto/text_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/item_functions_apart.h"
#include "game/proto/unit_stats.h"
#include "game/proto/text_draw.h"
#include "game/proto/bases_draw.h"
#include "game/proto/text_color_get.h"
#include "game/item/item_slot.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/unit/unit_lists.h"
#include "game/item/convoy_items.h"
#include "game/item/item_ids.h"
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#pragma force_active off

// the small windows of the base and its shops that say what the selected item costs, how much gold there is, and how many of the item the
// army has. TextQueue takes a TextColor

PORT_C_BEGIN
extern char lbl_802837F8[];
PORT_C_END
#define STR_WORD (lbl_802837F8 + 0x69) // "%s"
#define STR_HAVE (lbl_802837F8 + 0x6C) // "MESS_SHOPINFO_HAVE"
#define STR_COLON (lbl_802837F8 + 0x7F)
#define STR_DASHES_5 (lbl_802837F8 + 0x82)
// the words behind a number of items and behind an amount of gold
#define STR_NUM (lbl_802837F8 + 0x8D) // "MESS_SHOPINFO_NUM"
#define STR_CAPACITY (lbl_802837F8 + 0x9F) // "MESS_SHOPINFO_CAPACITY"
#define STR_OUT_OF (lbl_802837F8 + 0xB6) // one number out of another
#define STR_CONVOY (lbl_802837F8 + 0xC7) // "MMM_YUSO"
#define STR_COST (lbl_802837F8 + 0xE5) // "MESS_SHOPINFO_COST"
#define STR_GOLD (lbl_802837F8 + 0xF8) // "MESS_SHOPINFO_GOLD"
#define STR_DASHES_4 (lbl_802837F8 + 0x10B)
#define STR_MONEY (lbl_802837F8 + 0x114) // "MESS_SHOPINFO_MONEY"

// how high a line of the first window is, and one of the other three
#define CONVOY_LINE 28
#define PRICE_LINE 32
#define CONVOY_SLOTS 200

#pragma pool_strings on
#pragma readonly_strings on
// the strings of the file and those before it, in the original's order. the function itself is stripped
static void SEED_STRINGS(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
  P[16] = "\202\310\202\265";
  P[17] = "\203v\203\214\203C\203\204\201[";
  P[18] = "\202b\202o";
  P[19] = "-";
  P[20] = "C";
  P[21] = "B";
  P[22] = "A";
  P[23] = "%s";
  P[24] = "MESS_SHOPINFO_HAVE";
  P[25] = "\201F";
  P[26] = "\201|\201|\201|\201|\201|";
  P[27] = "MESS_SHOPINFO_NUM";
  P[28] = "MESS_SHOPINFO_CAPACITY";
  P[29] = "#C02%3d#C0c\201^%3d";
  P[30] = "MMM_YUSO";
  P[31] = "\201|\201|\201|\201|\201|\201|\201|\201|\201|\201|";
  P[32] = "MESS_SHOPINFO_COST";
  P[33] = "MESS_SHOPINFO_GOLD";
  P[34] = "\201|\201|\201|\201|";
  P[35] = "MESS_SHOPINFO_MONEY";
  P[36] = "\201|\201|\201|\201|\201|\201|";
}

#pragma push
#pragma cplusplus on
#include "game/proto/item_functions_apart.h"

extern "C" {
void Gfx2DStateBegin(void);
void Gfx2DStateMoveDepth(f32 STEP);
void Gfx2DStateTexture(void *TEXTURE, u16 FLAGS);
void Gfx2DStateEnd(void);
// 1 and -1
extern const f32 lbl_80379190;
extern const f32 lbl_80379194;
}

#include "game/menu/ui_constructors.h"

#pragma optimization_level 2
#pragma force_active on
// what the three lines show, by F3C: 0 the convoy, how full it is and how many of the item it has, 1 the same with the item in place of
// "convoy", 2 as 0 without a number
extern "C" void ConvoyWindowDrawLines(V802A0278 *WINDOW, BasesListProc *OWNER) {
  s16 Y;

  WINDOW->V3(OWNER);
  Y = WINDOW->TEXT_Y;
  Y = (Y + (CONVOY_LINE - TextLineHeight(-1, lbl_80379190))) >> 1;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(lbl_80379194);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  switch (WINDOW->MODE) {
  case 0:
  case 2:
    WINDOW->V9(Y);
    break;
  case 1:
    WINDOW->V10(Y);
    break;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  switch (WINDOW->MODE) {
  case 0:
  case 2:
    WINDOW->V10(Y + CONVOY_LINE);
    break;
  case 1:
    WINDOW->V12(Y + CONVOY_LINE);
    break;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  switch (WINDOW->MODE) {
  case 0:
  case 1:
    WINDOW->V11(Y + 2 * CONVOY_LINE, 1);
    break;
  case 2:
    WINDOW->V11(Y + 2 * CONVOY_LINE, 0);
    break;
  }
}
#pragma pop

#pragma push
#pragma cplusplus on

#include "game/proto/item_draw.h"
static inline s16 text_x(const V802A0278 *WINDOW) { return WINDOW->TEXT_X; }
#pragma force_active on
// the icon and the name of the selected item
extern "C" void ConvoyWindowDrawItem(const V802A0278 *WINDOW, s16 Y) {
  ItemSlot SLOT;
  s32 LEFT;
  s16 X;
  s16 OFFSET;

  ItemSlotConstruct(&SLOT);
  ItemSlotSetItem(&SLOT, WINDOW->SELECTED);
  LEFT = text_x(WINDOW);
  OFFSET = (CONVOY_LINE - TextLineHeight(-1, lbl_80379190)) >> 1;
  TextQueue((X = LEFT) + 24, Y + OFFSET, TEXT_BLACK, STR_WORD, ItemSlotGetName(&SLOT));
  DrawItemIcon(&SLOT, X, Y + OFFSET);
  ItemSlotDestroy(&SLOT, -1);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/gxcolor.h"

extern "C" {
void Gfx2DBeginDraw(u8 type);
#ifdef __MWERKS__
void Gfx2DSetGXColor(GXColor *c);
#else
void Gfx2DSetGXColor(GXColor COLOR);
#endif
void Gfx2DSetNumber(s32 X, s32 Y, s32 ALIGN, u8 SIGN, s32 V);
void Gfx2DEndDraw(void);
}

// how many of an item the convoy has. forged ones are left out
static inline s32 count_in_convoy(void *ITEM) {
  ItemSlot *SLOT;
  s32 COUNT = 0;
  s32 i;
  if (ITEM == NULL) {
    return COUNT;
  }
  SLOT = CONVOY_ITEMS;
  for (i = 0; i < CONVOY_SLOTS; i++) {
    if (SLOT->ITEM != NULL && SLOT->FORGED == 0 && ITEM == SLOT->ITEM) {
      COUNT++;
    }
    SLOT++;
  }
  return COUNT;
}

static inline void draw_count(s32 X, s32 Y, s32 COUNT) {
  Gfx2DSetNumber(X + 164, Y, 0, 0, COUNT);
}

#pragma force_active on
// how many of the item are in the convoy, dashes or 0 without SHOW
extern "C" void ConvoyWindowDrawCount(V802A0278 *WINDOW, s32 TOP, u8 SHOW) {
  s16 X;
  s32 Y;
  s16 OFFSET;
  Sys8033BFB8 *SYSTEM;

  X = WINDOW->TEXT_X + 0;
  OFFSET = (CONVOY_LINE - TextLineHeight(-1, lbl_80379190)) >> 1;
  TextQueue(X, Y = (s16)TOP + OFFSET, TEXT_LABEL, MessageGet(STR_HAVE));
  SYSTEM = &SYSTEM_RECORD;
  if (SYSTEM->lang == LANGUAGE_JAPANESE) {
    TextQueue(X + 50, Y, TEXT_LABEL, STR_COLON);
  }
  if (SHOW && WINDOW->SELECTED != NULL) {
    GXColor COLOR;
    Gfx2DBeginDraw(6);
    COLOR = *TextColorGet(TEXT_BLACK);
#ifdef __MWERKS__
    Gfx2DSetGXColor(&COLOR);
#else
    Gfx2DSetGXColor(COLOR);
#endif
    draw_count(X, Y, count_in_convoy(WINDOW->SELECTED));
    Gfx2DEndDraw();
  } else if (SYSTEM->lang == LANGUAGE_JAPANESE) {
    char *DASHES = STR_DASHES_5;
    TextQueue(X + 164 - (s16)TextWidth(DASHES, -1, lbl_80379190), Y, TEXT_GREY, DASHES);
  } else {
    GXColor COLOR;
    Gfx2DBeginDraw(6);
    COLOR = *TextColorGet(TEXT_BLACK);
#ifdef __MWERKS__
    Gfx2DSetGXColor(&COLOR);
#else
    Gfx2DSetGXColor(COLOR);
#endif
    draw_count(X, Y, 0);
    Gfx2DEndDraw();
  }
  TextQueue(X + 176, Y, TEXT_LABEL, MessageGet(STR_NUM));
}
#pragma pop

#pragma push
#pragma cplusplus on

static inline s16 client_width(const V802A0278 *WINDOW) { return WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT; }

#pragma use_lmw_stmw on
#pragma force_active on
// how full the convoy is, with a line under it
extern "C" void ConvoyWindowDrawCapacity(V802A0278 *WINDOW, s16 Y) {
  GXColor COLOR;
  s16 LEFT;
  s16 X;
  s16 WIDTH;
  s16 HEIGHT;
  s16 OFFSET;

  LEFT = text_x(WINDOW);
  WIDTH = client_width(WINDOW);
  HEIGHT = TextLineHeight(-1, lbl_80379190);
  OFFSET = (CONVOY_LINE - HEIGHT) >> 1;
  TextQueue(LEFT, Y + OFFSET, TEXT_LABEL, MessageGet(STR_CAPACITY));
  if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
    TextQueue(LEFT + 50, Y + OFFSET, TEXT_LABEL, STR_COLON);
  }
  TextQueue((X = LEFT) + 88, Y + OFFSET, TEXT_WHITE, STR_OUT_OF, ConvoyGetCount(CONVOY_ITEMS), CONVOY_SLOTS);
  TextQueue(X + 176, Y + OFFSET, TEXT_LABEL, MessageGet(STR_NUM));
  COLOR.r = 112;
  COLOR.g = 95;
  COLOR.b = 31;
  COLOR.a = 127;
  LineDraw(0, (s16)(Y + HEIGHT), WIDTH, (s16)(Y + HEIGHT), 0x10, &COLOR);
}
#pragma pop

#pragma push
#pragma cplusplus on

#pragma force_active on
// "convoy", in the middle
extern "C" void ConvoyWindowDrawTitle(V802A0278 *WINDOW, s32 Y) {
  char *TITLE = MessageGet(STR_CONVOY);
  s16 X = ((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - (s16)TextWidth(TITLE, -1, lbl_80379190)) >> 1;
  TextQueue(X, (s16)(Y + (s16)((CONVOY_LINE - TextLineHeight(-1, lbl_80379190)) >> 1)), TEXT_BLACK, TITLE);
}
#pragma pop

#pragma push
#pragma cplusplus on

#include "game/vslots.h"

extern "C" {
#pragma push
#pragma force_active on
void ConvoyWindowDrawFrame(V802A0278 *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  AmountBoxDraw(0, 0, 0x10);
}
#pragma pop
}
#pragma pop

#pragma push
// the asm extsh puts the first sign extension in y's register, the pin below it leaves no code
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma pool_strings on

#ifndef __MWERKS__
#include "game/bases/skill_data_views.h"
#include "game/proto/item_accessors.h"
#endif
extern "C" {
#ifdef __MWERKS__
void *SkillGetCostItem(void *ENTRY);
#else
void *SkillGetCostItem(Obj80105EE8 *ENTRY);
#endif
}

#ifndef __MWERKS__
PORT_C_ENTRY s32 SkillItemWindowCount(const V802A02BC *WINDOW);
#endif

static inline char *message(const char *KEY) {
  return MessageGet((char *)KEY);
}

// the native caller passed the position as halfwords, the host takes the definition's words
#ifdef __MWERKS__
typedef void ItemIconAt(void *SLOT, s16 X, s16 Y);
#else
typedef void ItemIconAt(void *SLOT, s32 X, s32 Y);
#endif

#pragma opt_common_subs off
#ifdef __MWERKS__
static inline void draw_sale_item(V802A02BC *WINDOW, void *ITEM, s32 LEFT, s32 Y, ItemSlot *SLOT) {
#else
static inline void draw_sale_item(V802A02BC *WINDOW, ItemRec *ITEM, s32 LEFT, s32 Y, ItemSlot *SLOT) {
#endif
  ItemSlotConstruct(SLOT);
  ItemSlotSetItem(SLOT, ITEM);
  ItemGetName((ItemRec *)ITEM);
  s16 X;
  char *NAME = ItemSlotGetName(SLOT);
  X = LEFT;
#ifdef __MWERKS__
  (*(void (*)(s32 X, s32 Y, s32 COLOR, const char *FORMAT, ...))&TextQueue)((s16)(X + 24), Y, TEXT_BLACK, NAME);
#else
  TextQueue((s16)(X + 24), Y, TEXT_BLACK, NAME);
#endif
  (*(ItemIconAt *)&DrawItemIcon)(SLOT, X, (s16)Y);
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  ItemSlotDestroy(SLOT, -1);
}

#pragma force_active on
// what the skill screen shows of the item that teaches the selected skill: its name, and how many the army has
extern "C" void SkillItemWindowDraw(V802A02BC *WINDOW, BasesListProc *OWNER) {
#ifdef __MWERKS__
  extern s32 SkillItemWindowCount(V802A02BC *WINDOW);
#endif
  register s32 Y;
  register s32 OFFSET;
  s32 X;
  s16 RIGHT;
  s16 COUNT;
#ifdef __MWERKS__
  void *ITEM;
#else
  ItemRec *ITEM;
#endif
  ItemSlot SLOT;

  WINDOW->V9(OWNER);
  WINDOW->V3(OWNER);
  OFFSET = (PRICE_LINE - TextLineHeight(-1, lbl_80379190)) >> 1;
#ifdef __MWERKS__
  asm { extsh Y, OFFSET }
  asm { mr r11, Y; mr Y, r11 }
#else
  Y = (s16)OFFSET;
#endif
  RIGHT = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - WINDOW->TEXT_X;
  X = WINDOW->TEXT_X;
  Y += WINDOW->TEXT_Y;
  RIGHT -= FontCellWidth() + 8;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(lbl_80379194);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
  ITEM = PORT_CAST(ItemRec *, SkillGetCostItem(PORT_CAST(Obj80105EE8 *, WINDOW->SKILL)));
  if (ITEM != NULL) {
    draw_sale_item(WINDOW, ITEM, X, Y, &SLOT);
  } else {
    char *DASHES = "\x81|\x81|\x81|\x81|\x81|\x81|\x81|\x81|\x81|\x81|";
#ifdef __MWERKS__
    (*(void (*)(s32 X, s32 Y, s32 COLOR, const char *FORMAT, ...))&TextQueue)(X, Y, TEXT_GREY, DASHES);
#else
    TextQueue(X, Y, TEXT_GREY, DASHES);
#endif
  }
  {
    s16 LINE_Y;
    char *HAVE = message("MESS_SHOPINFO_HAVE");
    LINE_Y = Y;
#ifdef __MWERKS__
    (*(void (*)(s32 X, s32 Y, s32 COLOR, const char *FORMAT, ...))&TextQueue)(X, (s16)(LINE_Y + PRICE_LINE), TEXT_LABEL, HAVE);
#else
    TextQueue(X, (s16)(LINE_Y + PRICE_LINE), TEXT_LABEL, HAVE);
#endif
    TextQueue((s16)(RIGHT + 8), (s16)(LINE_Y + PRICE_LINE), TEXT_LABEL, MessageGet("MESS_SHOPINFO_NUM"));
    COUNT = SkillItemWindowCount(WINDOW);
    if (COUNT >= 0) {
#ifdef __MWERKS__
      s32 COLOR;
#endif
      Gfx2DBeginDraw(6);
#ifdef __MWERKS__
      COLOR = *(*(s32 *(*)(s32))&TextColorGet)(TEXT_BLACK);
      Gfx2DSetGXColor((GXColor *)&COLOR);
#else
      Gfx2DSetGXColor(*TextColorGet(TEXT_BLACK));
#endif
      Gfx2DSetNumber(RIGHT, (s16)(LINE_Y + PRICE_LINE), 0, 0, COUNT);
      Gfx2DEndDraw();
    } else if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
      const char *NONE = "\x81|\x81|\x81|\x81|\x81|";
      TextQueue((s16)(RIGHT - (s16)TextWidth((char *)NONE, -1, lbl_80379190)), (s16)(LINE_Y + PRICE_LINE), TEXT_GREY, NONE);
    } else {
#ifdef __MWERKS__
      s32 COLOR;
#endif
      Gfx2DBeginDraw(6);
#ifdef __MWERKS__
      COLOR = *(*(s32 *(*)(s32))&TextColorGet)(TEXT_BLACK);
      Gfx2DSetGXColor((GXColor *)&COLOR);
#else
      Gfx2DSetGXColor(*TextColorGet(TEXT_BLACK));
#endif
      Gfx2DSetNumber(RIGHT, (s16)(LINE_Y + PRICE_LINE), 0, 0, 0);
      Gfx2DEndDraw();
    }
  }
}
#pragma pop

#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
void SkillItemWindowDrawFrame(V802A02BC *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  PricePlateDraw(0, 0, 0x10);
}
#pragma pop
}
#pragma pop

#pragma push
#pragma cplusplus on

#include "game/unit/unit_record.h"

// how many of an item a unit has. weapons and staves are in the first four slots, everything else in the last four
static inline s32 count_on_unit(Unit802BB9C4 *UNIT, ItemRec *ITEM) {
  s32 COUNT;
  s32 i;
  ItemSlot *SLOT;
  COUNT = 0;
  if (ITEM->flags & (ITEM_WEAPON | ITEM_STAFF)) {
    for (i = 0; i < 4; i++) {
      SLOT = UnitGetItem(UNIT, i);
      if (SLOT->ITEM == NULL) break;
      if (!SLOT->FORGED && ITEM == SLOT->ITEM) COUNT++;
    }
  } else {
    for (i = 0; i < 4; i++) {
      SLOT = &(&UNIT->ITEMS[4])[i];
      if (SLOT->ITEM == NULL) break;
      if (!SLOT->FORGED && ITEM == SLOT->ITEM) COUNT++;
    }
  }
  return COUNT;
}

#pragma use_lmw_stmw on
#pragma force_active on
// how many of the item the army has, on units and in the convoy. -1 without an item
extern "C" s32 SkillItemWindowCount(const V802A02BC *WINDOW) {
  s32 COUNT;
  ItemRec *ITEM;
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *UNIT;
  s32 i;
  ItemSlot *SLOT;

  COUNT = 0;
  if (WINDOW->SKILL == NULL) return -1;
  if (SkillGetCostItem(PORT_CAST(Obj80105EE8 *, WINDOW->SKILL)) == NULL) return -1;
  ITEM = (ItemRec *)SkillGetCostItem(PORT_CAST(Obj80105EE8 *, WINDOW->SKILL));
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_PLAYER].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    COUNT += count_on_unit(UNIT, ITEM);
  }
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    COUNT += count_on_unit(UNIT, ITEM);
  }
  for (i = 0; i < CONVOY_SLOTS; i++) {
    SLOT = &CONVOY_ITEMS[i];
    if (SLOT->ITEM != NULL && !SLOT->FORGED && ITEM == SLOT->ITEM) COUNT++;
  }
  return COUNT;
}
#pragma pop

#pragma push
// the asm pin leaves no code, it fixes the order of the stack slots
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off

#pragma opt_lifetimes off
#pragma force_active on
// the price, grey when there isn't enough gold, and the gold
extern "C" void PriceWindowDraw(V802A02EC *WINDOW, BasesListProc *OWNER) {
  s16 RIGHT;
  s32 UNIT_X;
  register s32 X;
  s16 Y;
  s32 COLOR;
  s32 LINE_Y;
  char *DASHES;

  WINDOW->V9(OWNER);
  WINDOW->V3(OWNER);
  Y = (s16)((PRICE_LINE - TextLineHeight(-1, lbl_80379190)) >> 1);
  RIGHT = (s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - WINDOW->TEXT_X;
  X = WINDOW->TEXT_X;
#ifdef __MWERKS__
  asm { mr r12, X; mr X, r12 }
#endif
  Y += WINDOW->TEXT_Y;
  RIGHT = RIGHT - (FontCellWidth() + 8);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(lbl_80379194);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
#ifdef __MWERKS__
  (*(void (*)(s32 X, s16 Y, u8 COLOR, const char *FORMAT, ...))&TextQueue)(X, Y, TEXT_LABEL, MessageGet(STR_COST));
#else
  TextQueue(X, Y, TEXT_LABEL, MessageGet(STR_COST));
#endif
  {
    char *GOLD_WORD = MessageGet(STR_GOLD);
    UNIT_X = RIGHT + 8;
    TextQueue((s16)UNIT_X, Y, TEXT_LABEL, GOLD_WORD);
  }
  if (WINDOW->PRICE >= 0) {
    COLOR = TEXT_GREY;
    if (WINDOW->PRICE <= lbl_8033A708.GOLD) {
      COLOR = TEXT_BLACK;
    }
    Gfx2DBeginDraw(6);
#ifdef __MWERKS__
    (*(void (*)(GXColor COLOR))&Gfx2DSetGXColor)(*TextColorGet(COLOR));
#else
    Gfx2DSetGXColor(*TextColorGet(COLOR));
#endif
    Gfx2DSetNumber(RIGHT, Y, 0, 0, WINDOW->PRICE);
    Gfx2DEndDraw();
  } else if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
    DASHES = STR_DASHES_5;
    TextQueue((s16)(RIGHT - (s16)TextWidth(DASHES, -1, lbl_80379190)), Y, TEXT_GREY, DASHES);
  } else {
    DASHES = STR_DASHES_4;
    TextQueue((s16)(RIGHT - (s16)TextWidth(DASHES, -1, lbl_80379190)), Y, TEXT_GREY, DASHES);
  }
  {
    char *MONEY = MessageGet(STR_MONEY);
    LINE_Y = Y;
#ifdef __MWERKS__
    (*(void (*)(s32 X, s16 Y, u8 COLOR, const char *FORMAT, ...))&TextQueue)(X, (s16)(LINE_Y + PRICE_LINE), TEXT_LABEL, MONEY);
#else
    TextQueue(X, (s16)(LINE_Y + PRICE_LINE), TEXT_LABEL, MONEY);
#endif
  }
  TextQueue((s16)UNIT_X, (s16)(LINE_Y + PRICE_LINE), TEXT_LABEL, MessageGet(STR_GOLD));
  Gfx2DBeginDraw(6);
#ifdef __MWERKS__
  (*(void (*)(GXColor COLOR))&Gfx2DSetGXColor)(*TextColorGet(TEXT_BLACK));
#else
  Gfx2DSetGXColor(*TextColorGet(TEXT_BLACK));
#endif
  Gfx2DSetNumber(RIGHT, (s16)(LINE_Y + PRICE_LINE), 0, 0, lbl_8033A708.GOLD);
  Gfx2DEndDraw();
}
#pragma pop

#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
void PriceWindowDrawFrame(V802A02EC *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  PricePlateDraw(0, 0, 0x10);
}
#pragma pop
}
#pragma pop

#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
void ShopGoldWindowDraw(V802A031C *WINDOW, BasesListProc *OWNER) {
  WINDOW->V9(OWNER);
  WINDOW->V10(OWNER);
}
#pragma pop
}
#pragma pop

#pragma push
// the asm extsh gives Y a register of its own, the pin below it leaves no code
#pragma cplusplus on
#pragma use_lmw_stmw on

extern "C" {
s32 ShopGoldWindowCount(const V802A031C *WINDOW);
}

#pragma opt_common_subs off
extern "C" {
#pragma push
#pragma force_active on
// the gold, and how many of the selected item the army has
void ShopGoldWindowDrawLines(V802A031C *WINDOW, BasesListProc *OWNER) {
  register s32 Y;
  s32 UNIT_X;
  s16 LEFT;
  s16 RIGHT;
  s16 LINE_Y;
  char *TEXT;
  register s32 OFFSET;

  WINDOW->V3(OWNER);
  OFFSET = (PRICE_LINE - TextLineHeight(-1, lbl_80379190)) >> 1;
  LEFT = WINDOW->TEXT_X + 0;
  RIGHT = (s16)((s16)(WINDOW->CLIENT_RIGHT - WINDOW->CLIENT_LEFT) - LEFT);
#ifdef __MWERKS__
  asm { extsh Y, OFFSET }
  asm { mr r11, Y; mr Y, r11 }
#else
  Y = (s16)OFFSET;
#endif
  Y += WINDOW->TEXT_Y;
  RIGHT -= FontCellWidth() + 8;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(lbl_80379194);
  Gfx2DStateTexture(0, WINDOW->DRAW_FLAGS | 0x13);
  Gfx2DStateEnd();
#ifdef __MWERKS__
  (*(void (*)(s16 X, s32 Y, s32 COLOR, const char *FORMAT, ...))&TextQueue)(LEFT, Y, TEXT_LABEL, MessageGet(STR_MONEY));
#else
  TextQueue(LEFT, Y, TEXT_LABEL, MessageGet(STR_MONEY));
#endif
#ifdef __MWERKS__
  (*(void (*)(s16 X, s32 Y, s32 COLOR, const char *FORMAT, ...))&TextQueue)(UNIT_X = RIGHT + 8, Y, TEXT_LABEL, MessageGet(STR_GOLD));
#else
  TextQueue(UNIT_X = RIGHT + 8, Y, TEXT_LABEL, MessageGet(STR_GOLD));
#endif
  Gfx2DBeginDraw(6);
#ifdef __MWERKS__
  (*(void (*)(GXColor))&Gfx2DSetGXColor)(*TextColorGet(TEXT_BLACK));
#else
  Gfx2DSetGXColor(*TextColorGet(TEXT_BLACK));
#endif
  LINE_Y = Y;
  Gfx2DSetNumber(RIGHT, LINE_Y, 0, 0, lbl_8033A708.GOLD);
  Gfx2DEndDraw();
  TEXT = MessageGet(STR_HAVE);
  TextQueue(LEFT, (s16)(LINE_Y + PRICE_LINE), TEXT_LABEL, TEXT);
  TEXT = MessageGet(STR_NUM);
  TextQueue(UNIT_X, (s16)(LINE_Y + PRICE_LINE), TEXT_LABEL, TEXT);
  if (WINDOW->SELECTED != 0) {
    Gfx2DBeginDraw(6);
#ifdef __MWERKS__
    (*(void (*)(GXColor))&Gfx2DSetGXColor)(*TextColorGet(TEXT_BLACK));
#else
    Gfx2DSetGXColor(*TextColorGet(TEXT_BLACK));
#endif
    Gfx2DSetNumber(RIGHT, (s16)(LINE_Y + PRICE_LINE), 0, 0, ShopGoldWindowCount(WINDOW));
    Gfx2DEndDraw();
  } else if (SYSTEM_RECORD.lang == LANGUAGE_JAPANESE) {
    TEXT = STR_DASHES_5;
    TextQueue((s16)(RIGHT - (s16)TextWidth(TEXT, -1, lbl_80379190)), (s16)(LINE_Y + PRICE_LINE), TEXT_GREY, TEXT);
  } else {
    Gfx2DBeginDraw(6);
#ifdef __MWERKS__
    (*(void (*)(GXColor))&Gfx2DSetGXColor)(*TextColorGet(TEXT_BLACK));
#else
    Gfx2DSetGXColor(*TextColorGet(TEXT_BLACK));
#endif
    Gfx2DSetNumber(RIGHT, (s16)(LINE_Y + PRICE_LINE), 0, 0, 0);
    Gfx2DEndDraw();
  }
}
#pragma pop
}
#pragma pop
