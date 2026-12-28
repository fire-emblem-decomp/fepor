#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/map/visitor_obj.h"
#include "game/proto/unit_functions.h"
#include "game/map/target_list.h"
#include "game/proto/kouho_selector.h"
#ifndef __MWERKS__
#include "game/proto/unit_functions_apart.h"
#endif

#ifdef __MWERKS__
s32 UnitGetStaffHitRate(void *, void *);
#endif

// lists a friend with the hit rate of a status staff
void RescueStaffVisitUnit(void *COLLECTOR, void *TARGET) {
  u8 ID;
  u8 Y;
  u8 X;
  if (ForceGetRelation((((Unit802BB9C4 *)(((VisitorObj *)COLLECTOR)->unit))->GROUP), (((Unit802BB9C4 *)(TARGET))->GROUP)) != RELATION_HOSTILE) {
    ID = (((Unit802BB9C4 *)(TARGET))->ID);
    Y = (((Unit802BB9C4 *)(TARGET))->UY);
    X = (((Unit802BB9C4 *)(TARGET))->UX);
    KouhoListAdd(&lbl_802F99C0, X, Y, ID, UnitGetStaffHitRate(((VisitorObj *)COLLECTOR)->unit, TARGET));
  }
}
