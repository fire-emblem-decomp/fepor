#include "m2c/m2c_prelude.h"
#include "game/proto/rect.h"
#include "game/proto/map_functions.h"
#include "game/event/talk_state.h"

// behind the fade the map gives way to the picture of the scene
void TalkHideMap(sptr TALK) {
  MapViewHold(TALK);
  TALK_STATE[0] |= TALK_HOLDS_MAP;
  if (TALK_SCENE_BACKGROUND != NULL) {
    RectOpen((sptr)TALK_SCENE_BACKGROUND, (void *)TALK);
  }
}
