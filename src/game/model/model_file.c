#include "m2c/m2c_prelude.h"
#include "game/proto/model_file.h"
#include "game/proto/system_functions.h"
#include "game/proto/file_cache.h"

#include "game/model/model_record.h"
#include "game/system/cache_flags.h"

// the colours of all materials a quarter brighter than the file has them
static inline void brighten(Model8006CFD0 *MODEL) {
  s32 OFFSET;
  s32 i;
  Mat80068CB4 *MATERIAL;
  s32 RED;
  s32 GREEN;
  s32 BLUE;
  i = 0; OFFSET = 0;
  for (; i < MODEL->nmats; i++) {
    MATERIAL = (Mat80068CB4 *)((u8 *)PORT_PTR(Mat80068CB4, MODEL->mats) + OFFSET);
    RED = (1.25f) * MATERIAL->COLOR.r;
    GREEN = (1.25f) * MATERIAL->COLOR.g;
    BLUE = (1.25f) * MATERIAL->COLOR.b;
    if (RED > 255) RED = 255;
    if (GREEN > 255) GREEN = 255;
    if (BLUE > 255) BLUE = 255;
    MATERIAL->COLOR.r = RED;
    MATERIAL->COLOR.g = GREEN;
    MATERIAL->COLOR.b = BLUE;
    OFFSET += sizeof(Mat80068CB4);
  }
}

// loads a .gs model file, with flags for the cache (CacheFlags). one that is still in the cache is ready already
void *ModelLoadWithFlags(sptr PATH, s32 LOAD) {
  u8 IS_NEW;
  Model8006CFD0 *MODEL;
  s32 *SKIN;

  IS_NEW = 1;
  if (CacheGetFlags((char *)PATH) & CACHE_UNPACKED) {
    IS_NEW = 0;
  }
  MODEL = ModuleLoadWithFlags((char *)PATH, LOAD);
  if (IS_NEW) {
#ifdef __MWERKS__
    // the skin header's first two words are offsets from it until the first load
    SKIN = (s32 *)MODEL->skin;
    if (SKIN != NULL) {
      SKIN[0] += (s32)SKIN;
      SKIN[1] += (s32)SKIN;
    }
#else
    // the mwcc body's view of the skin offsets, unused here
    (void)SKIN;
    port_fix_Model8006CFD0(MODEL);
#endif
    brighten(MODEL);
  }
  return MODEL;
}

static inline void brighten_2(Model8006CFD0 *MODEL) {
  s32 i;
  Mat80068CB4 *MATERIAL;
  s32 RED, GREEN, BLUE;
  for (i = 0; i < MODEL->nmats; i++) {
    MATERIAL = &PORT_PTR(Mat80068CB4, MODEL->mats)[i];
    RED = (1.25f) * MATERIAL->COLOR.r;
    GREEN = (1.25f) * MATERIAL->COLOR.g;
    BLUE = (1.25f) * MATERIAL->COLOR.b;
    if (RED > 255) RED = 255;
    if (GREEN > 255) GREEN = 255;
    if (BLUE > 255) BLUE = 255;
    MATERIAL->COLOR.r = RED;
    MATERIAL->COLOR.g = GREEN;
    MATERIAL->COLOR.b = BLUE;
  }
}

// loads a .gs model file
void *ModelLoad(void *PATH) {
  u8 IS_NEW;
  Model8006CFD0 *MODEL;
  u32 *SKIN;

  IS_NEW = 1;
  if (CacheGetFlags(PATH) & CACHE_UNPACKED) {
    IS_NEW = 0;
  }
  MODEL = ModuleLoadWithFlags(PATH, 0);
  if (IS_NEW) {
#ifdef __MWERKS__
    // the skin header's first two words are offsets from it until the first load
    SKIN = (u32 *)MODEL->skin;
    if (SKIN != NULL) {
      SKIN[0] += (u32)SKIN;
      SKIN[1] += (u32)SKIN;
    }
#else
    // the mwcc body's view of the skin offsets, unused here
    (void)SKIN;
    port_fix_Model8006CFD0(MODEL);
#endif
    brighten_2(MODEL);
  }
  return MODEL;
}
