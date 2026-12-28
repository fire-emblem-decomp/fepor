#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/unit/unit_record.h"
#pragma cplusplus on

// the original reads the person pointer and its support table through volatile fields
static inline Unit802BB9C4Person *volatile *person(Unit802BB9C4 *UNIT) {
  return (Unit802BB9C4Person *volatile *)&UNIT->PERSON;
}

static inline PortSlot_Unit802BB9C4SupportTable volatile *supports(Unit802BB9C4Person *PERSON) {
  return (PortSlot_Unit802BB9C4SupportTable volatile *)&PERSON->SUPPORTS;
}

struct ClassKey {
  u64 VALUE;
  ClassKey(Unit802BB9C4Person *KEY) : VALUE((uptr)KEY) {}
  bool operator()(void *ENTRY) const { return (uptr)ENTRY == (uptr)VALUE; }
};

static inline u8 count(Unit802BB9C4Person *CURRENT) {
  Unit802BB9C4SupportTable *TABLE = PORT_VPTR(Unit802BB9C4SupportTable, *supports(CURRENT));
  return TABLE == 0 ? 0 : (u8)PORT_RD32(u32, TABLE->COUNT);
}

static inline void *get(Unit802BB9C4Person *CURRENT, s32 INDEX) {
  return PORT_GADDR(void *, PORT_RD32(u32, (PORT_VPTR(Unit802BB9C4SupportTable, *supports(CURRENT)))->E[INDEX].ID));
}

static inline s8 find(Unit802BB9C4 *UNIT, const ClassKey &KEY, Unit802BB9C4Person **CURRENT) {
  s32 FOUND;
  *CURRENT = *person(UNIT);
  for (FOUND = 0; FOUND < count(*CURRENT); FOUND++) {
    if (KEY(PORT_GADDR(void *, PORT_RD32(u32, (PORT_VPTR(Unit802BB9C4SupportTable, *supports(*person(UNIT))))->E[FOUND].ID)))) {
      return FOUND;
    }
  }
  return -1;
}

// ends every support of the unit: the points go to 0 on its own side and in each partner's record
extern "C" void UnitEndSupports(Unit802BB9C4 *UNIT) {
  s32 i;
  Unit802BB9C4 *PARTNER;
  s8 FOUND;
  Unit802BB9C4Person *CURRENT;

  if (PORT_VPTR(Unit802BB9C4SupportTable, *supports(*person(UNIT))) != 0) {
    for (i = 0; CURRENT = *person(UNIT), i < count(CURRENT); i++) {
      PARTNER = UnitGetByPerson(static_cast<Unit802BB9C4Person *>(get(CURRENT, i)));
      if (PARTNER != 0) {
        FOUND = find(PARTNER, ClassKey(*person(UNIT)), &CURRENT);
        if (FOUND >= 0) {
          UNIT->SUPPORT[i] = 0;
          PARTNER->SUPPORT[FOUND] = 0;
        }
      }
    }
  }
}
