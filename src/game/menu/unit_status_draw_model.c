#include "m2c/m2c_prelude.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gx_ids.h"
#include "game/proto/menu_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"

// draws the model in the unit window in the middle of the flat layer. the depth is compared after the texture, so the holes in
// its pictures stay open
void UnitStatusDrawModel(void *MODEL) {
  GXCacheZCompLoc(0);
  GXCacheAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
  ActorDrawNow((sptr)MODEL);
  GXCacheZCompLoc(1);
  GXCacheAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_800865BC(void *ARGUMENT) {
  UnitStatusDrawModel(ARGUMENT);
}
#endif
