#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/unit/unit_ids.h"
#include "game/proto/unit_functions.h"
#pragma cplusplus on
#pragma use_lmw_stmw on

#include "game/list_link.h"

// the unit whose partners the list has
struct PartnerCompare {
  void *UNIT;
};

extern "C" {
s8 UnitFindSupportOfPerson(void *UNIT, uptr PARTNER);
u8 PersonGetYellLevel(void *UNIT, s32 INDEX);
u8 UnitGetSupportPoints(void *UNIT, s32 INDEX);
void PartnerListMerge(LinkList *LIST, LinkList *OTHER, PartnerCompare COMPARE);
#ifdef __MWERKS__
void __dl__FPv(void *NODE);
#endif
}

#define PERSON_OF(NODE) (((LinkS32 *)(NODE))->VAL)

// a partner only counts while he is in the player's army
static inline void *in_army(void *PARTNER) {
  if (PARTNER != NULL) {
    u8 FACTION = ((Unit802BB9C4 *)PARTNER)->GROUP->FACTION;
    if (FACTION != FACTION_PLAYER && FACTION != FACTION_ABSENT && FACTION != FACTION_DEAD && FACTION != FACTION_FEIGNED_DEATH) {
      PARTNER = NULL;
    }
  }
  return PARTNER;
}

// whether a partner comes before another: those in the army first, then by the level of the support and by its points
static inline u8 comes_before(const PartnerCompare &COMPARE, u32 OTHER, u32 PARTNER) {
  void *FIRST;
  void *SECOND;
  s8 FIRST_INDEX;
  s8 SECOND_INDEX;

  FIRST = UnitGetByPerson(PORT_GADDR(Unit802BB9C4Person *, PARTNER));
  SECOND = UnitGetByPerson(PORT_GADDR(Unit802BB9C4Person *, OTHER));
  FIRST = in_army(FIRST);
  SECOND = in_army(SECOND);
  if (FIRST == NULL && SECOND == NULL) {
    return 1;
  }
  if (FIRST == NULL) {
    return 0;
  }
  if (SECOND == NULL) {
    return 1;
  }
  FIRST_INDEX = UnitFindSupportOfPerson(COMPARE.UNIT, PORT_GWORD(PARTNER));
  SECOND_INDEX = UnitFindSupportOfPerson(COMPARE.UNIT, PORT_GWORD(OTHER));
  if (PersonGetYellLevel(COMPARE.UNIT, FIRST_INDEX) != PersonGetYellLevel(COMPARE.UNIT, SECOND_INDEX)) {
    return PersonGetYellLevel(COMPARE.UNIT, FIRST_INDEX) >= PersonGetYellLevel(COMPARE.UNIT, SECOND_INDEX);
  }
  return UnitGetSupportPoints(COMPARE.UNIT, FIRST_INDEX) >= UnitGetSupportPoints(COMPARE.UNIT, SECOND_INDEX);
}

// sorts the partners in the support screen, the sort of the c++ library's list: it halves the list, sorts both parts and merges
// them (PartnerListMerge)
extern "C" void PartnerListSort(LinkList *LIST, PartnerCompare COMPARE) {
  switch ((s32)LIST->COUNT) {
  case 0:
  case 1:
    break;
  case 2: {
    Link *FIRST;
    Link *SECOND;
    FIRST = LIST->END.NEXT;
    SECOND = FIRST->NEXT;
    // two change places by swapping the links of both and of the end
    if (comes_before(COMPARE, PERSON_OF(FIRST), PERSON_OF(SECOND))) {
      Link *LINK;
      LINK = FIRST->PREV;
      FIRST->PREV = FIRST->NEXT;
      FIRST->NEXT = LINK;
      LINK = SECOND->PREV;
      SECOND->PREV = SECOND->NEXT;
      SECOND->NEXT = LINK;
      LINK = LIST->END.PREV;
      LIST->END.PREV = LIST->END.NEXT;
      LIST->END.NEXT = LINK;
    }
    break;
  }
  default: {
    Link *MIDDLE = LIST->END.NEXT;
    u32 HALF = LIST->COUNT >> 1;
    Link *LAST;
    LinkList REST;
    u32 i;
    for (i = HALF; i != 0; i--) {
      MIDDLE = MIDDLE->NEXT;
    }
    REST.COUNT = 0;
    REST.END.NEXT = &REST.END;
    REST.END.PREV = &REST.END;
    LAST = LIST->END.PREV;
    MIDDLE->PREV->NEXT = LAST->NEXT;
    LAST->NEXT->PREV = MIDDLE->PREV;
    REST.END.PREV->NEXT = MIDDLE;
    MIDDLE->PREV = REST.END.PREV;
    REST.END.PREV = LAST;
    LAST->NEXT = &REST.END;
    REST.COUNT = LIST->COUNT - HALF;
    LIST->COUNT = HALF;
    PartnerListSort(LIST, COMPARE);
    PartnerListSort(&REST, COMPARE);
    PartnerListMerge(LIST, &REST, COMPARE);
    // the destructor of the second half, which is empty by now
    {
      Link *NODE = REST.END.NEXT;
      if (NODE != &REST.END) {
        LAST = REST.END.PREV;
        NODE->PREV->NEXT = LAST->NEXT;
        LAST->NEXT->PREV = NODE->PREV;
        while (NODE != &REST.END) {
          Link *GONE = NODE;
          NODE = NODE->NEXT;
          __dl__FPv(GONE);
          REST.COUNT--;
        }
      }
    }
  }
  }
}
