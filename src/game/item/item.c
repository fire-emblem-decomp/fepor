#include "m2c/m2c_prelude.h"
#include "game/item/empty_item_flags.h"
#include "game/item/item_effect.h"
#include "game/game_new.h"
#include "game/proto/item.h"
#include "game/proto/ident_base.h"
#include "game/item/item_slot.h"
#include "game/gxcolor.h"
#include "game/port_float.h"
#include "game/proto/save_functions.h"
#include "game/proto/stream_write.h"
#include "game/proto/item_functions.h"
#include "game/proto/system_functions.h"
#pragma force_active off
// the colour of an item that was not forged, and those of the light behind a swung weapon by the last byte of its record
PORT_ALIGNED(4, PORT_SECTION(".sdata2") GXColor lbl_80377040__raw) = {0x80, 0x80, 0x80, 0xFF};
#define COLOR_NOT_FORGED lbl_80377040__raw
PORT_SECTION(".sdata2") GXColor COLOR_DEFAULT = {0x80, 0x80, 0x80, 0xFF};
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80377048__raw) = {0x80, 0x80, 0x80, 0xFF};
#define TRAIL_GREY lbl_80377048__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_8037704C__raw) = {0x00, 0x00, 0x00, 0x80};
#define TRAIL_BLACK lbl_8037704C__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80377050__raw) = {0xFF, 0x20, 0x20, 0xFF};
#define TRAIL_RED lbl_80377050__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80377054__raw) = {0x20, 0xFF, 0x20, 0xFF};
#define TRAIL_GREEN lbl_80377054__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80377058__raw) = {0x20, 0x20, 0xFF, 0xFF};
#define TRAIL_BLUE lbl_80377058__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_8037705C__raw) = {0x80, 0x80, 0x20, 0xFF};
#define TRAIL_YELLOW lbl_8037705C__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80377060__raw) = {0x80, 0x20, 0x80, 0xFF};
#define TRAIL_PURPLE lbl_80377060__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80377064__raw) = {0x80, 0x40, 0x20, 0xFF};
#define TRAIL_BROWN lbl_80377064__raw
PORT_ALIGNED(4, PORT_SECTION(".sdata2") const GXColor lbl_80377068__raw) = {0x20, 0x80, 0x80, 0xFF};
#define TRAIL_CYAN lbl_80377068__raw
// the numbers of this file, each named by its value
static const u32 lbl_8037706C__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_8037706C__raw)
static const u32 lbl_80377070__raw = 0x40200000;
#define K_2_5 (*(const f32 *)&lbl_80377070__raw)
extern void * jumptable_8028E2B4[];

/* tu file ItemGetTrailColor */
/* tu file ItemGetForgeColor */
#pragma push
#pragma push
#include "game/item/forge_records.h"

static inline void set_color(GXColor *TO, GXColor FROM) {
  TO->r = FROM.r;
  TO->g = FROM.g;
  TO->b = FROM.b;
  TO->a = FROM.a;
}

#pragma force_active on
// the colour of the light behind a swung weapon: the one the player picked in the forge, or that of the kind of weapon
u32 ItemGetTrailColor(ItemSlot *SLOT) {
  GXColor COLOR;
  u32 FORGED;
  GXColor *PICKED;

  COLOR = COLOR_DEFAULT;
  FORGED = SLOT->FORGED;
  if (FORGED != 0) {
    PICKED = ForgeRecordGetColor(FORGE_RECORDS_TABLE, FORGED);
    COLOR.r = PICKED->r;
    COLOR.g = PICKED->g;
    COLOR.b = PICKED->b;
    COLOR.a = PICKED->a;
  } else {
    switch (SLOT->ITEM != NULL ? SLOT->ITEM->TRAIL : 0) {
    case 0:
      set_color(&COLOR, TRAIL_GREY);
      break;
    case 1:
      set_color(&COLOR, TRAIL_BLACK);
      break;
    case 2:
      set_color(&COLOR, TRAIL_RED);
      break;
    case 3:
      set_color(&COLOR, TRAIL_GREEN);
      break;
    case 4:
      set_color(&COLOR, TRAIL_BLUE);
      break;
    case 5:
      set_color(&COLOR, TRAIL_YELLOW);
      break;
    case 6:
      set_color(&COLOR, TRAIL_PURPLE);
      break;
    case 7:
      set_color(&COLOR, TRAIL_BROWN);
      break;
    case 8:
      set_color(&COLOR, TRAIL_CYAN);
      break;
    }
  }
  return PORT_GXCOLOR_TO_WORD(COLOR);
}
#pragma pop

#pragma force_active on
// the colour the player picked in the forge
GXColor *ItemGetForgeColor(ItemSlot *SLOT) {
#ifdef __MWERKS__
  GXColor COLOR;
#endif
  if (SLOT->FORGED == 0) {
#ifdef __MWERKS__
    // the address of a local, the caller reads it before anything else is called
    COLOR = COLOR_NOT_FORGED;
    return &COLOR;
#else
    return &COLOR_NOT_FORGED;
#endif
  }
  return ForgeRecordGetColor(FORGE_RECORDS_TABLE, SLOT->FORGED);
}
#pragma pop

/* tu file ItemSetForgeColor */
#pragma push
extern GXColor lbl_8037A908;

// what the forge changed about an item is in a record of FORGE_RECORDS_TABLE, the slot has its number. each of the functions below
// takes a record when the item has none yet, and gets 0 back when nothing is left that differs from the plain item
static inline void need_forge_record(ItemSlot *SLOT) {
  if (SLOT->FORGED == 0) SLOT->FORGED = ForgeRecordNew(FORGE_RECORDS_TABLE);
}

#pragma use_lmw_stmw on
#pragma force_active on
void ItemSetForgeColor(ItemSlot *SLOT, u8 R, u8 G, u8 B, u8 A) {
  GXColor COLOR;
  need_forge_record(SLOT);
  COLOR = lbl_8037A908;
  COLOR.r = R;
  COLOR.g = G;
  COLOR.b = B;
  COLOR.a = A;
  SLOT->FORGED = ForgeRecordSetColor(FORGE_RECORDS_TABLE, SLOT->FORGED, &COLOR);
}
#pragma pop

/* tu file ItemClearForgeName */
#pragma push
#include "game/item/item_strings.h"

#pragma force_active on
// takes the name away that the player gave an item
void ItemClearForgeName(ItemSlot *SLOT) {
  if (SLOT->FORGED != 0) {
    SLOT->FORGED = ForgeRecordSetName(FORGE_RECORDS_TABLE, SLOT->FORGED, STR_EMPTY);
  }
}
#pragma pop

/* tu file ItemSetForgeName */
#pragma push
#pragma force_active on
void ItemSetForgeName(ItemSlot *SLOT, void *NAME) {
  need_forge_record(SLOT);
  SLOT->FORGED = ForgeRecordSetName(FORGE_RECORDS_TABLE, SLOT->FORGED, NAME);
}
#pragma pop

/* tu file ItemSetForgeWeight */
#pragma push
#pragma force_active on
// what the forge adds to the weight, the critical hits, the hit rate and the might, and further down the same read back
PORT_C_ENTRY void ItemSetForgeWeight(ItemSlot *SLOT, s8 WEIGHT) {
  need_forge_record(SLOT);
  SLOT->FORGED = ForgeRecordSetWeight(FORGE_RECORDS_TABLE, SLOT->FORGED, WEIGHT);
}
#pragma pop

/* tu file ItemSetForgeCritical */
#pragma push
#pragma force_active on
PORT_C_ENTRY void ItemSetForgeCritical(ItemSlot *SLOT, s8 CRITICAL) {
  need_forge_record(SLOT);
  SLOT->FORGED = ForgeRecordSetCritical(FORGE_RECORDS_TABLE, SLOT->FORGED, CRITICAL);
}
#pragma pop

/* tu file ItemSetForgeHit */
#pragma push
#pragma force_active on
PORT_C_ENTRY void ItemSetForgeHit(ItemSlot *SLOT, s8 HIT) {
  need_forge_record(SLOT);
  SLOT->FORGED = ForgeRecordSetHit(FORGE_RECORDS_TABLE, SLOT->FORGED, HIT);
}
#pragma pop

/* tu file ItemSetForgeMight */
#pragma push
#pragma force_active on
PORT_C_ENTRY void ItemSetForgeMight(ItemSlot *SLOT, s8 MIGHT) {
  need_forge_record(SLOT);
  SLOT->FORGED = ForgeRecordSetMight(FORGE_RECORDS_TABLE, SLOT->FORGED, MIGHT);
}
#pragma pop

/* tu file ItemGetForgeWeight */
#pragma push
#pragma force_active on
s32 ItemGetForgeWeight(ItemSlot *SLOT) {
  s8 WEIGHT;
  if (SLOT->FORGED == 0) {
    WEIGHT = 0;
  } else {
    WEIGHT = ForgeRecordGetWeight(FORGE_RECORDS_TABLE, SLOT->FORGED);
  }
  return WEIGHT;
}
#pragma pop

/* tu file ItemGetForgeCritical */
#pragma push
#pragma force_active on
s32 ItemGetForgeCritical(ItemSlot *SLOT) {
  s8 CRITICAL;
  if (SLOT->FORGED == 0) {
    CRITICAL = 0;
  } else {
    CRITICAL = ForgeRecordGetCritical(FORGE_RECORDS_TABLE, SLOT->FORGED);
  }
  return CRITICAL;
}
#pragma pop

/* tu file ItemGetForgeHit */
#pragma push
#pragma force_active on
s32 ItemGetForgeHit(ItemSlot *SLOT) {
  s8 HIT;
  if (SLOT->FORGED == 0) {
    HIT = 0;
  } else {
    HIT = ForgeRecordGetHit(FORGE_RECORDS_TABLE, SLOT->FORGED);
  }
  return HIT;
}
#pragma pop

/* tu file ItemGetForgeMight */
#pragma push
#pragma force_active on
s32 ItemGetForgeMight(ItemSlot *SLOT) {
  s8 MIGHT;
  if (SLOT->FORGED == 0) {
    MIGHT = 0;
  } else {
    MIGHT = ForgeRecordGetMight(FORGE_RECORDS_TABLE, SLOT->FORGED);
  }
  return MIGHT;
}
#pragma pop

/* tu file ItemCanRepair */
#pragma push
/* function-local static with guard, written out by hand to keep dtk names */
static inline void make_empty_flags(void) {
  if (!lbl_803754C0) {
    lbl_803754CC = 0;
    lbl_803754C8 = 0;
    lbl_803754C0 = 1;
  }
}

#pragma force_active on
// whether the hammerne staff can repair an item: a weapon or a staff that has lost some uses, but not the claws of a laguz
s32 ItemCanRepair(void *arg0) {
  const ItemSlot *SLOT = arg0;
  const u64 *FLAGS;
  const ItemRec *ITEM;
  make_empty_flags();
  ITEM = SLOT->ITEM;
  if (ITEM != NULL) {
    FLAGS = &ITEM->flags;
  } else {
    FLAGS = EMPTY_ITEM_FLAGS;
  }
  if ((*FLAGS & (ITEM_TOOL | ITEM_ACCESSORY | 0x100 | ITEM_FANG)) != 0) {
    return 0;
  }
  if (SLOT->USES == (u8)(ITEM != NULL ? ITEM->COMBAT[ITEM_MAX_USES] : 0)) {
    return 0;
  }
  return 1;
}
#pragma pop

/* tu file ItemLoad */
#pragma push
static inline void clear_slot(ItemSlot *SLOT) {
  SLOT->ITEM = 0;
  SLOT->USES = 0;
  SLOT->EQUIPPED = 0;
  SLOT->DROPS = 0;
  if (SLOT->FORGED != 0) {
    ForgeRecordFree(FORGE_RECORDS_TABLE, SLOT->FORGED);
    SLOT->FORGED = 0;
  }
}

#pragma force_active on
// reads an item from a save: the number of the item, and a word with its uses, the two marks and its forge record
void ItemLoad(ItemSlot *SLOT, void *SAVE) {
  u16 NUMBER = StreamGetU16(SAVE);
  if (NUMBER == 0) {
    Stream8028E1BC *STREAM = SAVE;
    STREAM->CUR = (u8 *)STREAM->CUR + 2;
    SLOT->FORGED = 0;
    clear_slot(SLOT);
  } else {
    SLOT->ITEM = ItemGetByIndex(NUMBER);
#ifdef __MWERKS__
    *(u16 *)&SLOT->USES = StreamGetU16(SAVE);
#else
    u16 PACKED = StreamGetU16(SAVE);
    SLOT->USES = (u8)(PACKED >> 8);
    SLOT->EQUIPPED = (PACKED >> 7) & 1;
    SLOT->DROPS = (PACKED >> 6) & 1;
    SLOT->FORGED = PACKED & 0x3F;
#endif
  }
}
#pragma pop

/* tu file ItemSave */
#pragma push
#pragma force_active on
// writes an item into a save, in the same form
void ItemSave(void *arg0, void *SAVE) {
#ifdef __MWERKS__
  const ItemSlot *SLOT = arg0;
  const ItemRec *ITEM = SLOT->ITEM;
  if (ITEM == NULL) {
    StreamPutU32(SAVE, 0);
    return;
  }
  StreamPutU16(SAVE, ITEM->uidx);
  StreamPutU16(SAVE, *(const u16 *)&SLOT->USES);
#else
  const ItemSlot *SLOT = arg0;
  if (SLOT->ITEM == NULL) {
    StreamPutU32(SAVE, 0);
    return;
  }
  StreamPutU16(SAVE, SLOT->ITEM->uidx);
  StreamPutU16(SAVE, (SLOT->USES << 8) | (SLOT->EQUIPPED << 7) | (SLOT->DROPS << 6) | SLOT->FORGED);
#endif
}
#pragma pop

/* tu file ItemGetForgePrice */
#pragma push
static inline u16 price_of_use(const ItemRec *ITEM) { return ITEM->PRICE; }

#pragma force_active on
// what the forge asks for a weapon with so many uses. each value the player changes costs the price of the plain weapon times
// the change of its square, and the sum counts two and a half times
s32 ItemGetForgePrice(const ItemRec *ITEM, u8 USES, s8 MIGHT, s8 HIT, s8 CRITICAL, s8 WEIGHT) {
  f32 PRICE = K_0;
  f32 BEFORE;
  f32 AFTER;
  if ((MIGHT | HIT | CRITICAL | WEIGHT) == 0) {
    return 0;
  }
#ifndef __MWERKS__
  if (ITEM == NULL) return 0;
#endif
  if (MIGHT != 0) {
    BEFORE = ITEM->COMBAT[ITEM_POWER];
    AFTER = BEFORE + MIGHT;
    PRICE = PORT_FMADDS(USES, (f32)__fabs(AFTER * AFTER - BEFORE * BEFORE) * (price_of_use(ITEM) / (BEFORE * BEFORE)), PRICE);
  }
  if (HIT != 0) {
    BEFORE = ITEM->COMBAT[ITEM_HIT];
    AFTER = BEFORE + HIT * 5;
    PRICE = PORT_FMADDS(USES, (f32)__fabs(AFTER * AFTER - BEFORE * BEFORE) * (price_of_use(ITEM) / (BEFORE * BEFORE)), PRICE);
  }
  if (CRITICAL != 0) {
    BEFORE = ITEM->COMBAT[ITEM_CRITICAL] + 10;
    AFTER = BEFORE + CRITICAL * 3;
    PRICE = PORT_FMADDS(USES, (f32)__fabs(AFTER * AFTER - BEFORE * BEFORE) * (price_of_use(ITEM) / (BEFORE * BEFORE)), PRICE);
  }
  // a weapon gets better when it loses weight
  if (WEIGHT != 0) {
    BEFORE = 23 - ITEM->COMBAT[ITEM_WEIGHT];
    AFTER = BEFORE + WEIGHT;
    PRICE = PORT_FMADDS(USES, (f32)__fabs(AFTER * AFTER - BEFORE * BEFORE) * (price_of_use(ITEM) / (BEFORE * BEFORE)), PRICE);
  }
  return PRICE * K_2_5;
}
#pragma pop

/* tu file ItemAssign */
#pragma push
#pragma force_active on
// copies an item over another one, with a forge record of its own
ItemSlot *ItemAssign(ItemSlot *TO, ItemSlot *FROM) {
  ForgeRecord *RECORD;
  if (TO != FROM) {
    TO->ITEM = FROM->ITEM;
    TO->USES = FROM->USES;
    TO->EQUIPPED = FROM->EQUIPPED;
    TO->DROPS = FROM->DROPS;
    if (FROM->FORGED != 0) {
      RECORD = ForgeRecordGet(FORGE_RECORDS_TABLE, FROM->FORGED);
      need_forge_record(TO);
      TO->FORGED = ForgeRecordCopy(FORGE_RECORDS_TABLE, TO->FORGED, RECORD);
    } else if (TO->FORGED != 0) {
      ForgeRecordFree(FORGE_RECORDS_TABLE, TO->FORGED);
      TO->FORGED = 0;
    }
  }
  return TO;
}
#pragma pop

/* tu file ItemSlotDestroy */
#pragma push
#ifdef __MWERKS__
void __dl__FPv(void *);
#endif

#pragma force_active on
// the destructor of an item slot
ItemSlot *ItemSlotDestroy(ItemSlot *SLOT, s16 FREE) {
  if (SLOT != NULL) {
    clear_slot(SLOT);
    if (FREE > 0) __dl__FPv(SLOT);
  }
  return SLOT;
}
#pragma pop

/* tu file ItemCopy */
#pragma push
#pragma force_active on
// the copy constructor of an item slot
ItemSlot *ItemCopy(ItemSlot *TO, const ItemSlot *FROM) {
  ForgeRecord *RECORD;
  TO->FORGED = 0;
  TO->ITEM = FROM->ITEM;
  TO->USES = FROM->USES;
  TO->EQUIPPED = FROM->EQUIPPED;
  TO->DROPS = FROM->DROPS;
  if (FROM->FORGED) {
    RECORD = ForgeRecordGet(FORGE_RECORDS_TABLE, FROM->FORGED);
    need_forge_record(TO);
    TO->FORGED = ForgeRecordCopy(FORGE_RECORDS_TABLE, TO->FORGED, RECORD);
  }
  return TO;
}
#pragma pop

/* tu file ItemSlotConstruct */
#pragma push
#pragma force_active on
// the constructor of an item slot
ItemSlot *ItemSlotConstruct(ItemSlot *SLOT) {
  SLOT->FORGED = 0;
  clear_slot(SLOT);
  return SLOT;
}
#pragma pop

/* tu file ItemUse */
#pragma push
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
#endif

extern char lbl_802D49DC[];
extern char **lbl_803754D0;

// what an item does when it is used has the item's id and "_UFX" as its name. lbl_802D49DC keeps the last name that was made
static inline void make_effect_name(char **ITEM) {
  if (lbl_803754D0 != ITEM) {
    lbl_803754D0 = ITEM;
    strcpy(lbl_802D49DC, *ITEM);
    strcat(lbl_802D49DC, STR_UFX);
  }
}

static inline BattleAction80299298 *find_effect(char *NAME) {
  BattleAction80299298 *EFFECT = IdentFind(NAME);
  if (EFFECT == NULL) {
    return NULL;
  }
  return EFFECT;
}

#pragma force_active on
// uses an item. what it does runs as a process under PARENT
void ItemUse(void *UNIT, char **ITEM, Proc802B0BB8 *PARENT) {
  BattleAction80299298 *EFFECT;
  make_effect_name(ITEM);
  EFFECT = find_effect(lbl_802D49DC);
  EFFECT->APPLY(PARENT);
}
#pragma pop

/* tu file ItemPickTarget */
#pragma push
#pragma force_active on
// lets the player pick a target for an item. returns 0 for one that needs none
s32 ItemPickTarget(void *UNIT, char **ITEM, sptr PARENT) {
  BattleAction80299298 *EFFECT;
  make_effect_name(ITEM);
  EFFECT = find_effect(lbl_802D49DC);
  if (EFFECT->PREPARE != NULL) {
    EFFECT->PREPARE(PARENT);
    return 1;
  }
  return 0;
}
#pragma pop

/* tu file ItemIsUseful */
#pragma push
#pragma force_active on
// whether a unit has a use for an item now
s32 ItemIsUseful(void *UNIT, char **ITEM) {
  BattleAction80299298 *EFFECT;
  make_effect_name(ITEM);
  EFFECT = find_effect(lbl_802D49DC);
  if (EFFECT == NULL) {
    return 0;
  }
  return EFFECT->QUERY((u8 *)UNIT, (uptr)ITEM);
}
#pragma pop

/* tu file ItemGetEffect */
#pragma push
#pragma force_active on
// what an item does when it is used (BattleAction80299298), NULL for one that can't be used
void *ItemGetEffect(char **ITEM) {
  void *EFFECT;
  make_effect_name(ITEM);
  EFFECT = IdentFind(lbl_802D49DC);
  if (EFFECT == NULL) {
    return NULL;
  }
  return EFFECT;
}
#pragma pop

/* tu file UnitItemGetValuation */
#pragma push
#pragma force_active on
// how much an item is worth to the player: its price, and more for what can't be bought easily. a full convoy throws the item
// with the lowest value away (ConvoyAddOrReplace)
s32 UnitItemGetValuation(ItemSlot *SLOT) {
  const u64 *FLAGS;
  s32 VALUE;
  u16 PRICE;
  u32 KIND;

  if (SLOT->ITEM == NULL) {
    return 0;
  }
  VALUE = 0;
  make_empty_flags();
  FLAGS = SLOT->ITEM != NULL ? &SLOT->ITEM->flags : EMPTY_ITEM_FLAGS;
  KIND = (u32)*FLAGS;
  if ((u64)KIND & (ITEM_INFINITY | ITEM_VALUABLE | ITEM_FOR_SOME)) {
    VALUE += 50000;
  }
  PRICE = 0;
  if (SLOT->ITEM != NULL) {
    PRICE = SLOT->ITEM->PRICE;
  }
  VALUE += (u16)(PRICE * SLOT->USES);
  if (KIND & ITEM_STAFF) VALUE += 10000;
  if (KIND & ITEM_ACCESSORY) VALUE += 10000;
  if (KIND & ITEM_TOOL) VALUE += 10000;
  if (KIND & ITEM_TWICE) VALUE += 2000;
  if (KIND & ITEM_REVATR) VALUE += 2000;
  if ((u64)KIND & ITEM_RESIRE) VALUE += 2000;
  if (KIND & ITEM_MAGSW) VALUE += 2000;
  if (KIND & ITEM_LONGFAR) VALUE += 2000;
  if (KIND & ITEM_POISON) VALUE += 1000;
  if (KIND & ITEM_SEALCRIT) VALUE += 1000;
  return VALUE;
}
#pragma pop

/* tu file ItemGetFlags */
#pragma push
#pragma force_active on
// the attributes of an item (ITEM_WEAPON and the ones behind it), none for an empty slot
u64 *ItemGetFlags(ItemSlot *SLOT) {
  make_empty_flags();
  if (SLOT->ITEM != 0) {
    return &SLOT->ITEM->flags;
  }
  return EMPTY_ITEM_FLAGS;
}
#pragma pop

/* tu file RanksFindS */
#pragma push
#pragma force_active on
// the kind of weapon that has rank s, -1 for none. a unit gets there with one kind only
s8 RanksFindS(u8 *RANKS) {
  s32 i;
  for (i = 0; i < 8; i++) {
    if (RANKS[i] >= WEAPON_RANK_S) {
      return i;
    }
  }
  return -1;
}
#pragma pop

/* tu file RanksParse */
#pragma push
#pragma force_active on
// the ranks of a person or class from the letters in the data, one for each kind of weapon. a star is a rank the player picks
// when the unit is promoted
void RanksParse(u8 *RANKS, s8 *LETTERS) {
  s32 i;
  for (i = 0; i < 8; i++) {
    switch (LETTERS[i]) {
    case 'S':
      RANKS[i] = WEAPON_RANK_S;
      break;
    case 'A':
      RANKS[i] = WEAPON_RANK_A;
      break;
    case 'B':
      RANKS[i] = WEAPON_RANK_B;
      break;
    case 'C':
      RANKS[i] = WEAPON_RANK_C;
      break;
    case 'D':
      RANKS[i] = WEAPON_RANK_D;
      break;
    case 'E':
      RANKS[i] = WEAPON_RANK_E;
      break;
    case '-':
      RANKS[i] = 0;
      break;
    case '*':
      RANKS[i] = 0;
      break;
    }
  }
}
#pragma pop
#pragma push
#pragma force_active on
// rule: bytes the jump table holds code addresses inside ItemSlotGetArticle
PORT_SECTION(".data") void * jumptable_8028E2B4[53] = {(void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x18C), (void *)((char *)&ItemSlotGetArticle + 0x184)};
#pragma pop
