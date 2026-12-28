#ifndef GAME_DEBUG_SYMBOLS_H
#define GAME_DEBUG_SYMBOLS_H

// the names of the functions by address, for the stack trace of a game that stops (DebugStopWithTrace)
typedef struct {
  u32 addr;
  char *name;
} DebugSymbol802FA878;
typedef struct {
  u32 count;
  DebugSymbol802FA878 *syms;
  u8 pad8[8];
} DebugSymtab802FA878;

PORT_C_BEGIN
extern DebugSymtab802FA878 DebugSymbols;
PORT_C_END
#endif
