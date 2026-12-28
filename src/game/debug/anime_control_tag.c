#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/actor_widget.h"
#include "game/debug/anime_control_window.h"
#include "game/debug/tag_window.h"

// the tag button of the motion preview: stops the motion and opens the window for a tag
s32 AnimeControlTag(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
    void *ACTOR;

    ACTOR = ANIME_CONTROL->ACTOR;
    if (ACTOR != NULL) {
        ActorWidgetStop(ACTOR);
    }
    ToolWinShow(lbl_80375BC0);
    return 0;
}
