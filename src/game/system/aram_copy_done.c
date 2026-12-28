#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/system/aram_copies.h"

// a file has been copied
void AramCopyDone(AramRequestAddress REQUEST) {
  Aram8033C270 *BLOCK = (Aram8033C270 *)(uptr)REQUEST;
  BLOCK->CALLBACK(BLOCK->CONTEXT);
  ARAM_COPIES -= 1;
}
