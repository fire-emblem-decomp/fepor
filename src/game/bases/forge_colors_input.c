#include "m2c/m2c_prelude.h"
#include "game/event/event_pad.h"
#include "game/system/pad_record.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/proto/sound_manager.h"

#ifdef __MWERKS__
extern u8 lbl_80285880[];
#define CURSOR_SOUND_1 (lbl_80285880 + 0x39)
#define CURSOR_SOUND_2 (lbl_80285880 + 0x55)
#else
#define CURSOR_SOUND_1 "SFX_SYS_CURSOR_WINDOW_MOVE1"
#define CURSOR_SOUND_2 "SFX_SYS_CURSOR_WINDOW_MOVE2"
#endif
#pragma cplusplus on
#include "game/bases/forge_color_window.h"

// the input of the window for the colour. at both ends of the bar a new press goes round to the other end, a held one stops. down
// leads to the button below the colour
extern "C" void ForgeColorsInput(V802A16C4 *WINDOW) {
  s16 OLD_ROW;
  s16 OLD_COLOR;
  s16 ROW;
  s32 REPEATED;
  s32 HELD;
  s32 PRESSED;

  if (event_has_input() == 0) {
    OLD_ROW = WINDOW->ROW;
    HELD = PLAYER_PAD->held;
    REPEATED = PLAYER_PAD->trig;
    OLD_COLOR = WINDOW->COLOR;
    PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
    switch (OLD_ROW) {
    case FORGE_COLOR_PALETTE:
      if (PRESSED & PAD_ANY_DOWN) {
        ROW = FORGE_COLOR_END;
        if (OLD_COLOR < FORGE_COLOR_COUNT / 2) {
          ROW = FORGE_COLOR_NONE;
        }
        WINDOW->ROW = ROW;
      } else if (REPEATED & PAD_ANY_LEFT) {
        if ((OLD_COLOR == 0) && (REPEATED == PRESSED)) {
          WINDOW->COLOR = FORGE_COLOR_COUNT - 1;
        } else if (OLD_COLOR > 0) {
          WINDOW->COLOR--;
        }
      } else if (REPEATED & PAD_ANY_RIGHT) {
        if ((OLD_COLOR == FORGE_COLOR_COUNT - 1) && (REPEATED == PRESSED)) {
          WINDOW->COLOR = 0;
        } else if (OLD_COLOR < FORGE_COLOR_COUNT - 1) {
          WINDOW->COLOR++;
        }
      }
      break;
    case FORGE_COLOR_NONE:
      if (PRESSED & PAD_ANY_RIGHT) {
        WINDOW->ROW = FORGE_COLOR_END;
      } else if (PRESSED & PAD_ANY_UP) {
        WINDOW->ROW = FORGE_COLOR_PALETTE;
        if (WINDOW->COLOR < 0) {
          WINDOW->COLOR = 0;
        }
      }
      break;
    case FORGE_COLOR_END:
      if (PRESSED & PAD_ANY_LEFT) {
        WINDOW->ROW = FORGE_COLOR_NONE;
      } else if (PRESSED & PAD_ANY_UP) {
        WINDOW->ROW = FORGE_COLOR_PALETTE;
        if (WINDOW->COLOR < 0) {
          WINDOW->COLOR = 0;
        }
      }
      break;
    }
    if (OLD_ROW != WINDOW->ROW) {
      SFXPlay((char *)CURSOR_SOUND_1, 100);
    }
    if (OLD_COLOR != WINDOW->COLOR) {
      SFXPlay((char *)CURSOR_SOUND_2, 100);
    }
  }
}
