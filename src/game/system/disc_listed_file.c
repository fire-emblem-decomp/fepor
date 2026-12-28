#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/disc_listing.h"

// a file of the folder DiscListFolder has listed, its record begins with the name
void *DiscListedFile(s32 INDEX) {
  if (DiscListing == NULL) {
    return NULL;
  }
  return &DiscListing->FILES[INDEX];
}
