#include "m2c/m2c_prelude.h"
#include "game/save/stream_record.h"
#include "game/save/stream_name.h"
#include "game/save/open_file.h"
#include "game/proto/debug_functions.h"
#include "game/proto/arena.h"
#include "game/proto/stream_write.h"

// writing to a stream of bytes, big endian (the reading is in stream_check_tag.c and the files after it). a suspended game is written and
// read this way

#ifdef PORT_GAME_SDK
PORT_C_BEGIN
void *memset(void *DESTINATION, int VALUE, PORT_SIZE_T SIZE);
void *memcpy(void *DESTINATION, const void *SOURCE, PORT_SIZE_T SIZE);
char *strcpy(char *DESTINATION, const char *SOURCE);
PORT_C_END
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the order of the strings in the original. the function itself is stripped
static void tu_pool_lbl_80282118(const char **P) {
  P[0] = "wb";
  P[1] = "";
  P[2] = "rb";
}
#pragma push
#pragma force_active on

// saves the stream as a file. the calls for files, fopen, fwrite and the like, do nothing in this version (DevFileSeek to DevFileOpen)
#pragma push
#pragma cplusplus on
extern "C" {
#ifdef __MWERKS__
struct FileStream {
  void *BEGIN;
  u8 PAD4[0xC];
  virtual void v0();
  virtual void *SIZE();
};

void StreamSave(FileStream *STREAM, void *NAME) {
  void *FILE = DevFileOpen(NAME, "wb");
  DevFileWrite(STREAM->BEGIN, 1, STREAM->SIZE(), FILE);
  DevFileClose(FILE);
}
#else
void StreamSave(Stream8028E1BC *STREAM, const char *NAME) {
  if (STREAM->BEGIN != NULL) {
    char MODE[] = "wb";
    void *FILE = DevFileOpen((void *)NAME, MODE);
    if (FILE != NULL) {
      DevFileWrite(STREAM->BEGIN, 1, (void *)(sptr)STREAM->VT->SIZE(STREAM), FILE);
      DevFileClose(FILE);
    }
  }
}
#endif
}
#pragma pop

// a tag of four letters
#ifdef __MWERKS__
void StreamPutTag(Stream8017C2A4 *STREAM, u8 *TAG) {
#else
PORT_C_ENTRY void StreamPutTag(Stream8017C2A4 *STREAM, const char *TAG) {
#endif
  // rule: bytes copy four consecutive stream bytes
  *STREAM->CUR++ = *TAG;
  *STREAM->CUR++ = *(TAG + 1);
  *STREAM->CUR++ = *(TAG + 2);
  *STREAM->CUR++ = *(TAG + 3);
}

// COUNT times the same byte
void StreamFill(void *STREAM, s32 COUNT, s32 VALUE) {
  Stream8028E1BC *OUT = (Stream8028E1BC *)STREAM;
  memset(OUT->CUR, (u8)VALUE, COUNT);
  OUT->CUR += COUNT;
}

void StreamPutBytes(void *STREAM, s32 COUNT, void *SOURCE) {
  Stream8028E1BC *OUT = (Stream8028E1BC *)STREAM;
  memcpy(OUT->CUR, SOURCE, COUNT);
  OUT->CUR += COUNT;
}

// a text that gets SIZE bytes, however long it is
void StreamPutText(void *STREAM, s32 SIZE, void *TEXT) {
  Stream8028E1BC *OUT = (Stream8028E1BC *)STREAM;
  strcpy((char *)OUT->CUR, (const char *)TEXT);
  OUT->CUR += SIZE;
}

void StreamPutU64(void *STREAM, u64 VALUE) {
  Stream8028E1BC *OUT = (Stream8028E1BC *)STREAM;
  *OUT->CUR++ = VALUE >> 56;
  *OUT->CUR++ = VALUE >> 48;
  *OUT->CUR++ = VALUE >> 40;
  *OUT->CUR++ = VALUE >> 32;
  *OUT->CUR++ = VALUE >> 24;
  *OUT->CUR++ = VALUE >> 16;
  *OUT->CUR++ = VALUE >> 8;
  *OUT->CUR++ = VALUE;
}

void StreamPutU32(Stream8017C2A4 *STREAM, u32 VALUE) {
  *STREAM->CUR++ = VALUE >> 24;
  *STREAM->CUR++ = VALUE >> 16;
  *STREAM->CUR++ = VALUE >> 8;
  *STREAM->CUR++ = VALUE;
}

void StreamPutU16(void *STREAM, u16 VALUE) {
  Stream8028E1BC *OUT = (Stream8028E1BC *)STREAM;
  *OUT->CUR++ = VALUE >> 8;
  *OUT->CUR++ = VALUE;
}

void StreamPutU8(void *STREAM, u8 VALUE) {
  Stream8028E1BC *OUT = (Stream8028E1BC *)STREAM;
  *OUT->CUR++ = VALUE;
}

// opens a stream on a file that it reads into memory
#ifdef __MWERKS__
s32 StreamOpenFile(Rec8017C044 *STREAM, const char *NAME) {
  void *FILE;
  s32 SIZE;

  FILE = DevFileOpen((void *)NAME, "rb");
  if (FILE == NULL) {
    return 0;
  }
  SIZE = DevFileSeek(FILE, 0, 2);
  DevFileSeek(FILE, 0, 0);
  STREAM->BUF = ArenaAlloc(SIZE, "", 0);
  STREAM->LOADED = 1;
  DevFileRead(STREAM->BUF, 1, SIZE, FILE);
  DevFileClose(FILE);
  return SIZE;
}
#else
PORT_C_ENTRY s32 StreamOpenFile(Stream8028E1BC *STREAM, const char *NAME) {
  char MODE[] = "rb";
  void *FILE = DevFileOpen((void *)NAME, MODE);
  if (FILE == NULL) {
    return 0;
  }
  s32 SIZE = DevFileSeek(FILE, 0, 2);
  DevFileSeek(FILE, 0, 0);
  char LABEL[] = "";
  void *BUFFER = SIZE > 0 ? ArenaAlloc(SIZE, LABEL, 0) : NULL;
  if (BUFFER == NULL) {
    DevFileClose(FILE);
    return 0;
  }
  DevFileRead(BUFFER, 1, SIZE, FILE);
  DevFileClose(FILE);
  port_open_memory_stream(STREAM, BUFFER);
  STREAM->SIZE = SIZE;
  STREAM->OWNED = 1;
  return SIZE;
}
#endif
#pragma pop
