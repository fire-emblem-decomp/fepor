#ifndef GAME_SHOVE_VISITOR_H
#define GAME_SHOVE_VISITOR_H

#include "game/unit/unit_record.h"

typedef struct Shove8028EC10 {
#ifdef __MWERKS__
  void *VT;
#endif
  Unit802BB9C4 *UNIT;
  s32 DISTANCE;
} Shove8028EC10;

PORT_C_ENTRY void ShoveVisitUnit(Shove8028EC10 *SHOVE, Unit802BB9C4 *TARGET);

#endif
