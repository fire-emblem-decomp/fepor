#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#include "game/proto/battle_preview.h"
#include "game/debug/anime_control_window.h"
#include "game/debug/anime_window.h"

#include "game/widget/list_box_record.h"

// "ok" in the list of animations: plays the chosen one once
s32 AnimeWinOk(struct Win800E4ED4 *WINDOW, s32 X, s32 Y) {
  PreviewPlayMotion(ListBoxGetSelectedText(ANIME_WIN->LIST), 0);
  ToolWinShow(ANIME_CONTROL);
  return 0;
}
