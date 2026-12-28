#ifndef GAME_AI_ROCK_VISITOR_H
#define GAME_AI_ROCK_VISITOR_H
#include "game/ai/steal_target_predicate.h"

typedef struct Cb80298698 {
#ifdef __MWERKS__
  void *VT;
#endif
  StealTargetPredicate check;
} Cb80298698;

PORT_C_BEGIN
void AiRockVisitUnit(Cb80298698 *arg0, u8 *arg1);
PORT_C_END

#endif
