#include "m2c/m2c_prelude.h"
#include "game/widget/scene_widget_record.h"

// how many ticks the move of a widget in the scene still takes
s32 SceneWidgetGetMoveTicks(void *OBJECT) {
  return ((const SceneWidget800DC430 *)OBJECT)->MOVE_TICKS;
}
