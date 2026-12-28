#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/proto/system_functions.h"
#include "game/system/disc_listing.h"

#ifdef __MWERKS__
void __dl__FPv(void *MEMORY);
#endif

// frees the listing of a folder
s32 DiscFreeListing(void) {
  __dl__FPv(DiscListing);
  DiscListing = NULL;
  return 1;
}
