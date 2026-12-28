#include "m2c/m2c_prelude.h"
#include "game/save/message_box.h"
#include "game/proto/save_functions.h"

void MessageBoxClose(MessageBox *BOX) {
  BOX->STATE = MESSAGE_BOX_CLOSE;
}
