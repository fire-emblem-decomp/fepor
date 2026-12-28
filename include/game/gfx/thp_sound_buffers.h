#ifndef GAME_THP_SOUND_BUFFERS_H
#define GAME_THP_SOUND_BUFFERS_H

// the sound buffers of the movie player: 160 samples for two speakers, 5 milliseconds
#define THP_SOUND_SAMPLES 160
#define THP_SOUND_BUFFER_SIZE (THP_SOUND_SAMPLES * 4)

// which of its two buffers plays next
extern u32 THPSoundBufferIndex;
// the buffers of the game's own mixer that its callback has put up last, and the one to mix the movie into. the first is only used
// when that callback works ahead
extern void *THPLastAudioBuffer;
extern void *THPCurAudioBuffer;

#endif
