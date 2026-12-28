#include "m2c/m2c_prelude.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/system/pad_record.h"
#include "game/proto/layout.h"

// how far left and right go in an open list
#define PAGE_ROWS 10

#ifdef __MWERKS__
#include "game/widget/drop_box_record.h"

void ChildWindowUpdate(void *WIDGET);

// the pad moves through the names while the list is open, and the list scrolls along
void DropBoxTick(Widget8011DB70 *LIST) {
  void *LAYOUT;
  s32 KEYS;

  ChildWindowUpdate(LIST);
  LAYOUT = LIST->BASE.RES;
  KEYS = PLAYER_PAD->trig;
  if (LIST->OPEN != 0) {
    if (KEYS & PAD_KEY_UP) {
      LIST->SELECTED -= 1;
    } else if (KEYS & PAD_KEY_DOWN) {
      LIST->SELECTED += 1;
    } else if (KEYS & PAD_KEY_LEFT) {
      LIST->SELECTED -= PAGE_ROWS;
    } else if (KEYS & PAD_KEY_RIGHT) {
      LIST->SELECTED += PAGE_ROWS;
    }
    if (LIST->SELECTED < 0) {
      LIST->SELECTED = 0;
    }
    if (LIST->SELECTED >= LIST->NAMES.size) {
      LIST->SELECTED = LIST->NAMES.size - 1;
    }
    if (LIST->SELECTED >= LIST->FIRST + LIST->ROWS) {
      LIST->FIRST = LIST->SELECTED - LIST->ROWS + 1;
    } else if (LIST->SELECTED < LIST->FIRST) {
      LIST->FIRST = LIST->SELECTED;
    }
    LayoutUsePad(LAYOUT);
  }
}

#else
#pragma cplusplus on
#include "game/widget/drop_box_record.h"
#include "game/widget/res_iface.h"

void Widget8011DB70::v0() {
  Win800E4ED4::v0();
  if (!OPEN || NAMES.SIZE == 0 || PLAYER_PAD == NULL) return;
  const u32 KEYS = PLAYER_PAD->trig;
  if (KEYS & PAD_KEY_UP) --SELECTED;
  else if (KEYS & PAD_KEY_DOWN) ++SELECTED;
  else if (KEYS & PAD_KEY_LEFT) SELECTED -= PAGE_ROWS;
  else if (KEYS & PAD_KEY_RIGHT) SELECTED += PAGE_ROWS;
  if (SELECTED < 0) SELECTED = 0;
  if ((u32)SELECTED >= NAMES.SIZE) SELECTED = (s32)NAMES.SIZE - 1;
  if (SELECTED >= FIRST + ROWS) FIRST = SELECTED - ROWS + 1;
  else if (SELECTED < FIRST) FIRST = SELECTED;
  if (RES != NULL) LayoutUsePad(RES);
}

PORT_C_ENTRY void DropBoxTick(Widget8011DB70 *LIST) {
  LIST->Widget8011DB70::v0();
}
#endif
