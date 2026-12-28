// item kinds and attribute flags. the attribute names are the words ItemAddAttribute looks for in ItemData, the five class flags
// at the bottom come from the item's kind (ItemSetKindFlags)
#ifndef GAME_ITEM_IDS_H
#define GAME_ITEM_IDS_H

// the kind word of an item (ItemKindParse). the first ten are also the rows of the weapon ranks
typedef enum ItemKindId {
  ITEM_KIND_SWORD,
  ITEM_KIND_LANCE,
  ITEM_KIND_AXE,
  ITEM_KIND_BOW,
  ITEM_KIND_FLAME,
  ITEM_KIND_THUNDER,
  ITEM_KIND_WIND,
  ITEM_KIND_ROD,
  ITEM_KIND_KNIFE,
  ITEM_KIND_FANG,
  ITEM_KIND_ITEM,
  ITEM_KIND_ACC,
  // what the code uses for an empty slot
  ITEM_KIND_NONE
} ItemKindId;

// what a staff or a tool is for, the U14 of an item (ItemGetUseKind)
#define ITEM_USE_HEAL 0x81
#define ITEM_USE_CURE 0x83
#define ITEM_USE_INFLICT 0x84
// warp, rescue, unlock, the keys and the mine
#define ITEM_USE_MOVE_OR_OPEN 0x85
#define ITEM_USE_REPAIR 0x86
#define ITEM_USE_BOOST 0x87

// the bytes of an item record that only weapons and staves use
typedef enum ItemCombat {
  ITEM_MAX_USES,
  ITEM_POWER,
  ITEM_HIT,
  ITEM_WEIGHT,
  ITEM_CRITICAL,
  ITEM_MIN_RANGE,
  ITEM_MAX_RANGE
} ItemCombat;

// the experience at which each weapon rank starts, one byte per weapon kind
#define WEAPON_RANK_E 1
#define WEAPON_RANK_D 31
#define WEAPON_RANK_C 71
#define WEAPON_RANK_B 121
#define WEAPON_RANK_A 181
#define WEAPON_RANK_S 251

// the item bonuses after the eight stats (UnitStat)
#define ITEM_BONUS_MOVE 8
#define ITEM_BONUS_BUILD 9

// a maximum range of this value means half the user's magic, from 5 to 15 (ItemGetMaxRangeFor)
#define ITEM_RANGE_MAGIC 0xFF

#define ITEM_WEAPON 0x1
#define ITEM_MAGIC 0x2
#define ITEM_STAFF 0x4
#define ITEM_TOOL 0x8
#define ITEM_ACCESSORY 0x10
#define ITEM_TWICE 0x20
#define ITEM_MAGSW 0x40
#define ITEM_REVATR 0x80
#define ITEM_FANG 0x200
#define ITEM_LONGFAR 0x400
#define ITEM_POISON 0x800
#define ITEM_SHOOTER 0x1000
#define ITEM_CRIT0 0x2000
#define ITEM_SEALCRIT 0x4000
#define ITEM_SKYSFXSEAL 0x8000
#define ITEM_LYCSFXSEAL 0x10000
#define ITEM_LYCDAMHALF 0x20000
#define ITEM_SFXSEAL 0x40000
#define ITEM_FINALONLY 0x80000
#define ITEM_BLACKONLY 0x100000
#define ITEM_HEROONLY 0x200000
#define ITEM_HUMANONLY 0x400000
#define ITEM_BEASTONLY 0x800000
#define ITEM_KNIGHTONLY 0x1000000
#define ITEM_SHOOTONLY 0x2000000
#define ITEM_EQA 0x4000000
#define ITEM_EQB 0x8000000
#define ITEM_EQC 0x10000000
#define ITEM_EQD 0x20000000
#define ITEM_EQREVA 0x40000000
// all the ones that only some units can use, ITEM_FINALONLY to ITEM_EQREVA
#define ITEM_FOR_SOME 0x7FF80000
#define ITEM_BEASTSAMUL 0x100000000ULL
// "JH" in the data: a laguz in beast form fights with half of what the form adds
#define ITEM_HALF_BEAST 0x200000000ULL
#define ITEM_MOVTW 0x400000000ULL
#define ITEM_BREATH 0x800000000ULL
#define ITEM_RESIRE 0x1000000000ULL
#define ITEM_WEAKA 0x2000000000ULL
#define ITEM_STORMSW 0x4000000000ULL
#define ITEM_FLUTTER 0x8000000000ULL
#define ITEM_INFINITY 0x10000000000ULL
#define ITEM_VALUABLE 0x20000000000ULL
// the english article of the item's name, "a", "an", "the" or none (ItemSlotGetArticle)
#define ITEM_ARTICLE_A 0x40000000000ULL
#define ITEM_ARTICLE_AN 0x80000000000ULL
#define ITEM_ARTICLE_THE 0x100000000000ULL
#define ITEM_ARTICLE_NONE 0x200000000000ULL

#endif
