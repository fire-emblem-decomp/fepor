#include "m2c/m2c_prelude.h"
#include "game/system/database_counts.h"
#include "game/proto/ident_base.h"
#include "game/proto/arena.h"
#include "game/item/item_record.h"
#include "game/proto/item_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"

#ifdef __MWERKS__
ItemRec *__construct_new_array(void *, void (*)(void *), void *, s32, s32);
#else
#include "m2c/port_runtime.h"
#endif
#include "game/system/database_strings.h"
#include "game/system/data_reader.h"
#include "game/unit/unit_ids.h"

// the numbers of an item in the file, behind its texts
typedef struct ItemDataTail {
  u8 PRICE[2];
  u8 COMBAT[7];
  u8 ICON;
  u8 RANK_EXP;
  u8 BONUS[10];
  u8 GROWTH[8];
  u8 TRAIL;
} ItemDataTail;
PORT_LAYOUT(ItemDataTailLayout, sizeof(ItemDataTail) == 0x1E &&
  PORT_OFFSET(ItemDataTail, COMBAT) == 2 && PORT_OFFSET(ItemDataTail, ICON) == 9 &&
  PORT_OFFSET(ItemDataTail, RANK_EXP) == 0xA && PORT_OFFSET(ItemDataTail, BONUS) == 0xB &&
  PORT_OFFSET(ItemDataTail, GROWTH) == 0x15 && PORT_OFFSET(ItemDataTail, TRAIL) == 0x1D)

// makes the items from ItemData
void ItemsLoad(void) {
  u8 *DATA;
  const ItemDataTail *TAIL;
  ItemRec *ITEM;
  s32 i;
  s32 COUNT;

  DATA = IdentFind2(STR_ITEM_DATA);
  COUNT = read_count(&DATA);
  lbl_80375480 = COUNT;
#ifdef __MWERKS__
  lbl_80375484 = __construct_new_array(ArenaAllocPlain(COUNT * sizeof(ItemRec) + 0x10), ItemConstruct, 0, sizeof(ItemRec), COUNT);
#else
  lbl_80375484 = port_rt_construct_new_array(ArenaAllocPlain(COUNT * sizeof(ItemRec) + PORT_RT_ARRAY_HEADER_SIZE),
    ItemConstruct, NULL, sizeof(ItemRec), COUNT);
#endif
  for (i = 0, ITEM = lbl_80375484; i < lbl_80375480; i++, ITEM++) {
    ITEM->idx = i + 1;
    ITEM->name = READ_TEXT(&DATA);
    ITEM->KEY = READ_TEXT(&DATA);
    PORT_SET_ADDR32(char, ITEM->HELP_KEY, read_word(&DATA));
    // which rank it asks for, and what it counts as in the weapon triangle. they differ for a sword that casts wind
    ITEM->STYPE = ItemKindParse(READ_TEXT(&DATA));
    ITEM->f13 = ItemKindParse(READ_TEXT(&DATA));
    ITEM->SUSE = ItemGetUseKind(ITEM->name);
    ITEM->SRANK = RankParse(READ_TEXT(&DATA));
    ItemAddAttribute(ITEM, READ_TEXT(&DATA));
    ItemAddAttribute(ITEM, READ_TEXT(&DATA));
    ItemAddAttribute(ITEM, READ_TEXT(&DATA));
    ItemAddAttribute(ITEM, READ_TEXT(&DATA));
    ItemAddAttribute(ITEM, READ_TEXT(&DATA));
    ItemAddAttribute(ITEM, READ_TEXT(&DATA));
    // the kinds of classes it does more damage to
    { u16 *KINDS = &ITEM->KINDS; ClassKindsAddWord(KINDS, READ_TEXT(&DATA)); }
    { u16 *KINDS = &ITEM->KINDS; ClassKindsAddWord(KINDS, READ_TEXT(&DATA)); }
    // the effects of a magic weapon or staff
    PORT_SET_ADDR32(char, ITEM->EFFECT, read_word(&DATA));
    PORT_SET_ADDR32(char, ITEM->WEAPON_EFFECT, read_word(&DATA));
    TAIL = (const ItemDataTail *)DATA;
    ITEM->SPRICE = (TAIL->PRICE[0] << 8) + TAIL->PRICE[1];
    ITEM->COMBAT[ITEM_MAX_USES] = TAIL->COMBAT[ITEM_MAX_USES];
    ITEM->COMBAT[ITEM_POWER] = TAIL->COMBAT[ITEM_POWER];
    ITEM->COMBAT[ITEM_HIT] = TAIL->COMBAT[ITEM_HIT];
    ITEM->COMBAT[ITEM_WEIGHT] = TAIL->COMBAT[ITEM_WEIGHT];
    ITEM->COMBAT[ITEM_CRITICAL] = TAIL->COMBAT[ITEM_CRITICAL];
    ITEM->COMBAT[ITEM_MIN_RANGE] = TAIL->COMBAT[ITEM_MIN_RANGE];
    ITEM->COMBAT[ITEM_MAX_RANGE] = TAIL->COMBAT[ITEM_MAX_RANGE];
    ITEM->ICON = TAIL->ICON;
    ITEM->RANK_EXP = TAIL->RANK_EXP;
    ITEM->BONUS[STAT_HP] = TAIL->BONUS[STAT_HP];
    ITEM->BONUS[STAT_STRENGTH] = TAIL->BONUS[STAT_STRENGTH];
    ITEM->BONUS[STAT_MAGIC] = TAIL->BONUS[STAT_MAGIC];
    ITEM->BONUS[STAT_SKILL] = TAIL->BONUS[STAT_SKILL];
    ITEM->BONUS[STAT_SPEED] = TAIL->BONUS[STAT_SPEED];
    ITEM->BONUS[STAT_LUCK] = TAIL->BONUS[STAT_LUCK];
    ITEM->BONUS[STAT_DEFENSE] = TAIL->BONUS[STAT_DEFENSE];
    ITEM->BONUS[STAT_RESISTANCE] = TAIL->BONUS[STAT_RESISTANCE];
    ITEM->BONUS[ITEM_BONUS_MOVE] = TAIL->BONUS[ITEM_BONUS_MOVE];
    ITEM->BONUS[ITEM_BONUS_BUILD] = TAIL->BONUS[ITEM_BONUS_BUILD];
    ITEM->UGROWTH[STAT_HP] = TAIL->GROWTH[STAT_HP];
    ITEM->UGROWTH[STAT_STRENGTH] = TAIL->GROWTH[STAT_STRENGTH];
    ITEM->UGROWTH[STAT_MAGIC] = TAIL->GROWTH[STAT_MAGIC];
    ITEM->UGROWTH[STAT_SKILL] = TAIL->GROWTH[STAT_SKILL];
    ITEM->UGROWTH[STAT_SPEED] = TAIL->GROWTH[STAT_SPEED];
    ITEM->UGROWTH[STAT_LUCK] = TAIL->GROWTH[STAT_LUCK];
    ITEM->UGROWTH[STAT_DEFENSE] = TAIL->GROWTH[STAT_DEFENSE];
    ITEM->UGROWTH[STAT_RESISTANCE] = TAIL->GROWTH[STAT_RESISTANCE];
    ITEM->TRAIL = TAIL->TRAIL;
    ItemSetKindFlags((u8 *)ITEM);
    IdentAdd(ITEM->name, ITEM);
    DATA = NEXT_RECORD(TAIL);
  }
}
