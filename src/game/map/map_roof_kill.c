#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"

// the kill handler of E_MapRoofProc
void MapRoofKill(void) {
    MapRoofResetHeights();
}
