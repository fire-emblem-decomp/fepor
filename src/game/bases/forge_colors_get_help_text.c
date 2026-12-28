#include "m2c/m2c_prelude.h"
#include "game/bases/forge_color_help.h"
#pragma cplusplus on
#include "game/bases/forge_color_window.h"

// the id of the help for the row of the hand
extern "C" char *ForgeColorsGetHelpText(V802A16C4 *WINDOW) {
  return ForgeColorHelp[WINDOW->ROW];
}
