#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/ident_base.h"
#pragma force_active off
#pragma cplusplus on
#include "game/item/item_slot.h"
extern "C" {

#include "game/item/item_strings.h"
#include "game/save/system_record.h"

}

struct LanguageState {
  u32 WORD;
  u8 BYTE;
  LanguageState(u8 VALUE) : WORD((u64)(s32)VALUE), BYTE(WORD) {}
};

static inline char *getName(ItemRec *D) {
  uptr LOOKUP = (sptr)IdentFind(D->KEY);
  if (LOOKUP != 0) {
    return MessageGet(D->KEY);
  }
  return D->name;
}

static inline s32 articleType(ItemRec *D) {
  char *S;
  if (D->flags & ITEM_ARTICLE_A) {
    return 1;
  }
  if (D->flags & ITEM_ARTICLE_AN) {
    return 2;
  }
  if (D->flags & ITEM_ARTICLE_THE) {
    return 3;
  }
  if (D->flags & ITEM_ARTICLE_NONE) {
    return 0;
  }
  if (D->flags & ITEM_VALUABLE) {
    return 3;
  }
  S = getName(D);
  if (S == 0) {
    return 0;
  }
  switch (*S) {
  case 'A':
  case 'E':
  case 'I':
  case 'O':
  case 'U':
  case 'a':
  case 'e':
  case 'i':
  case 'o':
  case 'u':
    return 2;
  default:
    return 1;
  }
}

static inline char *article(ItemRec *D, u8 CAP, const LanguageState &LANGUAGE) {
  if (LANGUAGE.BYTE == 1) {
    s32 T = articleType(D);
    if (CAP) {
      switch (T) {
      case 1:
        return STR_A_CAPITAL;
      case 2:
        return STR_AN_CAPITAL;
      case 3:
        return STR_THE_CAPITAL;
      }
    } else {
      switch (T) {
      case 1:
        return STR_A;
      case 2:
        return STR_AN;
      case 3:
        return STR_THE;
      }
    }
    return STR_EMPTY;
  }
  return STR_EMPTY;
}

// the english article for an item's name, "a", "an" or "the". empty in every other language and for names without one, CAP makes
// the first letter a capital
extern "C" char *ItemSlotGetArticle(ItemSlot *ARG0, u8 CAP) {
  ItemRec *D = ARG0->ITEM;

  if (D == 0) {
    return STR_EMPTY;
  }
  LanguageState LANGUAGE(SYSTEM_RECORD.lang);
  if (LANGUAGE.WORD != 1) {
    return STR_EMPTY;
  }
  if (ARG0->FORGED) {
    return CAP ? STR_THE_CAPITAL : STR_THE;
  }
  return article(D, CAP, LANGUAGE);
}
