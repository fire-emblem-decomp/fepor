#ifndef FEPOR_PORT_AUDIO_H
#define FEPOR_PORT_AUDIO_H

#ifdef __cplusplus
extern "C" {
#endif

void *fepor_ai_dma_buffer(void);
void fepor_audio_retrace(void);
void fepor_audio_shutdown(void);
// the sound fades out while the game stands still (1) and comes back with its next blocks (0)
void fepor_audio_hold(int ON);
int fepor_audio_open_dump(const char *PATH);
unsigned long long fepor_audio_dump_frames(void);
// a line of the audio trace for a sound the game asks for, to compare with the original's calls
void fepor_sound_trace(const char *WHAT, const char *LABEL, int FIRST, int SECOND);
int fepor_audio_bank_front(const int QUEUE[16]);
int fepor_audio_bank_pending(const int QUEUE[16], int ENTRY);
void fepor_audio_bank_complete(int QUEUE[16], int ENTRY);

// the host volumes. the mixer reads the gain of a voice group once per cycle (GROUP 0 music, 1 effects, in 1/32768) and
// the output stage scales every block by audio.master_volume. the stats are for the replay state dump
int fepor_audio_group_gain(int GROUP);
typedef struct {
  // output stage: blocks it saw, blocks it scaled, its gain now in thousandths
  unsigned int MASTER_BLOCKS;
  unsigned int MASTER_SCALED;
  int MASTER_MILLI;
  // entries of FEPOR_TEST_AUDIO_VOLUME applied so far
  unsigned int TEST_APPLIED;
  // mixer: the group gains now in thousandths, cycles in which a group gain was not unity, voice renders per class and how
  // many of them were scaled
  int MUSIC_MILLI;
  int SFX_MILLI;
  unsigned long long CYCLES;
  unsigned long long CYCLES_SCALED;
  unsigned long long MUSIC_VOICES;
  unsigned long long SFX_VOICES;
  unsigned long long STREAM_VOICES;
  unsigned long long SCALED_VOICES;
} FeporAudioVolumeStats;
void fepor_audio_volume_stats(FeporAudioVolumeStats *STATS);

// how the sound output ran dry. a gap is a run of pulls of the device that found too little sound, blocks made late are the ones
// the audio thread made while a frame took long, a busy try found the interrupts or the mixer taken
typedef struct {
  unsigned int COUNT;
  unsigned int LONGEST_US;
  unsigned long long TOTAL_US;
  unsigned int LATE_BLOCKS;
  unsigned int LATE_BUSY;
  unsigned int REFUSED;
} FeporAudioGapStats;
void fepor_audio_gap_stats(FeporAudioGapStats *STATS);
// fills the mixer's part of the stats
void fepor_musyx_mix_stats(FeporAudioVolumeStats *STATS);

#ifdef __cplusplus
}
#endif

#endif
