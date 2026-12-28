#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

// a class by its place in JobData, the first is 1. saves keep the number
sptr JobGetByIndex(s32 INDEX) {
  if (INDEX == 0) {
    return 0;
  }
  return (sptr)(lbl_8037547C + (INDEX - 1));
}
