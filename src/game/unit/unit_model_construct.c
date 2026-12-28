#include "m2c/m2c_prelude.h"
#include "game/unit/unit_model_data.h"
#include "game/proto/unit_functions.h"

// the constructor of a map model: it walks at the ordinary pace
void UnitModelConstruct(void *arg0) {
  Anim80375494 *MODEL = arg0;
  MODEL->b[MODEL_PACE] = 20;
  MODEL->b[2] = 0;
  MODEL->b[3] = 0;
}
