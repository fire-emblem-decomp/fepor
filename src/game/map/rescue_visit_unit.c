#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"

// lists a friend light enough to carry that carries nobody and isn't carried
void RescueVisitUnit(void *COLLECTOR, void *NEIGHBOUR) {
  typedef struct { void *TABLE; Unit802BB9C4 *UNIT; } RescueVisitor;
  const RescueVisitor *VISITOR = COLLECTOR;
  Unit802BB9C4 *TARGET = NEIGHBOUR;
  if (ForceGetRelation(VISITOR->UNIT->GROUP, TARGET->GROUP) != RELATION_HOSTILE && (u8)UnitCanCarry(VISITOR->UNIT, TARGET) != 0 && !(TARGET->FLAGS & (UNIT_CARRIES | UNIT_CARRIED))) {
    KouhoListAdd(&lbl_802F99C0, TARGET->UX, TARGET->UY, TARGET->ID, 0);
  }
}
