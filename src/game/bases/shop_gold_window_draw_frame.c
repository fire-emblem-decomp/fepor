#include "m2c/m2c_prelude.h"
#include "game/proto/bases_draw.h"
#pragma cplusplus on
#include "game/menu/ui_constructors.h"

extern "C" {

void ShopGoldWindowDrawFrame(V802A031C *WINDOW, BasesListProc *OWNER) {
  WINDOW->V2(OWNER);
  PricePlateDraw(0, 0, 0x10);
}

}
