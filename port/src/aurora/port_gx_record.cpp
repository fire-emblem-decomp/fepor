// aurora's gx library keeps the registers it writes, because most of them hold the fields of several calls. GXEndDisplayList puts
// that record back to what it was at GXBeginDisplayList (__gx->dlSaveContext), which is right for a list that is only built, such as
// the grid of the map. the frames that port_interp.cpp records are played at once, and the game goes on from their last state. with the
// old record the next call writes old fields along with its own: the pond of a battle left its texture coordinate in a stage of the
// map, and no shader can be made of a coordinate that nothing sets. GXSetMisc(GX_MT_DL_SAVE_CONTEXT) is the call for this, but
// aurora leaves it empty
#include "lib/dolphin/gx/__gx.h"

#include "game/port_gx_record.h"

namespace {
__GXData_struct BEFORE;
}

extern "C" {

void fepor_gx_record_begin(void *LIST, unsigned int SIZE) {
  BEFORE = *__gx;
  __gx->dlSaveContext = 0;
  GXBeginDisplayList(LIST, SIZE);
}

unsigned int fepor_gx_record_end(void) {
  // the game may have called GXInit meanwhile, which turns it on again
  __gx->dlSaveContext = 0;
  const unsigned int LENGTH = GXEndDisplayList();
  __gx->dlSaveContext = BEFORE.dlSaveContext;
  return LENGTH;
}

void fepor_gx_record_drop(void) { *__gx = BEFORE; }

} // extern "C"
