#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions.h"
#include "game/proto/text_functions_apart.h"

// the file of the font that is set
void *FontGetFile(void) {
  return FontGetCurrentFile();
}
