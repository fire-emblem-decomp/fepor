#include "m2c/m2c_prelude.h"
#include "game/proto/model_get_last_frame.h"
#include "game/widget/model_widget.h"
#include "game/model/anim_file.h"
#ifdef __MWERKS__
WidgetMotionPair *MotionTreeFind(WidgetModelTree *MOTIONS, const StrRaw *NAME);
#endif

// the last frame of a motion of a model, 0 when the model doesn't have it
s32 ModelGetLastFrame(void *MODEL, const StrRaw *NAME) {
  Anim8006387C *MOTION;
#ifdef __MWERKS__
  MOTION = MotionTreeFind(&((Widget800DE674 *)MODEL)->MOTIONS, NAME)->MOTION;
#else
  MOTION = ModelGetMotion((Widget800DE674 *)MODEL, NAME);
#endif
  if (MOTION != NULL) {
    return MOTION->LAST_FRAME;
  }
  return 0;
}
