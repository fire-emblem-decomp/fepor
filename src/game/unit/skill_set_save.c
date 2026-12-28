#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/proto/stream_write.h"
#include "game/save/save_wire.h"

// writes a skill set, or another 128 bits, to a save
void SkillSetSave(u32 *BITS, void *SAVE) {
  save_put_u32s(SAVE, BITS, 4);
}
