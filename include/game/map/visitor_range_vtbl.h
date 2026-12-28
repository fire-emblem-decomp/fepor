// vtable at 0x8028EC00, written into the vt slot of the visitor records in CollectShooterTargets, CollectBreakTargets and CollectAttackTargets
#ifndef GAME_VISITOR_RANGE_VTBL_H
#define GAME_VISITOR_RANGE_VTBL_H

#include "game/map/visitor_obj.h"

extern void *lbl_8028EC00[4];

#ifdef __MWERKS__
typedef struct VisitorRange8028EC00 {
  VisitorObj STATE;
  s32 THRESHOLD;
} VisitorRange8028EC00;

PORT_LAYOUT(VisitorRange8028EC00Layout,
  PORT_OFFSET(VisitorRange8028EC00, STATE) == 0 && PORT_OFFSET(VisitorRange8028EC00, THRESHOLD) == 8)
#endif

#endif
