#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/system/aram_copies.h"

// the same for the copies AramReconstruct makes, which waits for them itself
void AramMoveDone(AramRequestAddress REQUEST) {
  ARAM_COPIES -= 1;
}
