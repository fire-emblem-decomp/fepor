#include "m2c/m2c_prelude.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/model_functions.h"
#include "game/proto/GCamera.h"
#include "game/model/node_record.h"
#include "game/proto/gx_cache.h"
#include "game/gfx/camera_record.h"
#include "game/gfx/fog_and_lights.h"
#include "game/gx_ids.h"

#ifdef PORT_GAME_SDK
void GXSetAlphaUpdate(u8);
void GXSetColorUpdate(u8);
#endif

#ifndef __MWERKS__
// the battle unit shadow nodes (flags from ActorWidgetAddShadow), counted for the df5 state dump
#define SHADOW_NODE_FLAGS 0x4001E400
#define IS_SHADOW_NODE(FLAGS) (((FLAGS) & SHADOW_NODE_FLAGS) == SHADOW_NODE_FLAGS)
u32 port_shadow_draws;
#endif

// changes the settings of a pass for an actor whose flags ask for something else
void ActorBeginPass(GNode *NODE, s32 PASS) {
  s32 FLAGS;
  s32 DEPTH_MODE;

  FLAGS = NODE->flags;
  if (FLAGS & NODE_CHANGES_CHIP) {
    if (FLAGS & (NODE_ALL_TRANSLUCENT | NODE_TRANSLUCENT)) {
      switch (PASS) {
      case PASS_OPAQUE:
        GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_OR);
        GXCacheZMode(1, GX_LEQUAL, 1);
        /* fallthrough */
      case PASS_CUTOUT:
        GXCacheAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_NEVER, 0);
        break;
      }
    }
    if (FLAGS & NODE_WRITES_ALPHA) {
      GXCacheAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_NEVER, 0);
      GXSetAlphaUpdate(1);
    }
    if (FLAGS & NODE_DEPTH_ONLY) {
#ifndef __MWERKS__
      if (IS_SHADOW_NODE(FLAGS)) ++port_shadow_draws;
#endif
      GXSetColorUpdate(0);
    }
    if (FLAGS & NODE_ADDS_LIGHT) {
      GXCacheBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    }
    if (FLAGS & NODE_NO_MIST) {
      FogApply(FOG_NONE);
    }
    if (FLAGS & NODE_NO_BLEND) {
      GXCacheBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
    }
    DEPTH_MODE = FLAGS & NODE_DEPTH_MODE;
    switch (DEPTH_MODE) {
    case NODE_DEPTH_IGNORED:
      GXCacheZMode(0, GX_ALWAYS, 0);
      break;
    case NODE_DEPTH_BEHIND:
      GXCacheZMode(1, GX_GREATER, 0);
      break;
    case NODE_DEPTH_OTHER:
      GXCacheZMode(1, GX_NEQUAL, 0);
      break;
    case NODE_DEPTH_WRITTEN:
      GXCacheZMode(1, GX_LEQUAL, 1);
      break;
    case NODE_DEPTH_NOT_WRITTEN:
      GXCacheZMode(1, GX_LEQUAL, 0);
      break;
    }
    if (NODE->flags & NODE_HAS_CALLBACK) {
      NODE->RENDER_CALLBACK(NODE, 0);
    }
  }
}
