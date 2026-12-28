#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/save_functions.h"
#include "game/save/save_wire.h"

// reads a skill set, or another 128 bits, from a save
void SkillSetLoad(u32 *BITS, void *SAVE) {
  save_get_u32s(SAVE, BITS, 4);
}
