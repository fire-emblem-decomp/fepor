#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/menu.h"
#include "game/proto/menu_functions.h"
#ifdef __MWERKS__
extern u8 lbl_8031C67C[];
#else
#pragma cplusplus on
#include "game/menu/item_menu_class_functions.h"
#endif

// asks whether to suspend the game
void SuspendQuestionOpen(Proc802B0BB8 *PARENT, void *ACTION) {
  MenuOpen(&lbl_8031C67C, PARENT, 0);
}
