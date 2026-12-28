#include "m2c/m2c_prelude.h"
#ifndef __MWERKS__
#pragma cplusplus on
#endif
#include "game/system/pad_record.h"
#include "game/proto/widget_functions.h"
#include "game/debug/tool_window_menu.h"
PORT_C_ENTRY void ChildWindowEndPress(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);
#pragma use_lmw_stmw on

PORT_C_ENTRY void ChildWindowBeginPress(struct Win800E4ED4 *WINDOW, s32 X, s32 Y);

// the pad in a window of the battle preview: the cross moves through the grid of buttons, a presses the one it is on, b and start
// press the two the window has chosen for them
PORT_C_ENTRY void ToolWinInput(Menu800D7AA0 *WINDOW, u32 HELD, u32 PRESSED, u32 REPEAT) {
  s32 STEP_X;
  s32 STEP_Y;

  STEP_Y = 0;
  STEP_X = 0;

  // no step while a is down
  if (!(HELD & PAD_KEY_A)) {
    if (REPEAT & PAD_KEY_LEFT) {
      STEP_X = -1;
    } else if (REPEAT & PAD_KEY_RIGHT) {
      STEP_X = 1;
    } else if (REPEAT & PAD_KEY_UP) {
      STEP_Y = -1;
    } else if (REPEAT & PAD_KEY_DOWN) {
      STEP_Y = 1;
    }
  }
  if (STEP_X != 0 || STEP_Y != 0) {
    if (WINDOW->FOCUS != NULL) {
      ChildWindowLoseFocus(WINDOW->FOCUS);
    }
    // a window without buttons
    if (WINDOW->BUTTONS[0][0] == NULL) {
      WINDOW->FOCUS = NULL;
    } else {
      WINDOW->COLUMN += STEP_X;
      if (WINDOW->COLUMN < 0) {
        WINDOW->COLUMN = TOOL_GRID_SIZE - 1;
      }
      if (WINDOW->COLUMN >= TOOL_GRID_SIZE) {
        WINDOW->COLUMN = 0;
      }
      WINDOW->ROW += STEP_Y;
      if (WINDOW->ROW < 0) {
        WINDOW->ROW = TOOL_GRID_SIZE - 1;
      }
      if (WINDOW->ROW >= TOOL_GRID_SIZE) {
        WINDOW->ROW = 0;
      }
      if (STEP_X != 0) {
        while (WINDOW->BUTTONS[WINDOW->ROW][WINDOW->COLUMN] == NULL) {
          WINDOW->COLUMN += STEP_X;
          if (WINDOW->COLUMN >= TOOL_GRID_SIZE) {
            WINDOW->COLUMN = 0;
          }
        }
      } else {
        // a shorter row: its last button, or the next row when it is empty
        while (WINDOW->BUTTONS[WINDOW->ROW][WINDOW->COLUMN] == NULL) {
          if (WINDOW->COLUMN) {
            WINDOW->COLUMN--;
          } else {
            WINDOW->ROW += STEP_Y;
            if (WINDOW->ROW < 0) {
              WINDOW->ROW = TOOL_GRID_SIZE - 1;
            }
            if (WINDOW->ROW >= TOOL_GRID_SIZE) {
              WINDOW->ROW = 0;
            }
          }
        }
      }
      WINDOW->FOCUS = WINDOW->BUTTONS[WINDOW->ROW][WINDOW->COLUMN];
      ChildWindowTakeFocus(WINDOW->FOCUS);
    }
  }
  if (PRESSED & PAD_KEY_A) {
    if (WINDOW->FOCUS != NULL) {
      ChildWindowBeginPress(WINDOW->FOCUS, 0, 0);
    }
    WINDOW->A_HELD = 1;
  }
  if (HELD == 0) {
    if (WINDOW->A_HELD && WINDOW->FOCUS != NULL) {
      ChildWindowEndPress(WINDOW->FOCUS, 0, 0);
    }
    WINDOW->A_HELD = 0;
  }
  if ((PRESSED & PAD_KEY_B) && WINDOW->B_BUTTON != NULL) {
    ChildWindowEndPress(WINDOW->B_BUTTON, 0, 0);
  }
  if ((PRESSED & PAD_KEY_START) && WINDOW->START_BUTTON != NULL) {
    ChildWindowEndPress(WINDOW->START_BUTTON, 0, 0);
  }
}
