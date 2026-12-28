#include "m2c/m2c_prelude.h"
#include "game/proto/model_functions.h"

// how psq_l and psq_st turn the positions and normals of a skin into floats and back, for loading and storing alike
#ifdef __MWERKS__
asm void SkinSetVertexFormat(register u32 FORMAT) {
  nofralloc
  slwi r4, FORMAT, 16
  add r4, r4, FORMAT
  mtspr GQR6, r4
  blr
}
#else
void SkinSetVertexFormat(u32 FORMAT) {
  port_gqr[6] = (FORMAT << 16) + FORMAT;
}
#endif
