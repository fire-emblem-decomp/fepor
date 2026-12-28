#include "m2c/m2c_prelude.h"
#include "game/port_os_clock.h"
#include "game/proto/item_draw.h"
#include "game/proto/item_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/GActor.h"
#include "game/proto/gx_cache.h"
#include "game/gx_ids.h"
#include "game/item/item_ids.h"
#include "game/item/item_slot.h"
#include "game/text/text_colors.h"
#include "game/model/model_record_names.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/map/game_state.h"
#include "game/save/system_record.h"
#include "game/proto/item.h"
#include "game/proto/GMaterial.h"
#include "game/proto/icon_sheet.h"
#include "game/proto/item_accessors.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the colour of forged weapons, and how the lists show an item: its icon, its name and the uses it has left, with a price in shops
#define SHOP_PRICE_END 270
#define NAME_X 24
#define USES_X 162
#define MAX_USES_X 188
// the first icon of an item in lbl_802FA7E8, their numbers count from here
#define ITEM_ICONS 0x61

PORT_ALIGNED(4, static const GXColor lbl_80377A70__raw) = {0x80, 0x00, 0x00, 0xFF};
#define DARK_RED lbl_80377A70__raw
static const u32 lbl_80377A74__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_80377A74__raw)
static const u32 lbl_80377A78__raw = 0x437F0000;
#define K_255 (*(const f32 *)&lbl_80377A78__raw)
static const u32 lbl_80377A7C__raw = 0x3F800000;
#define K_1 (*(const f32 *)&lbl_80377A7C__raw)
static void tu_pool_lbl_80275BB8(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "-";
  P[4] = "C";
  P[5] = "B";
  P[6] = "A";
  P[7] = "\223\372\226{\214\352";
  P[8] = "English";
  P[9] = "German";
  P[10] = "French";
  P[11] = "Spanish";
  P[12] = "Italian";
  P[13] = "Dutch";
  P[14] = "";
  P[15] = "D_";
  P[16] = "F_";
  P[17] = "S_";
  P[18] = "I_";
  P[19] = "_D";
  P[20] = "_F";
  P[21] = "_S";
  P[22] = "_I";
  P[23] = "cc0";
  P[24] = "#E%s";
  P[25] = "#E\201|\201|\201|";
  P[26] = "#E%d";
  P[27] = "#E%2d";
  P[28] = "#E/%2d";
}

// a material, Mat80068CB4. HAS_TEXTURE isn't 0 for one with a picture, TEXTURE
typedef struct { u8 pad[6]; u8 HAS_TEXTURE; u8 pad7[0xD]; PORT_P32(TexInfo_80068804) TEXTURE; } Item;
PORT_DISC_CHECK(PORT_OFFSET(Item, TEXTURE) == 0x14)
/* tu file WeaponSetForgeColor */
#pragma push
#pragma force_active on
// lets the model of a weapon shine in the colour of its forge record, or red without a slot. SLOT is an ItemSlot
void WeaponSetForgeColor(void *MODEL, sptr SLOT) {
  extern s32 WeaponDrawForgeColor(Item *, sptr);
  if (MODEL != NULL) {
    ((GNode *)MODEL)->f90 = SLOT;
    ModelAddCallback(ActorGetModel(MODEL), (char *)"cc0", WeaponDrawForgeColor, 0x4000);
  }
}
#pragma pop

/* tu file WeaponDrawForgeColor */
#pragma push
#pragma use_lmw_stmw on
#include "game/gxcolor.h"
typedef struct { u8 pad[8]; GXColor COLOR; u8 pad0C[0x84]; void *SLOT; } Ctx;

#ifdef PORT_GAME_SDK
u32 OSGetTick(void);
#endif

#pragma force_active on
// draws the material "cc0" of the weapon, the part a forge can colour, in that colour
s32 WeaponDrawForgeColor(Item *MATERIAL, sptr TEXTURES) {
  GXColor COLOR;
  GXColor OWN_COLOR;
  Ctx *ACTOR;
  void *MESH;
  void *SLOT;
  s32 STAGE;

  ACTOR = ShapeGetActor();
  MESH = ShapeGetMesh();
#ifdef __MWERKS__
  SLOT = ACTOR->SLOT;
#else
  SLOT = (void *)((GNode *)ACTOR)->f90;
#endif
  if (MATERIAL->HAS_TEXTURE) {
    MaterialSetTexture((Obj_80068804 *)ACTOR, 0, MESH, PORT_PTR(TexInfo_80068804, MATERIAL->TEXTURE), (ResFixHdr *)TEXTURES);
  } else {
    STAGE = ChipTakeStage();
    GXCacheTevOrder(STAGE, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXCacheTevOp(STAGE, GX_PASSCLR);
  }
  MaterialSetSides((s32 *)ACTOR, MESH);
  MaterialSetLight(ACTOR, MESH, MATERIAL);
  COLOR = DARK_RED;
  if (SLOT) {
    GXColor *FORGED = ItemGetForgeColor(SLOT);
    COLOR.r = FORGED->r;
    COLOR.g = FORGED->g;
    COLOR.b = FORGED->b;
    COLOR.a = FORGED->a;
  } else {
    COLOR.r = EaseUpAndDown(1000, OSGetTick() / ((GAME_OS_BUS_CLOCK / 4) / 1000), K_0, K_255);
    COLOR.g = 0x80;
    COLOR.b = 0x80;
  }
#ifdef __MWERKS__
  OWN_COLOR = ACTOR->COLOR;
  ACTOR->COLOR.r = COLOR.r;
  ACTOR->COLOR.g = COLOR.g;
  ACTOR->COLOR.b = COLOR.b;
#else
  GNode *NODE = (GNode *)ACTOR;
  OWN_COLOR = (GXColor){NODE->col.r, NODE->col.g, NODE->col.b, NODE->col.a};
  NODE->col.r = COLOR.r;
  NODE->col.g = COLOR.g;
  NODE->col.b = COLOR.b;
#endif
  MaterialSetColor((Obj__4_80068804 *)ACTOR, 0, MESH, (Mat80068CB4 *)MATERIAL);
#ifdef __MWERKS__
  ACTOR->COLOR.r = OWN_COLOR.r;
  ACTOR->COLOR.g = OWN_COLOR.g;
  ACTOR->COLOR.b = OWN_COLOR.b;
  ACTOR->COLOR.a = OWN_COLOR.a;
#else
  NODE->col = (Rgba8){OWN_COLOR.r, OWN_COLOR.g, OWN_COLOR.b, OWN_COLOR.a};
#endif
  return 1;
}
#pragma pop

/* tu file DrawItemIcon */
#pragma push
#ifdef __MWERKS__
#include "game/gfx/icon_sheet_class.h"
#endif

#include "game/item/item_record.h"

#pragma force_active on
// draws only the icon of an item
void DrawItemIcon(ItemSlot *SLOT, s32 X, s32 Y) {
  ItemRec *ITEM = SLOT->ITEM;
  if (ITEM != NULL) {
    IconSheetDraw(lbl_802FA7E8, X, Y, ((u8)(ITEM ? ITEM->ICON : 0) + ITEM_ICONS));
  }
}
#pragma pop

/* tu file DrawItemToSell */
#pragma push
#pragma use_lmw_stmw on

#ifdef __MWERKS__
void TextQueue(s16 x, s16 y, u8 color, const char *fmt, ...);
#else
PORT_C_BEGIN
void TextQueue(s16 x, s16 y, s32 color, const char *fmt, ...);
PORT_C_END
#endif
s32 TextWidth(char *SLOT, s32 ACTIVE, f32 farg0);
#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
#endif

static inline u8 max_uses(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->COMBAT[ITEM_MAX_USES] : 0;
}

static inline u8 icon(ItemSlot *SLOT) {
  return SLOT->ITEM ? SLOT->ITEM->ICON : 0;
}

static inline u8 byte_bool(u8 VALUE) { return VALUE != 0; }

#pragma force_active on
// draws an item in the list to sell from, with half of what it is worth. grey when it can't be picked
void DrawItemToSell(ItemSlot *SLOT, s32 ACTIVE, s32 X, s32 Y) {
  char TEXT[0x10];
  s32 WIDTH;
  s32 MAX_COLOR;
  u8 SELECTABLE;
  u8 COLOR;
  u8 NAME_COLOR;
  s32 PRICE_END;

  if (SLOT->ITEM != NULL) {
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    PRICE_END = SHOP_PRICE_END;
    if (*ItemGetFlags(SLOT) & ITEM_VALUABLE) {
      strcpy(TEXT, "#E\201|\201|\201|");
      PRICE_END = SHOP_PRICE_END + 4;
    } else {
      sprintf(TEXT, "#E%d", ItemGetWorth(SLOT) >> 1);
    }
    WIDTH = (s16)TextWidth(TEXT, -1, K_1);
    TextQueue(X + (PRICE_END - WIDTH), Y, (u8)ACTIVE != 0, TEXT);
    SELECTABLE = ACTIVE;
    MAX_COLOR = TEXT_GREY;
    COLOR = byte_bool(SELECTABLE);
    if (SELECTABLE) {
      MAX_COLOR = TEXT_GREEN;
    }
    ACTIVE = (u8)MAX_COLOR;
    NAME_COLOR = COLOR;
    if (COLOR == TEXT_WHITE && (SLOT->FORGED)) {
      NAME_COLOR = TEXT_GREEN;
    }
    if (SLOT->DROPS) {
      NAME_COLOR = TEXT_PINK;
    }
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    TextQueue(X + NAME_X, Y, NAME_COLOR, "#E%s", ItemSlotGetName(SLOT));
    if (!(*ItemGetFlags(SLOT) & (ITEM_INFINITY | ITEM_ACCESSORY))) {
      TextQueue(X + USES_X, Y, COLOR, "#E%2d", SLOT->USES);
      TextQueue(X + MAX_USES_X, Y, ACTIVE, "#E/%2d", max_uses(SLOT));
    }
    IconSheetDraw(lbl_802FA7E8, X, Y, (icon(SLOT) + ITEM_ICONS));
  }
}
#pragma pop

/* tu file DrawItemToBuy */
#pragma push
#pragma use_lmw_stmw on

// the colour of the uses an item has when it is new
static inline u8 max_uses_color(u8 ACTIVE) {
  s32 COLOR = TEXT_GREY;
  if (ACTIVE) {
    COLOR = TEXT_GREEN;
  }
  return COLOR;
}

#pragma force_active on
// draws an item in the list of a shop, with SCALE times what it is worth. the price is grey without the gold for it
void DrawItemToBuy(ItemSlot *SLOT, u8 ACTIVE, s32 X, s32 Y, f32 SCALE) {
  u8 NAME_COLOR;
  s32 GOLD;
  s32 WIDTH;
  u8 MAX_COLOR;
  char TEXT[0x10];
  u8 PRICE_COLOR;

  if (SLOT->ITEM == NULL) {
    return;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  sprintf(TEXT, "#E%d", (s32)(SCALE * ItemGetWorth(SLOT)));
  WIDTH = (s16)TextWidth(TEXT, -1, K_1);
  PRICE_COLOR = ACTIVE != 0;
  GOLD = lbl_8033A708.GOLD;
  if (GOLD < (s32)(SCALE * ItemGetWorth(SLOT))) {
    PRICE_COLOR = 0;
  }
  TextQueue(X + (SHOP_PRICE_END - WIDTH), Y, PRICE_COLOR, TEXT);
  {
    s32 SELECTABLE = ACTIVE;
    ACTIVE = byte_bool(SELECTABLE);
    MAX_COLOR = max_uses_color(SELECTABLE);
  }
  NAME_COLOR = ACTIVE;
  if (ACTIVE == TEXT_WHITE && SLOT->FORGED) {
    NAME_COLOR = TEXT_GREEN;
  }
  if (SLOT->DROPS) {
    NAME_COLOR = TEXT_PINK;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  TextQueue(X + NAME_X, Y, NAME_COLOR, "#E%s", ItemSlotGetName(SLOT));
  if (!(*ItemGetFlags(SLOT) & (ITEM_INFINITY | ITEM_ACCESSORY))) {
    TextQueue(X + USES_X, Y, ACTIVE, "#E%2d", SLOT->USES);
    TextQueue(X + MAX_USES_X, Y, MAX_COLOR, "#E/%2d", max_uses(SLOT));
  }
  IconSheetDraw(lbl_802FA7E8, X, Y, (icon(SLOT) + ITEM_ICONS));
}
#pragma pop

/* tu file DrawItem */
#pragma push
#pragma use_lmw_stmw on

// 1 for anything but 0
static inline u8 is_set(u8 VALUE) {
  return (u32)(-(s32)VALUE | (s32)VALUE) >> 31;
}

#pragma force_active on
// draws an item in a list: its icon, the name and the uses it has left of how many. ACTIVE is 0 for one that can't be picked. the
// equipped one has a mark over its icon, which is another one in german and italian
void DrawItem(ItemSlot *SLOT, u8 ACTIVE, s32 X, s32 Y) {
  s32 EQUIPPED_ICON;
  u8 NAME_COLOR;
  u8 COLOR;
  u8 MAX_COLOR;

  if (SLOT->ITEM == NULL) {
    return;
  }
  if (SLOT->EQUIPPED) {
    switch (SYSTEM_RECORD.lang) {
    case LANGUAGE_GERMAN:
    case LANGUAGE_ITALIAN:
      EQUIPPED_ICON = 0x3B;
      break;
    default:
      EQUIPPED_ICON = 1;
      break;
    }
    IconSheetDraw(lbl_802FA7E8, (X + 9), (Y + 9), EQUIPPED_ICON);
  }
  COLOR = is_set(ACTIVE);
  MAX_COLOR = max_uses_color(ACTIVE);
  NAME_COLOR = COLOR;
  if (COLOR == TEXT_WHITE && SLOT->FORGED) {
    NAME_COLOR = TEXT_GREEN;
  }
  if (SLOT->DROPS) {
    NAME_COLOR = TEXT_PINK;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  TextQueue(X + NAME_X, Y, NAME_COLOR, "#E%s", ItemSlotGetName(SLOT));
  if ((*ItemGetFlags(SLOT) & (ITEM_INFINITY | ITEM_ACCESSORY)) == 0) {
    TextQueue(X + USES_X, Y, COLOR, "#E%2d", SLOT->USES);
    TextQueue(X + MAX_USES_X, Y, MAX_COLOR, "#E/%2d", max_uses(SLOT));
  }
  IconSheetDraw(lbl_802FA7E8, X, Y, (icon(SLOT) + ITEM_ICONS));
}
#pragma pop
