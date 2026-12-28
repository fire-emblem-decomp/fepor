#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// a person by its place in PersonData, the first is 1. saves keep the number
Unit802BB9C4Person *PersonGetByIndex(s32 INDEX) {
  if (INDEX == 0) {
    return 0;
  }
  return lbl_80375474 + (INDEX - 1);
}
