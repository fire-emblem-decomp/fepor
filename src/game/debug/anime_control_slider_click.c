#include "m2c/m2c_prelude.h"
#include "game/proto/actor_widget.h"
#include "game/proto/debug_functions.h"
#include "game/debug/anime_control_window.h"

// a click on the slider of the motion preview stops the motion
s32 AnimeControlSliderClick(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    void *ACTOR;

    ACTOR = ANIME_CONTROL->ACTOR;
    if (ACTOR != NULL) {
        ActorWidgetStop(ACTOR);
    }
    return 0;
}
