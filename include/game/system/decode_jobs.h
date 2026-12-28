#ifndef GAME_DECODE_JOBS_H
#define GAME_DECODE_JOBS_H

// the queue of data to unpack: DecodeRequest puts a job in at the write index and the thread of DecodeThread takes it from the read
// index, unpacks it and calls DONE. nothing checks whether the queue is full
#define DECODE_JOBS 32

typedef void (*DecodeJobCallback)(void *CONTEXT, char *PACKED, char *UNPACKED);

typedef struct Job802AF6A0 {
  char *PACKED;
  char *UNPACKED;
  DecodeJobCallback DONE;
  void *CONTEXT;
} Job802AF6A0;

PORT_LAYOUT(DecodeJobNativeLayout, sizeof(Job802AF6A0) == 0x10 &&
  PORT_OFFSET(Job802AF6A0, CONTEXT) == 0xC)
#ifdef PORT_AURORA
PORT_DISC_CHECK(sizeof(Job802AF6A0) == 3 * sizeof(void *) + sizeof(DecodeJobCallback))
#endif

extern Job802AF6A0 lbl_802AF6A0[DECODE_JOBS];
// the read index and the write index
extern s8 lbl_803753D0;
extern s8 lbl_803753D1;

#ifdef PORT_GAME_SDK
extern u8 lbl_803753D8[8];
#else
extern OSThreadQueue lbl_803753D8[1];
#endif

#endif
