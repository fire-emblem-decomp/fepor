#include "m2c/m2c_prelude.h"
#include "game/proto/unit_tst_skill.h"
#include "game/map/target_list.h"
#include "game/unit/unit_record.h"
#pragma cplusplus on
// what a key opens, the OPENS bits
struct KeyKind {
  u8 OPENS;
  KeyKind() {}
  KeyKind(const KeyKind &OTHER) : OPENS(OTHER.OPENS) {}
};
extern "C" {
void KeyGetKind(u8 *OPENS, uptr ITEM);
void KeyOpensAll(KeyKind *KIND);
#ifdef __MWERKS__
void CollectLocksForKey(u8 *UNIT, KeyKind KIND);
#else
void CollectLocksForKey(Unit802BB9C4 *UNIT, u8 OPENS);
#endif

// whether a unit stands beside a lock that a key opens. a thief opens everything with any key
s32 KeyEffectCanUse(u8 *UNIT, uptr KEY) {
  KeyKind KIND;
  KeyKind OF_KEY;

  KeyGetKind(&OF_KEY.OPENS, KEY);
  KIND = OF_KEY;
  if (UnitTstSkill(reinterpret_cast<Unit802BB9C4 *>(UNIT)->SKILLW, SID_STEAL)) {
    KeyOpensAll(&KIND);
  }
#ifdef __MWERKS__
  CollectLocksForKey(UNIT, KIND);
#else
  CollectLocksForKey(reinterpret_cast<Unit802BB9C4 *>(UNIT), KIND.OPENS);
#endif
  if (lbl_802F99C0.count != 0) {
    return 1;
  }
  return 0;
}
}
