#include "m2c/m2c_prelude.h"
#include "game/proto/sound_functions.h"
#include "game/sound/snd_mgr.h"
#pragma use_lmw_stmw on

#ifdef PORT_GAME_SDK
void ARQPostRequest(void *REQUEST, u32 OWNER, u32 TYPE, u32 PRIORITY, u32 SOURCE, u32 DEST, u32 LENGTH, void (*CALLBACK)(void *));
void DCInvalidateRange(void *, u32);
#define ARQ_TYPE_ARAM_TO_MRAM 1
#define ARQ_PRIORITY_LOW 0
#endif
#ifndef PORT_AURORA
void SndStreamPieceRead(s32 RESULT, u32 FILE_INFO);
#endif
void SndStreamCopied(void *REQUEST);

// reads the next piece of a side into the buffer that doesn't play. the right side lies behind the left one in the file. a piece is a
// whole buffer, but near the end the last ones share what is left, so that none gets too short
static inline void read_left(StreamChannel *STREAM, s32 WHICH, u16 FLAGS) {
  s32 RIGHT_AT;
  s32 READING;
  s32 LENGTH;
  StreamSide *SIDE;
  u32 SIZE;
  s32 READ_AT;
  unsigned int i;

  SIDE = &STREAM->SIDE[WHICH];
  READ_AT = SIDE->READ_AT;
  SIZE = SIDE->SIZE;
  RIGHT_AT = 0;
  if (WHICH != 0) {
    RIGHT_AT = SIZE + (0x20 - (SIZE & 0x1F));
  }
  READING = STREAM_BUFFER_SIZE;
  if (READ_AT + STREAM_BUFFER_SIZE > SIZE) {
    READING = SIZE - READ_AT;
  } else {
    for (i = 2; i < 6; i++) {
      if (READ_AT + i * (unsigned int)STREAM_BUFFER_SIZE > SIZE) {
        READING -= (STREAM_BUFFER_SIZE - (SIZE - (READ_AT + (i - 1) * STREAM_BUFFER_SIZE))) / i;
        READING += 0x20 - (READING & 0x1F);
        break;
      }
    }
  }
  LENGTH = (READING + 0x1F) & ~0x1F;
  if (!(FLAGS & STREAM_IN_ARAM)) {
    READ_AT += RIGHT_AT;
    DiscFileRead(SIDE->FILE, SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, STREAM->DATA_AT + READ_AT, SndStreamPieceRead);
  } else {
    s32 SOURCE;
    READ_AT += RIGHT_AT;
    SOURCE = READ_AT + SOUND_MANAGER.ARAM_PARTS[STREAM->ARAM_PART];
    SOURCE = STREAM->DATA_AT + SOURCE;
    DCInvalidateRange(SIDE->BUFFERS[1 - SIDE->PLAYS], STREAM_BUFFER_SIZE);
#ifdef PORT_AURORA
    SIDE->READING = READING;
    stream_read_aram(SIDE->REQUEST, SOURCE, SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, SIDE->FILE);
#else
    ARQPostRequest(SIDE->REQUEST, (u32)SIDE, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, SOURCE, (u32)SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, SndStreamCopied);
#endif
  }
  SIDE->READING = READING;
}

// the same for the right side, whose code in the original reads READ_AT again where the left one keeps it
static inline void read_right(StreamChannel *STREAM, StreamSide *SIDE, s32 WHICH, u16 FLAGS) {
  s32 RIGHT_AT;
  s32 READING;
  s32 LENGTH;
  u32 SIZE;
  s32 AT;
  unsigned int i;

  SIZE = SIDE->SIZE;
  RIGHT_AT = 0;
  if (WHICH != 0) {
    RIGHT_AT = SIZE + (0x20 - (SIZE & 0x1F));
  }
  READING = STREAM_BUFFER_SIZE;
  if (SIDE->READ_AT + STREAM_BUFFER_SIZE > SIZE) {
    READING = SIZE - SIDE->READ_AT;
  } else {
    for (i = 2; i < 6; i++) {
      if (SIDE->READ_AT + i * (unsigned int)STREAM_BUFFER_SIZE > SIZE) {
        READING -= (STREAM_BUFFER_SIZE - (SIZE - (SIDE->READ_AT + (i - 1) * STREAM_BUFFER_SIZE))) / i;
        READING += 0x20 - (READING & 0x1F);
        break;
      }
    }
  }
  LENGTH = (READING + 0x1F) & ~0x1F;
  if (!(FLAGS & STREAM_IN_ARAM)) {
    AT = SIDE->READ_AT + RIGHT_AT;
    RIGHT_AT = STREAM->DATA_AT;
    DiscFileRead(SIDE->FILE, SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, RIGHT_AT + AT, SndStreamPieceRead);
  } else {
    s32 SOURCE;
    AT = SIDE->READ_AT + RIGHT_AT;
    SOURCE = AT + SOUND_MANAGER.ARAM_PARTS[STREAM->ARAM_PART];
    SOURCE = STREAM->DATA_AT + SOURCE;
    DCInvalidateRange(SIDE->BUFFERS[1 - SIDE->PLAYS], STREAM_BUFFER_SIZE);
#ifdef PORT_AURORA
    SIDE->READING = READING;
    stream_read_aram(SIDE->REQUEST, SOURCE, SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, SIDE->FILE);
#else
    ARQPostRequest(SIDE->REQUEST, (u32)SIDE, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, SOURCE, (u32)SIDE->BUFFERS[1 - SIDE->PLAYS], LENGTH, SndStreamCopied);
#endif
  }
  SIDE->READING = READING;
}

#pragma push
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
// at each retrace: reads on for the streams whose buffer has just gone over to the other one. when both sides wait and don't agree which
// buffer plays, the right one follows the left
void SndStreamsRead(void) {
  s32 i;
  StreamChannel *STREAM;
  SoundManager *MANAGER;
  u16 FLAGS;
  StreamSide *RIGHT;

  MANAGER = &SOUND_MANAGER;
  for (i = 0; i < STREAMS; i++) {
    STREAM = &MANAGER->STREAM[i];
    FLAGS = STREAM->FLAGS;
    if (!(FLAGS & STREAM_PLAYS)) continue;
    if (FLAGS & STREAM_PAUSED) continue;
    if (FLAGS & STREAM_USED) {
      if (STREAM->SIDE[0].PLACE != 0 && STREAM->SIDE[0].READY[0] == 0 && !(FLAGS & STREAM_READS_LEFT)) {
        read_left(STREAM, 0, FLAGS);
        STREAM->FLAGS |= STREAM_READS_LEFT;
        if (STREAM->FLAGS & STREAM_IN_ARAM) {
          STREAM->SIDE[0].READY[0] = 1;
        }
      }
      if (STREAM->SIDES == STREAM_STEREO && STREAM->SIDE[1].PLACE != 0 && STREAM->SIDE[1].READY[0] == 0) {
        FLAGS = STREAM->FLAGS;
        if (!(FLAGS & STREAM_READS_RIGHT)) {
          RIGHT = &STREAM->SIDE[1];
          read_right(STREAM, RIGHT, 1, FLAGS);
          STREAM->FLAGS |= STREAM_READS_RIGHT;
          if (STREAM->FLAGS & STREAM_IN_ARAM) {
            STREAM->SIDE[1].READY[0] = 1;
          }
        }
      }
    }
    if (STREAM->SIDES == STREAM_STEREO && STREAM->SIDE[0].READY[0] == 0 && STREAM->SIDE[1].READY[0] == 0 &&
        STREAM->SIDE[0].PLAYS != STREAM->SIDE[1].PLAYS) {
      STREAM->SIDE[1].PLAYS = STREAM->SIDE[0].PLAYS;
      STREAM->SIDE[1].PLACE = STREAM->SIDE[0].PLACE;
      STREAM->SIDE[1].PLAYED = STREAM->SIDE[0].PLAYED;
      STREAM->SIDE[1].READ_AT = STREAM->SIDE[0].READ_AT;
    }
  }
}
#pragma pop
