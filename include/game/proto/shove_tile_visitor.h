#ifndef GAME_PROTO_SHOVE_TILE_VISITOR_H
#define GAME_PROTO_SHOVE_TILE_VISITOR_H
#include "game/ai/steal_target_predicate.h"

#include "game/unit/unit_record.h"

// looks for the tiles a unit can shove a target from
#if defined(__cplusplus) && !defined(__MWERKS__)
#include "game/map/visitor.h"
PORT_CPP_BEGIN
struct Mover801039D8 : Visitor {
  Unit802BB9C4 *UNIT;
  StealTargetPredicate CHECK;
  u8 X, Y;

  void visit(void *TARGET) override;
  void v1(s8 CELL_X, s8 CELL_Y) override;
};
PORT_CPP_END
#elif defined(__MWERKS__)
typedef struct Mover801039D8 {
  void *VT;
  Unit802BB9C4 *UNIT;
  StealTargetPredicate CHECK;
  u8 X, Y;
} Mover801039D8;
#else
struct Mover801039D8;
#endif

PORT_C_BEGIN
void AiShoveVisitUnit(struct Mover801039D8 *COLLECTOR, Unit802BB9C4 *TARGET);
void AiShoveVisitTile(struct Mover801039D8 *COLLECTOR, s8 X, s8 Y);
PORT_C_END

#endif
