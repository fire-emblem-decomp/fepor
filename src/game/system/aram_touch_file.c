#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions_apart.h"
#include "game/proto/file_cache.h"

// notes that the file was needed now
void AramTouchFile(Aram8033C270 *BLOCK) {
  BLOCK->USED_AT = GetSeconds();
}
