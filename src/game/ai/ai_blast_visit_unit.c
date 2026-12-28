#ifdef __MWERKS__
#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/map/target_list.h"

typedef struct {
  u8 X;
  u8 Y;
  u8 UNIT_ID;
  u8 COUNT;
} Entry;

typedef struct {
  u32 PAD;
  StealTargetPredicate FILTER;
  u8 X;
  u8 Y;
} TileCollector;

Entry *KouhoListFind(void *, u8, u8);
void KouhoListAdd(void *arg0, s32 a, s32 b, s32 c, s32 d);

inline void set_entry(Entry *ENTRY, u8 X, u8 Y, u8 UNIT_ID, u8 COUNT) {
  ENTRY->X = X;
  ENTRY->Y = Y;
  ENTRY->UNIT_ID = UNIT_ID;
  ENTRY->COUNT = COUNT;
}

// visitor of an onager's area. counts one more target for the tile it is at and lists the tile with the first
void AiBlastVisitUnit(TileCollector *COLLECTOR, Unit802BB9C4 *UNIT) {
  Entry *ENTRY;
  if ((u8)COLLECTOR->FILTER(UNIT)) {
    ENTRY = KouhoListFind(&lbl_802F99C0, COLLECTOR->X, COLLECTOR->Y);
    if (ENTRY == NULL) {
      KouhoListAdd(&lbl_802F99C0, COLLECTOR->X, COLLECTOR->Y, 0, 1);
    } else {
      set_entry(ENTRY, COLLECTOR->X, COLLECTOR->Y, 0, ENTRY->COUNT + 1);
    }
  }
}
#endif
