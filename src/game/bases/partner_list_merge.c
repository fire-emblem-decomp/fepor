#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#pragma cplusplus on
#pragma force_active off
#pragma use_lmw_stmw on

#include "game/list_link.h"

struct PartnerNode : Link {
  u32 PERSON;
};

// the iterator and the list of the c++ library, as far as a merge needs them
struct PartnerIt {
  Link *NODE;
  PartnerIt() : NODE(0) {}
  explicit PartnerIt(Link *AT) : NODE(AT) {}
  PartnerIt(const PartnerIt &OTHER) : NODE(OTHER.NODE) {}
  u32 &operator*() const { return static_cast<PartnerNode *>(NODE)->PERSON; }
  PartnerIt &operator++() { NODE = NODE->NEXT; return *this; }
  PartnerIt &operator--() { NODE = NODE->PREV; return *this; }
  PartnerIt operator++(int) { PartnerIt OLD = *this; ++*this; return OLD; }
  PartnerIt operator--(int) { PartnerIt OLD = *this; --*this; return OLD; }
  friend bool operator==(const PartnerIt &A, const PartnerIt &B) { return A.NODE == B.NODE; }
  friend bool operator!=(const PartnerIt &A, const PartnerIt &B) { return !(A == B); }
};

struct PartnerList {
  s32 COUNT;
  Link END;
  PartnerIt begin() { return PartnerIt(END.NEXT); }
  PartnerIt end() { return PartnerIt(&END); }
  static void transfer(PartnerIt PLACE, PartnerIt FIRST, PartnerIt LAST) {
    Link *TAIL = LAST.NODE->PREV;
    FIRST.NODE->PREV->NEXT = TAIL->NEXT;
    TAIL->NEXT->PREV = FIRST.NODE->PREV;
    PLACE.NODE->PREV->NEXT = FIRST.NODE;
    FIRST.NODE->PREV = PLACE.NODE->PREV;
    PLACE.NODE->PREV = TAIL;
    TAIL->NEXT = PLACE.NODE;
  }
};

extern "C" {
Unit802BB9C4 *UnitGetByPerson(Unit802BB9C4Person *PERSON);
s8 UnitFindSupportOfPerson(void *UNIT, uptr PARTNER);
s32 PersonGetYellLevel(void *UNIT, s32 INDEX);
u8 UnitGetSupportPoints(void *UNIT, s32 INDEX);
// mwcc passes the iterator by reference, the host passes the node slot the definition takes
#ifdef __MWERKS__
void ListSplice(PartnerList *LIST, PartnerIt PLACE, PartnerList *OTHER);
#define SPLICE(LIST, PLACE, OTHER) ListSplice((LIST), (PLACE), (OTHER))
#else
void ListSplice(PartnerList *LIST, Link **PLACE, PartnerList *OTHER);
#define SPLICE(LIST, PLACE, OTHER) ListSplice((LIST), &(PLACE).NODE, (OTHER))
#endif
}

// a partner only counts while he is in the player's army
static inline void keep_in_army(Unit802BB9C4 *&PARTNER) {
  if (PARTNER != 0) {
    u8 FACTION = PARTNER->GROUP->FACTION;
    if (FACTION != FACTION_PLAYER && FACTION != FACTION_ABSENT && FACTION != FACTION_DEAD && FACTION != FACTION_FEIGNED_DEATH) {
      PARTNER = 0;
    }
  }
}

struct PartnerCompare;
static inline bool comes_before(const PartnerCompare &COMPARE, const u32 &PARTNER, const u32 &OTHER);

struct PartnerCompare {
  // whose partners they are
  void *UNIT;
  bool operator()(const u32 &PARTNER, const u32 &OTHER) const {
    return comes_before(*this, PARTNER, OTHER);
  }
};

// whether a partner comes before another: those in the army first, then by the level of the support and by its points
static inline bool comes_before(const PartnerCompare &COMPARE, const u32 &PARTNER, const u32 &OTHER) {
  Unit802BB9C4 *FIRST;
  u32 SECOND_PERSON = OTHER;
  u32 FIRST_PERSON = PARTNER;
  Unit802BB9C4 *SECOND;
  FIRST = UnitGetByPerson(PORT_GADDR(Unit802BB9C4Person *, FIRST_PERSON));
  SECOND = UnitGetByPerson(PORT_GADDR(Unit802BB9C4Person *, SECOND_PERSON));
  keep_in_army(FIRST);
  keep_in_army(SECOND);
  if (FIRST == 0 && SECOND == 0) {
    return true;
  }
  if (FIRST == 0) {
    return false;
  }
  if (SECOND == 0) {
    return true;
  }
  {
    s8 FIRST_INDEX = UnitFindSupportOfPerson(COMPARE.UNIT, PORT_GWORD(FIRST_PERSON));
    s8 SECOND_INDEX = UnitFindSupportOfPerson(COMPARE.UNIT, PORT_GWORD(SECOND_PERSON));
    if ((u8)PersonGetYellLevel(COMPARE.UNIT, FIRST_INDEX) != (u8)PersonGetYellLevel(COMPARE.UNIT, SECOND_INDEX)) {
      return (u8)PersonGetYellLevel(COMPARE.UNIT, FIRST_INDEX) >= (u8)PersonGetYellLevel(COMPARE.UNIT, SECOND_INDEX);
    }
    return UnitGetSupportPoints(COMPARE.UNIT, FIRST_INDEX) >= UnitGetSupportPoints(COMPARE.UNIT, SECOND_INDEX);
  }
}

// merges a sorted list of partners into another one, the merge of the c++ library's list
extern "C" void PartnerListMerge(PartnerList *LIST, PartnerList *OTHER, PartnerCompare COMPARE) {
  if (LIST != OTHER) {
    PartnerIt PLACE = LIST->begin();
    PartnerIt END = LIST->end();
    PartnerIt FIRST = OTHER->begin();
    PartnerIt OTHER_END = OTHER->end();
    while (PLACE != END && FIRST != OTHER_END) {
      if (COMPARE(*FIRST, *PLACE)) {
        // all that belong in front of this one go there together
        PartnerIt LAST = FIRST;
        ++LAST;
        s32 COUNT = 1;
        for (; LAST != OTHER_END; ++LAST, ++COUNT) {
          if (!COMPARE(*LAST, *PLACE)) break;
        }
        PartnerList::transfer(PLACE, FIRST, LAST);
        FIRST = LAST;
        OTHER->COUNT -= COUNT;
        LIST->COUNT += COUNT;
      }
      ++PLACE;
    }
    if (FIRST != OTHER_END) {
      SPLICE(LIST, PLACE, OTHER);
    }
  }
}
