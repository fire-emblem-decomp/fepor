#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/actor_widget.h"
#include "game/debug/anime_control_window.h"

// the play button: the motion goes on
s32 AnimeControlPlay(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  if (ANIME_CONTROL->ACTOR != NULL) {
    ActorWidgetResume(ANIME_CONTROL->ACTOR, 1);
  }
  return 0;
}
