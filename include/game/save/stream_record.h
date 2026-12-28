// the stream object of stream_classes.h as a plain C struct with the vtable pointer stored by hand at the end.
// the files that open a stream through the constructor and destructor stores themselves use this view
#ifndef GAME_STREAM_RECORD_H
#define GAME_STREAM_RECORD_H

#ifdef __MWERKS__
PORT_C_BEGIN
extern u8 __vt__9V8028E1BC[];
extern u8 __vt__9V8028E1D0[];
extern u8 __vt__9V8028EBB8[];
PORT_C_END

#define STREAM_BASE_VTABLE __vt__9V8028E1BC
#define STREAM_MEMORY_VTABLE __vt__9V8028E1D0
#define STREAM_8028EBB8_VTABLE __vt__9V8028EBB8
#else
typedef struct PortStreamVTable PortStreamVTable;
#endif

typedef struct Stream8028E1BC {
  void *BEGIN;
  u8 *CUR;
  s32 SIZE;
  u8 OWNED;
#ifdef __MWERKS__
  void *VT;
#else
  const PortStreamVTable *VT;
#endif
} Stream8028E1BC;

PORT_LAYOUT(Stream8028E1BCLayout, sizeof(Stream8028E1BC) == 0x14 &&
  PORT_OFFSET(Stream8028E1BC, BEGIN) == 0 && PORT_OFFSET(Stream8028E1BC, CUR) == 4 &&
  PORT_OFFSET(Stream8028E1BC, SIZE) == 8 && PORT_OFFSET(Stream8028E1BC, OWNED) == 0xC && PORT_OFFSET(Stream8028E1BC, VT) == 0x10)

PORT_C_BEGIN
Stream8028E1BC *StreamDestroy(Stream8028E1BC *STREAM, s16 FLAGS);
Stream8028E1BC *OutputStreamDestroy(Stream8028E1BC *STREAM, s16 FLAGS);
s32 OutputStreamGetSize(const Stream8028E1BC *STREAM);
PORT_C_END

#ifndef __MWERKS__
struct PortStreamVTable {
  void *RESERVED[2];
  void *(*BEGIN)(const Stream8028E1BC *);
  s32 (*SIZE)(const Stream8028E1BC *);
  Stream8028E1BC *(*DESTROY)(Stream8028E1BC *, s16);
};

typedef struct PortMemoryStreamVTable {
  PortStreamVTable TABLE;
  void *RESERVED;
} PortMemoryStreamVTable;

#define STREAM_BASE_VTABLE (&PORT_STREAM_BASE_VTABLE)
#define STREAM_MEMORY_VTABLE (&PORT_STREAM_MEMORY_VTABLE.TABLE)
#define STREAM_8028EBB8_VTABLE (&PORT_STREAM_8028EBB8_VTABLE)

PORT_C_BEGIN
extern const PortStreamVTable PORT_STREAM_BASE_VTABLE;
extern const PortMemoryStreamVTable PORT_STREAM_MEMORY_VTABLE;
extern const PortStreamVTable PORT_STREAM_8028EBB8_VTABLE;
Stream8028E1BC *port_open_memory_stream(Stream8028E1BC *STREAM, void *BUFFER);
Stream8028E1BC *__ct__9V8028E1D0FPCc(Stream8028E1BC *STREAM, const char *DATA);
Stream8028E1BC *port_destroy_memory_stream(Stream8028E1BC *STREAM, s16 FLAGS);
PORT_C_END

static inline u8 port_stream_read_byte(Stream8028E1BC *STREAM) {
  u8 *CURSOR = (u8 *)STREAM->CUR;
  STREAM->CUR = CURSOR + 1;
  return *CURSOR;
}

static inline void port_stream_write_byte(Stream8028E1BC *STREAM, u8 VALUE) {
  u8 *CURSOR = (u8 *)STREAM->CUR;
  *CURSOR = VALUE;
  STREAM->CUR = CURSOR + 1;
}
#endif

#endif
