#include "m2c/m2c_prelude.h"
#include "game/save/message_box.h"
#include "game/proto/save_functions.h"

// the box draws the chosen answer in another colour and explains it
void MessageBoxSetAnswer(MessageBox *BOX, s32 ANSWER) {
  BOX->ANSWER = ANSWER;
}
