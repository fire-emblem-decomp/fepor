#include "m2c/m2c_prelude.h"
#include "game/proto/console_init.h"
#include "game/proto/arena.h"
#include "game/debug/console_record.h"
#pragma force_active off

/* tu file ConsoleInit */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on

#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif

static void ConsoleInit_pad(void) {
  strcpy(0, "%f  %f  %f  %f\012");
  strcpy(0, "%f  %f  %f\012");
}

static inline void set_rows(Con803753A0 *CONSOLE) {
  s32 i;
  for (i = 0; i < CONSOLE->LINES; i++) {
    CONSOLE->ROWS[i] = CONSOLE->ROWS[0] + CONSOLE->COLUMNS * i;
    CONSOLE->ROWS[i][0] = 0;
  }
}

#pragma force_active on
// makes the debug console with so many letters in a line and so many lines, 52 and 512 for 0. it starts hidden
void ConsoleInit(s32 COLUMNS, s32 LINES) {
  Con803753A0 *CONSOLE;
  s32 POINTERS;
  if (COLUMNS == 0) {
    COLUMNS = 52;
  }
  if (LINES == 0) {
    LINES = 512;
  }
  CONSOLE = ArenaAlloc(sizeof(*CONSOLE), "", 0);
  lbl_803753A0 = CONSOLE;
  CONSOLE->COLUMNS = (COLUMNS + 8) & 0xFC;
  CONSOLE->LINES = LINES;
  CONSOLE->f34 = 8;
  CONSOLE->f36 = 0;
  CONSOLE->SCROLLED = 0;
  CONSOLE->f17 = 0;
  CONSOLE->HIDDEN = 1;
  CONSOLE->f3C = 0;
  // the pointers to the lines and behind them the lines
  POINTERS = CONSOLE->LINES * sizeof(*CONSOLE->ROWS);
  CONSOLE->ROWS = ArenaAlloc(POINTERS + CONSOLE->COLUMNS * CONSOLE->LINES, "", 0);
  CONSOLE->ROWS[0] = (u8 *)CONSOLE->ROWS + POINTERS;
  set_rows(CONSOLE);
  lbl_803753A0->X = 0;
  lbl_803753A0->Y = 0x10;
  lbl_803753A0->WIDTH = 0x260;
  lbl_803753A0->HEIGHT = 0x1A0;
  lbl_803753A0->LINE_HEIGHT = 0x10;
  if (lbl_803753A0->X + lbl_803753A0->WIDTH > 640) {
    lbl_803753A0->WIDTH = 639 - lbl_803753A0->X;
  }
  lbl_803753A0->LINES_SHOWN = 0x1A;
  CONSOLE->BASELINE = CONSOLE->HEIGHT - 0x41;
}
#pragma pop
