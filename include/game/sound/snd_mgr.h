// the sound library of the game (sound.c), which sits between the slots of the sound manager and musyx: streams from the disc with
// their two sides, sequences, effect voices and the groups of samples. everything is in one record, SOUND_MANAGER
#ifndef GAME_SND_MGR_H
#define GAME_SND_MGR_H

#include "game/sound/stream_file_head.h"
#include "game/sound/disc_file.h"
#ifdef FEPOR_RUNTIME
#include "musyx/musyx.h"
#endif

#define STREAMS 3
#define SEQUENCES 8
#define EFFECT_VOICES 40
// each side of a stream has two buffers, one plays while the other is read
#define STREAM_BUFFER_SIZE 0x8000
// the banks of samples: what is always there, the groups that units and effects bring with them, and more groups for all screens. the
// names are those of the files
#define SOUND_BANKS 8
#define SAMPLES_COMMON 0
#define SAMPLES_MAGIC 1
#define SAMPLES_ETC 2
#define SAMPLE_FILES 3

// the bits of StreamChannel.FLAGS
#define STREAM_USED 0x1
#define STREAM_PAUSED 0x2
#define STREAM_STOPS 0x4
// its voices play
#define STREAM_PLAYS 0x8
#define STREAM_FADES_IN 0x10
// the two fades down, to a stop and to a pause
#define STREAM_FADES_OUT 0x20
#define STREAM_FADES_TO_PAUSE 0x40
#define STREAM_ADPCM 0x100
#define STREAM_LOOPS 0x200
// it was copied to the second memory as a whole and is read from there. the game never asks for that
#define STREAM_IN_ARAM 0x400
// a side waits for its next piece
#define STREAM_READS_LEFT 0x1000
#define STREAM_READS_RIGHT 0x2000
// all of it is read
#define STREAM_AT_END 0x4000

#define STREAM_MONO 1
#define STREAM_STEREO 2

// the left or the right side of a stream
typedef struct StreamSide {
  File *FILE;
#ifdef PORT_GAME_SDK
  u8 REQUEST[0x20];
#else
  ARQRequest REQUEST[1];
#endif
  u32 VOICE;
  // the buffer musyx plays from. before it does, the head of the file is read into it
  union {
    u8 *RING;
    SndFileHead800B0468 *HEAD;
  };
  void *BUFFERS[2];
  // how much is read and how much has played
  s32 READ_AT;
  u32 PLAYED;
  u32 LENGTHS[2];
  // the place in the buffer that plays
  u32 PLACE;
  // the size of the piece that is being read
  s32 READING;
  // which buffer plays
  u16 PLAYS;
#ifndef PORT_AURORA
  u8 pad4E[6];
#endif
  // READY[0]: the other buffer is full. READY[1]: the first piece is there. the rest is only cleared
  s16 READY[5];
  u32 SIZE;
  // where it goes on after the end
  s32 LOOP;
#ifdef FEPOR_RUNTIME
  SND_ADPCMSTREAM_INFO ADPCM;
#else
  s16 ADPCM[8][2];
#endif
} StreamSide;
PORT_LAYOUT(StreamSideLayout, sizeof(StreamSide) == 0x88 && PORT_OFFSET(StreamSide, VOICE) == 0x24 && PORT_OFFSET(StreamSide, READY) == 0x54)

typedef struct StreamChannel {
  u16 FLAGS;
  // its part of the second memory
  u16 ARAM_PART;
  // where the samples begin in the file
  u16 DATA_AT;
  u16 PAN;
  // the reverb of the sound. musyx takes it as the surround pan
  u16 REVERB;
  // the volume it was given, what it is in a fade, where the fade ends and its step in a tick
  f32 FULL_VOLUME;
  f32 VOLUME;
  f32 FADE_TO;
  f32 FADE_STEP;
  u16 FREQUENCY;
  // STREAM_MONO or STREAM_STEREO
  u16 SIDES;
  u32 END;
  u32 LOOP;
  s32 SAMPLES_GIVEN;
  StreamSide SIDE[2];
} StreamChannel;
PORT_LAYOUT(StreamChannelLayout, sizeof(StreamChannel) == 0x13C && PORT_OFFSET(StreamChannel, SIDE) == 0x2C)

// a song of a .slib file
typedef struct SongEntry {
  // 1, and 2 is added once it has played to its end
  u16 USED;
  // its number in the list
  u16 NUMBER;
  // the group of samples and the song in it, as it was started the last time
  u16 GROUP;
  u16 SONG;
  void *DATA;
  struct SongEntry *NEXT;
} SongEntry;

// music that musyx plays from notes
typedef struct SoundSequence {
  u32 ID;
  u32 VOLUME;
  SongEntry *SONG;
  // the tracks that play, a bit for each
  s32 TRACKS;
} SoundSequence;

// an effect
typedef struct EffectVoice {
  u16 USED;
  u16 PRIORITY;
  u16 VOLUME;
  u16 PAN;
  u8 SURROUND;
  // the frames since it started, up to 255 and round again
  u8 AGE;
  u16 PITCH;
  u32 VOICE;
  u16 SAMPLE;
  u8 pad12[2];
} EffectVoice;
PORT_LAYOUT(EffectVoiceLayout, sizeof(EffectVoice) == 0x14)

// what MUTED says: everything is silent while the disc can't be read, and after that until the streams have their next piece
#define SOUND_PLAYS 0
#define SOUND_MUTED 1
#define SOUND_WAITS_FOR_STREAMS 2

#ifdef FEPOR_RUNTIME
typedef SND_AUX_CALLBACK SoundAuxCall;
#else
typedef void *SoundAuxCall;
#endif

typedef struct SoundManager {
  // the three files that describe a bank of samples, and those of each library of songs
  void *POOLS[SOUND_BANKS];
  void *PROJECTS[SOUND_BANKS];
  void *DIRECTORIES[SOUND_BANKS];
  void *SONG_LIBRARIES[SOUND_BANKS];
  void *SONG_TABLES[SOUND_BANKS];
  void *EFFECT_TABLES[SOUND_BANKS];
  // how many groups of a bank are loaded
  u32 GROUPS[SOUND_BANKS];
  u32 BANKS;
  u32 LIBRARIES;
  s32 GROUPS_PUSHED;
  SongEntry *SONGS;
  SoundSequence *SEQUENCE;
  EffectVoice *VOICE;
  StreamChannel *STREAM;
  // the stream that was started last, -1 after one has ended
  s32 LAST_STREAM;
  // the two effects of musyx, reverb and chorus
  SoundAuxCall AUX_A;
  void *AUX_A_DATA;
  u8 AUX_A_INDEX;
  s32 AUX_A_USER;
  SoundAuxCall AUX_B;
  void *AUX_B_DATA;
  u8 AUX_B_INDEX;
  s32 AUX_B_USER;
  // in milliseconds
  u16 RESUME_TIME;
  u16 PAUSE_TIME;
  // interrupts are off while LOCKS isn't 0
  u16 LOCKS;
  s32 LOCK_LEVEL;
  u16 MUTED;
  // 1 for stereo
  s32 OUTPUT;
  // the parts of the second memory for whole streams, none in this game
  s32 ARAM_PARTS[2];
  u16 ARAM_PART_COUNT;
  u16 ARAM_PART_USED[2];
  DVDFileInfo DVD;
  // the files with the samples of the banks
  char SAMPLES[SAMPLE_FILES][0x100];
  void *DVD_BUFFER;
  // the last samples of the right output channel. nothing reads them
  u16 OUTPUT_BLOCK;
  u8 *DMA_DATA;
  u32 DMA_SIZE;
  s16 DMA_COPY[0x140];
  void (*DMA_CALLBACK)(void);
  s16 OUTPUT_BLOCKS[4][0x400];
  u32 OUTPUT_PLACE;
} SoundManager;
PORT_LAYOUT(SoundManagerLayout, sizeof(SoundManager) == 0x2718 && PORT_OFFSET(SoundManager, GROUPS) == 0xC0 &&
  PORT_OFFSET(SoundManager, STREAM) == 0xF8 && PORT_OFFSET(SoundManager, RESUME_TIME) == 0x120 &&
  PORT_OFFSET(SoundManager, MUTED) == 0x12C && PORT_OFFSET(SoundManager, ARAM_PARTS) == 0x134 &&
  PORT_OFFSET(SoundManager, DVD) == 0x144 && PORT_OFFSET(SoundManager, DVD_BUFFER) == 0x480 &&
  PORT_OFFSET(SoundManager, DMA_CALLBACK) == 0x710)

extern SoundManager SOUND_MANAGER;

#ifdef PORT_AURORA
void SndStreamPieceRead(s32 RESULT, DVDFileInfo *FILE_INFO);

// aurora completes the copy before arqpostrequest returns
static inline void stream_read_aram(ARQRequest *REQUEST, u32 SOURCE, void *BUFFER, u32 LENGTH, File *FILE) {
  ARQPostRequest(REQUEST, 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW, SOURCE, (uintptr_t)BUFFER, LENGTH, NULL);
  SndStreamPieceRead(0, &FILE->fi);
}
#endif

#endif
