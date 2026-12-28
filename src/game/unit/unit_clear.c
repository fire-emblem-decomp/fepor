#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/unit/unit_record.h"

// empties a unit record. an index of 0 or more also becomes the record's id
void UnitClear(Unit802BB9C4 *UNIT, s32 ID) {
  s32 i;
  s32 j;

  UNIT->PREV = 0;
  UNIT->NEXT = 0;
  UNIT->PERSON = NULL;
  UNIT->CLASS = 0;
  UNIT->GROUP = 0;
  UNIT->LINK = 0;
  for (i = 0; i < 6; i++) UNIT->A19A[i] = 0;
  UNIT->FLAGS = 0;
  UnitStatesClear(&UNIT->ST);
  UNIT->HP = 0;
  for (i = 7; i >= 0; i--) UNIT->GAINS[i] = 0;
  for (i = 7; i >= 0; i--) UNIT->GROW[i] = 0;
  for (i = 3; i >= 0; i--) UNIT->SKILLW[i] = 0;
  for (j = 0; j < 4; j++) {
    ItemSlotClear(&UNIT->ITEMS[j]);
    ItemSlotClear(&(&UNIT->ITEMS[4])[j]);
  }
  for (i = 0; i < 8; i++) UNIT->RANK[i] = 0;
  for (i = 0; i < 6; i++) UNIT->F228.A228[i] = 0;
  for (i = 0; i < 2; i++) UNIT->F228.A234[i] = 0;
  if (ID >= 0) {
    UNIT->ID = ID;
  }
}
