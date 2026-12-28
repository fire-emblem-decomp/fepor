#ifndef GAME_STEAL_TARGET_VISITOR_H
#define GAME_STEAL_TARGET_VISITOR_H

#include "game/proto/steal_target_filters.h"

#ifdef __MWERKS__
typedef struct StealTargetVisitor {
  void *VT;
  Unit802BB9C4 *UNIT;
  StealTargetPredicate PREDICATE;
  u8 X, Y;
} StealTargetVisitor;
PORT_LAYOUT(StealTargetVisitorLayout, PORT_OFFSET(StealTargetVisitor, UNIT) == 4 &&
  PORT_OFFSET(StealTargetVisitor, PREDICATE) == 8 && PORT_OFFSET(StealTargetVisitor, X) == 12)
#elif defined(__cplusplus)
#include "game/map/visitor.h"
struct StealTargetVisitor : Visitor {
  Unit802BB9C4 *UNIT;
  StealTargetPredicate PREDICATE;
  u8 X, Y;

  void visit(void *TARGET) override;
  void v1(s8 CELL_X, s8 CELL_Y) override;
};
#else
struct StealTargetVisitor;
#endif

#endif
