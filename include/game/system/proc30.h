// process objects that carry a pointer to their working data at 0x30, seen up to that pointer.
// each file defines its own Data (the pointee differs per process) as a tagged struct
#ifndef GAME_PROC30_H
#define GAME_PROC30_H
struct Data;

typedef struct ProcData {
  u8 pad[0x30];
  struct Data *data;
} ProcData;
#endif
