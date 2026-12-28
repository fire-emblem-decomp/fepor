// the THP movie player state at THPActivePlayer (0x200 bytes), the layout of the Dolphin SDK THPPlayer.
// field names that the code does not name come from that SDK, the rest from the uses
#ifndef GAME_THP_PLAYER_RECORD_H
#define GAME_THP_PLAYER_RECORD_H

#ifdef PORT_GAME_SDK
typedef struct {
  char magic[4];
  u32 version;
  u32 bufSize;
  u32 audioMaxSamples;
  f32 frameRate;
  u32 numFrames;
  u32 firstFrameSize;
  u32 movieDataSize;
  u32 compInfoDataOffsets;
  u32 offsetDataOffsets;
  u32 movieDataOffsets;
  u32 finalFrameDataOffsets;
} THPHeader;

typedef struct {
  u32 numComponents;
  u8 frameComp[16];
} THPFrameCompInfo;

typedef struct {
  u32 xSize;
  u32 ySize;
  u32 videoType;
} THPVideoInfo;

typedef struct {
  u32 sndChannels;
  u32 sndFrequency;
  u32 sndNumSamples;
  u32 sndNumTracks;
} THPAudioInfo;

typedef struct {
  u8 *ptr;
  s32 frameNumber;
  s32 isValid;
} THPReadBuffer;

typedef struct {
  u8 *ytexture;
  u8 *utexture;
  u8 *vtexture;
  s32 frameNumber;
} THPTextureSet;

typedef struct {
  s16 *buffer;
  s16 *curPtr;
  u32 validSample;
} THPAudioBuffer;
#endif

// what THPPlayer.state says
typedef enum ThpState {
  THP_STATE_STOPPED,
  THP_STATE_PREPARED,
  THP_STATE_PLAYING,
  THP_STATE_PLAYED,
  THP_STATE_PAUSED,
  THP_STATE_ERROR
} ThpState;

// how many buffers of each kind there are
#define THP_READ_BUFFERS 10
#define THP_TEXTURE_SETS 3
#define THP_AUDIO_BUFFERS 6

typedef struct {
#ifdef PORT_GAME_SDK
  u8 fileInfo[0x3C];
#else
  // grows on the host
  DVDFileInfo fileInfo;
#endif
  THPHeader header;
  THPFrameCompInfo compInfo;
  THPVideoInfo videoInfo;
  THPAudioInfo audioInfo;
  void *thpWork;
  s32 open;
  u8 state;
  u8 internalState;
  u8 playFlag;
  u8 audioExist;
  s32 dvdError;
  s32 videoError;
  s32 onMemory;
  u8 *movieData;
  s32 initOffset;
  s32 initReadSize;
  s32 initReadFrame;
  u32 curField;
  s64 retaceCount;
  s32 prevCount;
  s32 curCount;
  s32 videoDecodeCount;
  f32 curVolume;
  f32 targetVolume;
  f32 deltaVolume;
  s32 rampCount;
  s32 curAudioTrack;
  s32 curVideoNumber;
  s32 curAudioNumber;
  THPTextureSet *dispTextureSet;
  THPAudioBuffer *playAudioBuffer;
  THPReadBuffer readBuffer[THP_READ_BUFFERS];
  THPTextureSet textureSet[THP_TEXTURE_SETS];
  THPAudioBuffer audioBuffer[THP_AUDIO_BUFFERS];
  u8 pad1F0[0x10];
} THPPlayer;

// the start of a frame in the file. behind it are the picture and the sound of each track
typedef struct ThpFrame {
  // of the frame behind this one, and of the one before
  PORT_BE32(u32) NEXT_SIZE;
  PORT_BE32(u32) LAST_SIZE;
  // one for each component
  PORT_BE32(u32) SIZES[1];
} ThpFrame;

// a component of a frame, in THPFrameCompInfo.frameComp
#define THP_COMPONENT_VIDEO 0
#define THP_COMPONENT_AUDIO 1

// playFlag, the movie starts over at its end
#define THP_LOOPS 1

PORT_LAYOUT(THPPlayerNativeLayout, sizeof(THPPlayer) == 0x200 &&
  PORT_OFFSET(THPPlayer, header) == 0x3C)
#ifdef PORT_AURORA
PORT_DISC_CHECK(PORT_OFFSET(THPPlayer, header) == sizeof(DVDFileInfo))
#endif
PORT_C_BEGIN
extern THPPlayer THPActivePlayer;
PORT_C_END
#endif
