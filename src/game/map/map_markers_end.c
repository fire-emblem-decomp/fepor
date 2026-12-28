#include "m2c/m2c_prelude.h"
#include "game/map/order_marks.h"
#include "game/proto/map_functions.h"
#include "game/proto/proc.h"

// ends the two marking effects of the map
void MapMarkersEnd(void) {
  if (OrderMarkPlayer != NULL) {
    ProcEnd((Proc802B0BB8 *)OrderMarkPlayer);
    OrderMarkPlayer = NULL;
  }
  if (OrderMarkBrother != NULL) {
    ProcEnd((Proc802B0BB8 *)OrderMarkBrother);
    OrderMarkBrother = NULL;
  }
}
