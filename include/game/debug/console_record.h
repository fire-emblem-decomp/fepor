// the text console of the debug builds at *lbl_803753A0 (0x40 bytes, built by ConsoleInit). ROWS is a table of LINES line
// pointers into one buffer of LINES lines of COLUMNS bytes. f12, f34 and f36 are only set, f17 and f3C are never read
#ifndef GAME_CONSOLE_RECORD_H
#define GAME_CONSOLE_RECORD_H
typedef struct {
  u8 **ROWS;
  s16 COLUMNS;
  s16 LINES;
  // where it stands on the screen and how large it is, in pixels
  s16 X;
  s16 Y;
  s16 WIDTH;
  s16 HEIGHT;
  // the lowest line of the text that shows, in pixels
  s16 BASELINE;
  s16 LINE_HEIGHT;
  s16 LINES_SHOWN;
  // looks back at older lines instead of following the text
  u8 SCROLLED;
  u8 f17;
  // ConsoleInput is c++ and toggles it as a bool, which schedules differently from u8
#ifdef __cplusplus
  bool HIDDEN;
#else
  u8 HIDDEN;
#endif
  u8 pad19[0x2C - 0x19];
  s32 f2C;
  s32 f30;
  s16 f34;
  s16 f36;
  // the line that is written next, and the one looked at
  s16 LAST_LINE;
  s16 LINE_AT;
  s16 f3C;
  u8 pad3E[2];
} Con803753A0;

PORT_C_BEGIN
extern Con803753A0 *lbl_803753A0;
PORT_C_END
#endif
