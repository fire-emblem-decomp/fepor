#include "m2c/m2c_prelude.h"
#include "game/proto/actor_widget.h"
#include "game/proto/debug_functions.h"
#include "game/debug/anime_control_window.h"

// the stop button
s32 AnimeControlStop(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    void *ACTOR;

    ACTOR = ANIME_CONTROL->ACTOR;
    if (ACTOR != NULL) {
        ActorWidgetStop(ACTOR);
    }
    return 0;
}
