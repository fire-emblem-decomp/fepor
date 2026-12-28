#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/proto/ident_base.h"

void *ItemGetByIID(const char *IID) {
  return (void *)IdentFind(IID);
}
