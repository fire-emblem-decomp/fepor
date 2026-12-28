#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);
#endif
#include "game/item/item_strings.h"

// the kind an item word names
s32 ItemKindParse(const char *WORD) {
  if (strcmp(WORD, STR_WORD_SWORD) == 0) {
    return ITEM_KIND_SWORD;
  }
  if (strcmp(WORD, STR_WORD_LANCE) == 0) {
    return ITEM_KIND_LANCE;
  }
  if (strcmp(WORD, STR_WORD_AXE) == 0) {
    return ITEM_KIND_AXE;
  }
  if (strcmp(WORD, STR_WORD_BOW) == 0) {
    return ITEM_KIND_BOW;
  }
  if (strcmp(WORD, STR_WORD_FLAME) == 0) {
    return ITEM_KIND_FLAME;
  }
  if (strcmp(WORD, STR_WORD_THUNDER) == 0) {
    return ITEM_KIND_THUNDER;
  }
  if (strcmp(WORD, STR_WORD_WIND) == 0) {
    return ITEM_KIND_WIND;
  }
  if (strcmp(WORD, STR_WORD_ROD) == 0) {
    return ITEM_KIND_ROD;
  }
  if (strcmp(WORD, STR_WORD_KNIFE) == 0) {
    return ITEM_KIND_KNIFE;
  }
  if (strcmp(WORD, STR_WORD_FANG) == 0) {
    return ITEM_KIND_FANG;
  }
  if (strcmp(WORD, STR_WORD_ITEM) == 0) {
    return ITEM_KIND_ITEM;
  }
  return strcmp(WORD, STR_WORD_ACC) ? 0 : ITEM_KIND_ACC;
}
