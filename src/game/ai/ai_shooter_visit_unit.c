#ifdef __MWERKS__
#include "m2c/m2c_prelude.h"
#include "game/ai/steal_target_predicate.h"
#include "game/map/target_list.h"
#include "game/unit/unit_record.h"
#include "game/proto/kouho_selector.h"

typedef struct {
  void *TABLE;
  StealTargetPredicate FILTER;
} Visitor;

// visitor of a shooter's reach. puts a unit the filter wants on the list
void AiShooterVisitUnit(Visitor *VISITOR, Unit802BB9C4 *UNIT) {
  if ((u8)VISITOR->FILTER(UNIT)) {
    KouhoListAdd(&lbl_802F99C0, UNIT->UX, UNIT->UY, UNIT->ID, 0);
  }
}
#endif
