#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/disc_listing.h"

s32 DiscCountListedFiles(void) {
  if (DiscListing == NULL) {
    return 0;
  }
  return DiscListing->COUNT;
}
