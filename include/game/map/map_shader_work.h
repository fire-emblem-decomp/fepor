#ifndef GAME_MAP_SHADER_WORK_H
#define GAME_MAP_SHADER_WORK_H

#include "game/model/node_record.h"
#include "game/system/proc_view.h"

// E_MapShader
typedef struct MapShaderWork {
  s32 TICKS;
  f32 FLOW;   // how far the water of a map has flowed
  f32 MIRROR; // how much the water of a battle mirrors, 0 for not at all
  GNode *WATER; // the building that is that water
} MapShaderWork;

PROC_VIEW(MapShaderProc, MapShaderWork)
PORT_LAYOUT(MapShaderWorkLayout,
  PORT_OFFSET(MapShaderProc, W.TICKS) == 0x30 &&
  PORT_OFFSET(MapShaderProc, W.FLOW) == 0x34 &&
  PORT_OFFSET(MapShaderProc, W.MIRROR) == 0x38 &&
  PORT_OFFSET(MapShaderProc, W.WATER) == 0x3c)

#endif
