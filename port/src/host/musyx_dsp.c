// the mixer musyx hands its voices to, in place of the console's dsp program: it resamples every voice, mixes the studios with
// their effect buses and writes one 5 ms cycle of samples at a time. sdk_audio.c passes them on
#include "musyx/platform.h"

#include "hw_pc_decode.h"
#include "hw_pc_internal.h"

#include <math.h>
#include <string.h>

#include "musyx/adsr.h"
#include "musyx/assert.h"
#include "musyx/hardware.h"
#include "musyx/musyx.h"
#include "musyx/sal.h"
#include "musyx/synth.h"

#ifdef PORT_AURORA
#include <stdio.h>
#include <stdlib.h>
#include "musyx/seq.h"
#include "game/port_audio.h"
#endif

#define SAL_SAMPLES_PER_FRAME SAL_PC_MAX_FRAMES
// a cycle is five subframes of a millisecond
#define SAL_SUBFRAMES 5
#define CYCLES_PER_SECOND 200
// what a voice is mixed into: left, right and surround of the studio, of its effect bus a and of bus b, then the two rear channels
#define BUS_CHANNELS 9
#define MIX_CHANNELS (BUS_CHANNELS + 2)
// the effect callbacks take 32 kHz whatever the output rate is
#define EFFECT_RATE 32000
#define EFFECT_FRAMES (EFFECT_RATE / CYCLES_PER_SECOND)
// bits of DSPvoice.changed
#define CHANGED_PITCH 0x08
#define CHANGED_ADSR 0x10
#define CHANGED_BREAK 0x20
#define CHANGED_RELEASE 0x40
static u32 cycleFrames;
static u32 segmentOffset[SAL_SUBFRAMES + 1];
static u64 cycleTick;
static s32 effectHistory[8][2][2][3][32];
static s32 studioHistory[8][7][5][2];
static s32 rearMain[8][2][2][SAL_PC_MAX_FRAMES];
static s32 legacyWork[3][EFFECT_FRAMES];
static s32 adaptedWork[5][SAL_PC_MAX_FRAMES];
// what the reverb and the chorus made of a cycle. the console mixes it in the next cycle, two after the voices were sent there
static s32 auxReturn[8][2][3][SAL_PC_MAX_FRAMES];

/* Detached, bounded stop tails: no decoder/sample pointer survives hwOff, and
 * reusing a voice cannot truncate the preceding generation's ramp. */
#define DEPOP_RING 1024
static s32 depop[8][MIX_CHANNELS][DEPOP_RING];
static s32 lastContribution[SYNTH_MAX_VOICES][MIX_CHANNELS];
static u32 depopCursor, renderOffset;
#ifdef PORT_AURORA
static bool TRACE_AUDIO;
static bool TRACED_FX[SYNTH_MAX_VOICES];

// the host volumes of the two voice groups (0 music, 1 effects). a gain is in 1/32768 and moves toward its target by
// at most GROUP_STEP per cycle, so a change takes two cycles at most. the gain starts at its target, and at unity a voice
// takes the original path, so the default setting is byte for byte the mixer's own output
#define GROUP_UNITY 0x8000
#define GROUP_STEP 0x4000
static s32 groupNow[2] = {GROUP_UNITY, GROUP_UNITY};
static s32 groupStart[2] = {GROUP_UNITY, GROUP_UNITY};
static s32 groupEnd[2] = {GROUP_UNITY, GROUP_UNITY};
static bool groupStarted;
// the gain ramp of the voice being mixed, over the cycle
static s32 voiceGainStart = GROUP_UNITY;
static s32 voiceGainEnd = GROUP_UNITY;
static FeporAudioVolumeStats mixStats;

// the group a voice belongs to. the voices a sequencer plays are music, and so are the blocked voices of the sound streams
// (voiceBlock sets block and fxFlag, so musyx's own sndMasterVolume would count them as effects), because every stream
// on the disc is a gcfe_bgm_*.stm file and the game scales them with its BGM setting. every other voice is an effect
static u32 voiceGroup(u32 voiceIdx) { return synthVoice[voiceIdx].block || !synthVoice[voiceIdx].fxFlag ? 0 : 1; }

static void beginGroupGains(void) {
  bool scaled = false;
  for (u32 group = 0; group < 2; ++group) {
    const s32 target = fepor_audio_group_gain((int)group);
    if (!groupStarted)
      groupNow[group] = target;
    groupStart[group] = groupNow[group];
    if (groupNow[group] < target)
      groupNow[group] = groupNow[group] + GROUP_STEP > target ? target : groupNow[group] + GROUP_STEP;
    else if (groupNow[group] > target)
      groupNow[group] = groupNow[group] - GROUP_STEP < target ? target : groupNow[group] - GROUP_STEP;
    groupEnd[group] = groupNow[group];
    scaled = scaled || groupStart[group] != GROUP_UNITY || groupEnd[group] != GROUP_UNITY;
  }
  groupStarted = true;
  ++mixStats.CYCLES;
  if (scaled)
    ++mixStats.CYCLES_SCALED;
  mixStats.MUSIC_MILLI = (int)((s64)groupEnd[0] * 1000 / GROUP_UNITY);
  mixStats.SFX_MILLI = (int)((s64)groupEnd[1] * 1000 / GROUP_UNITY);
}

void fepor_musyx_mix_stats(FeporAudioVolumeStats *STATS) {
  STATS->MUSIC_MILLI = mixStats.MUSIC_MILLI;
  STATS->SFX_MILLI = mixStats.SFX_MILLI;
  STATS->CYCLES = mixStats.CYCLES;
  STATS->CYCLES_SCALED = mixStats.CYCLES_SCALED;
  STATS->MUSIC_VOICES = mixStats.MUSIC_VOICES;
  STATS->SFX_VOICES = mixStats.SFX_VOICES;
  STATS->STREAM_VOICES = mixStats.STREAM_VOICES;
  STATS->SCALED_VOICES = mixStats.SCALED_VOICES;
}

void salPCTraceExpression(u32 SEQUENCE, u32 TICK, u8 TRACK, u8 CHANNEL, u8 VALUE) {
  if (TRACE_AUDIO) {
    fprintf(stderr, "fepor: expression %x %llu %u %u %u %u\n", SEQUENCE,
            (unsigned long long)(cycleTick + hwGetTimeOffset()), TICK,
            (unsigned)TRACK, (unsigned)CHANNEL, (unsigned)VALUE);
  }
}
#endif

void salPCBeginCycle(u64 tick) {
  cycleTick = tick;
  u32 rate = salPCMixRate();
  u64 begin = salPCBoundary(tick, rate);
  for (u32 i = 0; i <= SAL_SUBFRAMES; ++i)
    segmentOffset[i] = (u32)(salPCBoundary(tick + i, rate) - begin);
  cycleFrames = segmentOffset[SAL_SUBFRAMES];
}

static void resetStudioHistory(u8 studio) {
  memset(effectHistory[studio], 0, sizeof(effectHistory[studio]));
  memset(studioHistory[studio], 0, sizeof(studioHistory[studio]));
  memset(auxReturn[studio], 0, sizeof(auxReturn[studio]));
}

#define POLYPHASE_PHASES 128
#define POLYPHASE_TAPS SAL_PC_RATE_TAPS
#define POLYPHASE_SCALE (1 << 23)
typedef struct VoiceResamplerState {
  MusyPCMReader reader;
  u32 phase;
  s16 history[POLYPHASE_TAPS];
  u32 historyIndex;
  u8 tail;
  s16 itdHistory[128];
  u32 itdIndex;
  u32 itdDelay[2];
} VoiceResamplerState;

static VoiceResamplerState voiceResampler[SYNTH_MAX_VOICES];
// the console's dsp has three tables, named after 8, 12 and 16 kHz of the 32 kHz output. a voice names its own
// (srcCoefSelect), musyx starts every voice with the middle one
#define POLYPHASE_TABLES 3
#define POLYPHASE_FULL 2
static s32 polyphaseTable[POLYPHASE_TABLES][POLYPHASE_PHASES][POLYPHASE_TAPS];
static u8 resampleTablesInitialized = 0;

// Mix accumulation buffers
static s32 mixBufferL[SAL_SAMPLES_PER_FRAME];
static s32 mixBufferR[SAL_SAMPLES_PER_FRAME];
static s32 mixBufferRear[2][SAL_SAMPLES_PER_FRAME];
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
static s32 filterState[SYNTH_MAX_VOICES];
#endif

#define SURROUND_DOWNMIX_GAIN 23170

static inline s16 clamp16(s32 v) {
  if (v > 32767)
    return 32767;
  if (v < -32768)
    return -32768;
  return (s16)v;
}

static double sincUnit(double x) {
  if (fabs(x) < 1e-12)
    return 1.0;
  const double pix = x * M_PI;
  return sin(pix) / pix;
}

static double hammingWindow(double x) {
  x = CLAMP(x, -1.0, 1.0) * M_PI;
  return 0.54 + 0.46 * cos(x);
}

static double resampleKernel(double x, double fc) {
  const double wScale = 2.0 / POLYPHASE_TAPS;
  return hammingWindow(x * wScale) * sincUnit(x * fc);
}

static void initResampleTables(void) {
  // the middle table is musyx's own copy of the console's, the other two are computed
  static const double CUTOFF[POLYPHASE_TABLES] = {0.5, 0.0, 1.0};
  if (resampleTablesInitialized)
    return;
  const double base = 1.0 - (double)POLYPHASE_TAPS / 2.0;
  const float *exact = salPCFilter12kHz();
  for (u32 table = 0; table < POLYPHASE_TABLES; ++table) {
    for (u32 phase = 0; phase < POLYPHASE_PHASES; ++phase) {
      double coefficients[POLYPHASE_TAPS], sum = 0;
      const double frac = ((double)phase + 0.5) / POLYPHASE_PHASES;
      const double start = base - frac;
      if (CUTOFF[table] == 0.0) {
        for (u32 tap = 0; tap < POLYPHASE_TAPS; ++tap)
          polyphaseTable[table][phase][tap] = (s32)lround(exact[phase * POLYPHASE_TAPS + tap] * POLYPHASE_SCALE);
        continue;
      }
      for (u32 tap = 0; tap < POLYPHASE_TAPS; ++tap) {
        const double coeff = resampleKernel(start + tap, CUTOFF[table]);
        coefficients[tap] = coeff;
        sum += coeff;
      }
      s32 total = 0;
      for (u32 tap = 0; tap < POLYPHASE_TAPS; ++tap) {
        s32 value = (s32)lround(coefficients[tap] / sum * POLYPHASE_SCALE);
        polyphaseTable[table][phase][tap] = value;
        total += value;
      }
      polyphaseTable[table][phase][POLYPHASE_TAPS / 2] += POLYPHASE_SCALE - total;
    }
  }
  resampleTablesInitialized = 1;
}

const s32 *salPCRateCoefficients(u32 inputRate, u32 outputRate, u32 fraction) {
  return polyphaseTable[POLYPHASE_FULL][fraction >> 9];
}

static s32 mixRampChannel(s32 *dest, const s32 *src, int nSamples, s16 startVol, s16 endVol,
                          u16 envStart, u16 envEnd, int frameOffset) {
  if (!dest || (!startVol && !endVol))
    return 0;
  s32 contribution = 0;
  for (int i = 0; i < nSamples; ++i) {
    s32 env = envStart + ((s32)envEnd - envStart) * i / nSamples;
    s32 vol = startVol + ((s32)endVol - startVol) * (frameOffset + i) / (s32)cycleFrames;
    s32 mixVol = (vol * env) >> 15;
#ifdef PORT_AURORA
    if (voiceGainStart != GROUP_UNITY || voiceGainEnd != GROUP_UNITY) {
      const s32 gain = voiceGainStart + (voiceGainEnd - voiceGainStart) * (frameOffset + i) / (s32)cycleFrames;
      mixVol = (mixVol * gain) >> 15;
    }
#endif
    contribution = (src[i] * mixVol) >> 15;
    dest[i] += contribution;
  }
  return contribution;
}

static void retireContribution(DSPvoice *voice) {
  s32 *last = lastContribution[voice - dspVoice];
  const u32 frames = (salPCMixRate() + CYCLES_PER_SECOND - 1) / CYCLES_PER_SECOND;
  for (u32 channel = 0; channel < MIX_CHANNELS; ++channel) {
    for (u32 frame = 0; frame < frames; ++frame)
      depop[voice->studio][channel][(depopCursor + renderOffset + frame) & (DEPOP_RING - 1)] +=
          (s32)((s64)last[channel] * (frames - frame - 1) / frames);
    last[channel] = 0;
  }
}

static void mixStudioOutput(const s32 *left, const s32 *right, const s32 *surround) {
  for (int i = 0; i < cycleFrames; ++i) {
    mixBufferL[i] += left[i];
    mixBufferR[i] += right[i];
    if (surround != NULL) {
      s32 surroundMix = (s32)((s64)surround[i] * SURROUND_DOWNMIX_GAIN >> 15);
      if (salPCChannels() == 2) {
        mixBufferL[i] += surroundMix;
        mixBufferR[i] += surroundMix;
      } else {
        mixBufferRear[0][i] += surroundMix;
        mixBufferRear[1][i] += surroundMix;
      }
    }
  }
}

static void foldStereoToOutput(const s32 *left, const s32 *right) {
  for (int i = 0; i < cycleFrames; ++i) {
    mixBufferL[i] += left[i];
    mixBufferR[i] += right[i];
  }
}

/* Causal generated polyphase interpolation. Decoder history and sample position
 * advance only as the renderer consumes source samples; there is no speculative
 * decode across a stream refill boundary. */
static int resampleVoice(DSPvoice *voice, u32 voiceIdx, s32 *out, int numSamples, u32 pitch) {
  VoiceResamplerState *state = &voiceResampler[voiceIdx];
  const u32 mode = voice->srcTypeSelect;
  const s32(*table)[POLYPHASE_TAPS] = polyphaseTable[MIN(voice->srcCoefSelect, POLYPHASE_TABLES - 1)];
  if (mode == SAL_SRC_NONE)
    pitch = 65536; /* SDK SRC_NONE always runs at the mixing rate. */
  for (int i = 0; i < numSamples; ++i) {
    state->phase += pitch;
    while (state->phase >= 65536) {
      /* A virtual sample first consumes its uploaded prefix, then continues
       * in the callback-owned ring without resetting ADPCM history. */
      SAMPLE_INFO *source = &voice->smp_info;
      if (salPCIsVirtualSample(source->compType) && !voice->vSampleInfo.inLoopBuffer &&
          source->loopLength && state->reader.position >= source->loop + source->loopLength) {
        source->addr = voice->vSampleInfo.loopBufferAddr;
        source->length = source->loopLength = voice->vSampleInfo.loopBufferLength;
        source->loop = 0;
        voice->vSampleInfo.inLoopBuffer = 1;
        state->reader.position = 0;
        state->reader.predictorScale = voice->streamLoopPS;
        state->reader.useInitialPS = true;
      }
      s16 sample = salPCReadSample(&state->reader, &voice->smp_info, voice->streamLoopPS);
      state->history[state->historyIndex++ & (POLYPHASE_TAPS - 1)] = sample;
      if (state->reader.ended && state->tail < POLYPHASE_TAPS)
        ++state->tail;
      state->phase -= 65536;
    }
    if (mode == SAL_SRC_NONE) {
      out[i] = state->history[(state->historyIndex - 1) & (POLYPHASE_TAPS - 1)];
    } else if (mode == SAL_SRC_LINEAR) {
      s32 older = state->history[(state->historyIndex - 2) & (POLYPHASE_TAPS - 1)];
      s32 newer = state->history[(state->historyIndex - 1) & (POLYPHASE_TAPS - 1)];
      out[i] = older + (s32)((s64)(newer - older) * state->phase / 65536);
    } else {
      const s32 *coefficients = table[state->phase >> 9];
      s64 result = 0;
      for (u32 tap = 0; tap < POLYPHASE_TAPS; ++tap)
        result += (s64)state->history[(state->historyIndex + tap) & (POLYPHASE_TAPS - 1)] *
                  coefficients[tap];
      out[i] = clamp16((s32)(result >> 23));
    }
  }
  voice->playInfo.posHi = state->reader.position;
  voice->playInfo.posLo = state->phase;
  return numSamples;
}

/*
 * Software voice rendering for one frame (SAL_SAMPLES_PER_FRAME samples).
 * Decodes samples, then mixes into main and AUX buffers with per-channel volumes.
 */
static s32 voiceDecodeBuf[SAL_SAMPLES_PER_FRAME];
static s32 itdOutput[2][SAL_SAMPLES_PER_FRAME];

static u32 itdTarget(const DSPvoice *voice, u32 channel) {
  if (!(voice->flags & 0x80000000))
    return 0;
  u32 shift = channel ? voice->itdShiftR : voice->itdShiftL;
  if (shift > 32)
    shift = 32;
  return (u32)(((u64)shift * salPCMixRate() * 65536) / 32000);
}

static void applyITD(const DSPvoice *voice, VoiceResamplerState *state, int frames, int offset) {
  u32 targets[2] = {itdTarget(voice, 0), itdTarget(voice, 1)};
  for (int i = 0; i < frames; ++i) {
    state->itdHistory[state->itdIndex & 127] = voiceDecodeBuf[i];
    for (u32 channel = 0; channel < 2; ++channel) {
      s64 delay = state->itdDelay[channel] +
                  ((s64)targets[channel] - state->itdDelay[channel]) * (offset + i) / cycleFrames;
      u32 index = state->itdIndex - (u32)(delay >> 16);
      s32 newer = state->itdHistory[index & 127];
      s32 older = state->itdHistory[(index - 1) & 127];
      itdOutput[channel][i] = newer + (s32)((s64)(older - newer) * (delay & 0xffff) / 65536);
    }
    ++state->itdIndex;
  }
}

// BUSES are the current buffers of the studio and of its two effect buses, each left, right and surround behind each other.
// returns 1 when a sample that does not loop has ended
static int renderVoiceSegment(DSPvoice *vp, s32 *const buses[3], u32 voiceIdx, int frameOffset, int frameSamples,
                              u16 adsrStart, u16 adsrEnd) {
  if (vp->state == DSP_VOICE_STATE_INACTIVE)
    return 0;

  const SAMPLE_INFO *smp = &vp->smp_info;
  if (smp->addr == NULL)
    return 0;

  u32 pitch = vp->playInfo.pitch;
  if (pitch == 0)
    pitch = vp->pitch[0];
  if (pitch == 0 && vp->srcTypeSelect != SAL_SRC_NONE)
    return 0;

#ifdef PORT_AURORA
  {
    const u32 group = voiceGroup(voiceIdx);
    voiceGainStart = groupStart[group];
    voiceGainEnd = groupEnd[group];
    if (synthVoice[voiceIdx].block)
      ++mixStats.STREAM_VOICES;
    else if (group)
      ++mixStats.SFX_VOICES;
    else
      ++mixStats.MUSIC_VOICES;
    if (voiceGainStart != GROUP_UNITY || voiceGainEnd != GROUP_UNITY)
      ++mixStats.SCALED_VOICES;
  }
#endif

  /* Decode samples into temp buffer */
  VoiceResamplerState *state = &voiceResampler[voiceIdx];
  int nSamples = resampleVoice(vp, voiceIdx, voiceDecodeBuf, frameSamples, pitch);
  u32 tail = vp->srcTypeSelect == SAL_SRC_NONE     ? 1
             : vp->srcTypeSelect == SAL_SRC_LINEAR ? 2
                                                   : POLYPHASE_TAPS;
  int voiceDone = state->tail >= tail;

#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
  if (vp->filter.on) {
    s32 yn = filterState[voiceIdx];
    for (int i = 0; i < nSamples; ++i) {
      yn = ((s32)vp->filter.coefA * voiceDecodeBuf[i] + (s32)vp->filter.coefB * yn) >> 15;
      voiceDecodeBuf[i] = yn;
    }
    filterState[voiceIdx] = yn;
  }
#endif

  applyITD(vp, state, nSamples, frameOffset);
  const s16 volStart[BUS_CHANNELS] = {vp->lastVolL,  vp->lastVolR,  vp->lastVolS,  vp->lastVolLa, vp->lastVolRa,
                                      vp->lastVolSa, vp->lastVolLb, vp->lastVolRb, vp->lastVolSb};
  const s16 volEnd[BUS_CHANNELS] = {vp->volL,  vp->volR,  vp->volS,  vp->volLa, vp->volRa,
                                    vp->volSa, vp->volLb, vp->volRb, vp->volSb};
  for (u32 channel = 0; channel < BUS_CHANNELS; ++channel) {
    s32 *bus = buses[channel / 3];
    const u32 side = channel % 3;
    // the delay between the ears is for left and right alone
    const s32 *source = side == 2 ? voiceDecodeBuf : itdOutput[side];
    lastContribution[voiceIdx][channel] =
        mixRampChannel(bus ? bus + side * SAL_SAMPLES_PER_FRAME + frameOffset : NULL, source, nSamples, volStart[channel],
                       volEnd[channel], adsrStart, adsrEnd, frameOffset);
  }

#ifdef PORT_AURORA
  if (TRACE_AUDIO && synthVoice[voiceIdx].fxFlag &&
      (!TRACED_FX[voiceIdx] || cycleTick % 1000 == 0)) {
    const s32 LEFT = lastContribution[voiceIdx][0];
    const s32 RIGHT = lastContribution[voiceIdx][1];
    if (LEFT || RIGHT) {
      const u32 ID = vidGetPublicId(synthVoice[voiceIdx].id);
      if (ID != SND_ID_ERROR) {
        fprintf(stderr, "fepor: effect pcm %llu %x %d %d\n",
                (unsigned long long)cycleTick, ID, LEFT, RIGHT);
        TRACED_FX[voiceIdx] = true;
      }
    }
  }
#endif
  for (u32 channel = 0; channel < 2; ++channel)
    lastContribution[voiceIdx][BUS_CHANNELS + channel] = mixRampChannel(
        rearMain[vp->studio][salFrame][channel] + frameOffset, itdOutput[channel], nSamples,
        vp->lastVolRear[channel], vp->volRear[channel], adsrStart, adsrEnd, frameOffset);
  return voiceDone;
}

// where the previous cycle began and how many frames it had
static u64 previousCycleTick(void) { return cycleTick >= SAL_SUBFRAMES ? cycleTick - SAL_SUBFRAMES : 0; }

static u32 previousCycleFrames(void) {
  const u32 rate = salPCMixRate();
  return cycleTick ? (u32)(salPCBoundary(cycleTick, rate) - salPCBoundary(previousCycleTick(), rate)) : cycleFrames;
}

// the volumes a voice has now are where its next ramp starts
static void holdVolumes(DSPvoice *vp) {
  vp->lastVolL = vp->volL;
  vp->lastVolR = vp->volR;
  vp->lastVolS = vp->volS;
  vp->lastVolLa = vp->volLa;
  vp->lastVolRa = vp->volRa;
  vp->lastVolSa = vp->volSa;
  vp->lastVolLb = vp->volLb;
  vp->lastVolRb = vp->volRb;
  vp->lastVolSb = vp->volSb;
  vp->lastVolRear[0] = vp->volRear[0];
  vp->lastVolRear[1] = vp->volRear[1];
}

// sets up a voice that starts in this cycle, as salBuildCommandList does. false when it has nothing to play
static bool startVoice(DSPvoice *vp, u32 voiceIdx) {
  if (adsrSetup(&vp->adsr) != 0) {
    salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
    salDeactivateVoice(vp);
    return false;
  }

#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
  vp->virtualSampleID = UINT32_MAX;
  if (salPCIsVirtualSample(vp->smp_info.compType)) {
    vp->vSampleInfo.loopBufferAddr = NULL;
    vp->vSampleInfo.loopBufferLength = 0;
    vp->vSampleInfo.inLoopBuffer = 0;
    vp->virtualSampleID = salSynthSendMessage(vp, HW_MESSAGE_VIRTUAL_SAMPLE_START);
    if (!vp->vSampleInfo.loopBufferAddr || !vp->vSampleInfo.loopBufferLength) {
      salSynthSendMessage(vp, HW_MESSAGE_VOICE_KILL);
      salDeactivateVoice(vp);
      return false;
    }
  }
#endif
  holdVolumes(vp);

  VoiceResamplerState *native = &voiceResampler[voiceIdx];
  memset(native, 0, sizeof(*native));
#ifdef PORT_AURORA
  TRACED_FX[voiceIdx] = false;
#endif
  native->itdDelay[0] = itdTarget(vp, 0);
  native->itdDelay[1] = itdTarget(vp, 1);
  if (!salPCInitReader(&native->reader, &vp->smp_info)) {
    salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
    salDeactivateVoice(vp);
    return false;
  }
  vp->playInfo.posHi = native->reader.position;
  vp->playInfo.posLo = 0;
  vp->playInfo.pitch = 0;
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
  filterState[voiceIdx] = 0;
#endif
  return true;
}

// renders a voice from a subframe on to the end of the cycle, or to where it ends
static void renderVoiceCycle(DSPvoice *vp, s32 *const buses[3], u32 voiceIdx, u8 mixStart) {
  for (u8 subframe = mixStart; subframe < SAL_SUBFRAMES; ++subframe) {
    renderOffset = segmentOffset[subframe];
    if ((vp->changed[subframe] & CHANGED_BREAK) != 0) {
      vp->postBreak = 1;
      salDeactivateVoice(vp);
      return;
    }
    if (vp->postBreak == 0) {
      if ((vp->changed[subframe] & CHANGED_RELEASE) != 0) {
        adsrRelease(&vp->adsr);
      }
      if ((vp->changed[subframe] & CHANGED_PITCH) != 0)
        vp->playInfo.pitch = vp->pitch[subframe];
    }

    if ((vp->changed[subframe] & CHANGED_ADSR) != 0) {
      if (adsrSetup(&vp->adsr) != 0) {
        salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
        salDeactivateVoice(vp);
        return;
      }
    }

    u16 adsrStart = 0;
    u16 adsrDelta = 0;
    u32 adsrDone = adsrHandle(&vp->adsr, &adsrStart, &adsrDelta);
    int sampleOffset = segmentOffset[subframe];
    int sampleCount = segmentOffset[subframe + 1] - sampleOffset;
    u16 adsrEnd = CLAMP(vp->adsr.currentVolume >> 16, 0, 0x7fff);

    int sampleDone =
        renderVoiceSegment(vp, buses, voiceIdx, sampleOffset, sampleCount, adsrStart, adsrEnd);
    renderOffset = segmentOffset[subframe + 1];
    if (sampleDone || adsrDone) {
      salSynthSendMessage(vp, HW_MESSAGE_SAMPLE_END);
      salDeactivateVoice(vp);
      return;
    }
  }
}

static void renderVoice(DSPstudioinfo *stp, DSPvoice *vp) {
  const u32 voiceIdx = (u32)(vp - dspVoice);
  u8 mixStart = 0;

  /* Breaks end the previous generation. Reusing an active voice carries
   * the break bit into a new startup, which must not release the new note. */
  if (vp->postBreak || (vp->changed[0] & CHANGED_BREAK)) {
    if (vp->state != DSP_VOICE_STATE_STARTING
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 2)
        || vp->startupBreak
#endif
    ) {
      salDeactivateVoice(vp);
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 2)
      vp->startupBreak = 0;
#endif
      return;
    }
    vp->changed[0] &= ~CHANGED_BREAK;
  }

  if (vp->state == DSP_VOICE_STATE_STARTING) {
    if (!startVoice(vp, voiceIdx))
      return;
    mixStart = vp->singleOffset;
    vp->state = DSP_VOICE_STATE_PLAYING;
    renderOffset = segmentOffset[mixStart];
  }

  if (stp->main[salFrame] == NULL)
    return;
  s32 *const buses[3] = {stp->main[salFrame], stp->auxA[salAuxFrame], stp->auxB[salAuxFrame]};
  renderVoiceCycle(vp, buses, voiceIdx, mixStart);
  holdVolumes(vp);
  voiceResampler[voiceIdx].itdDelay[0] = itdTarget(vp, 0);
  voiceResampler[voiceIdx].itdDelay[1] = itdTarget(vp, 1);
}

static void clearStudio(u8 st, DSPstudioinfo *stp) {
  memset(rearMain[st][salFrame], 0, sizeof(rearMain[st][salFrame]));

  /* Clear the current frame buffers only. Previous-frame data feeds studio inputs. */
  if (stp->main[salFrame])
    memset(stp->main[salFrame], 0, SAL_SAMPLES_PER_FRAME * 3 * sizeof(s32));
  if (stp->auxA[salAuxFrame])
    memset(stp->auxA[salAuxFrame], 0, SAL_SAMPLES_PER_FRAME * 3 * sizeof(s32));
  if (stp->auxB[salAuxFrame])
    memset(stp->auxB[salAuxFrame], 0, SAL_SAMPLES_PER_FRAME * 3 * sizeof(s32));
}

// the fading tails of voices that were stopped
static void mixDepop(u8 st, DSPstudioinfo *stp) {
  for (u32 channel = 0; channel < MIX_CHANNELS; ++channel) {
    s32 *buffer = channel < 3   ? stp->main[salFrame]
                  : channel < 6 ? stp->auxA[salAuxFrame]
                                : stp->auxB[salAuxFrame];
    if (channel >= BUS_CHANNELS)
      buffer = rearMain[st][salFrame][channel - BUS_CHANNELS];
    else
      buffer += (channel % 3) * SAL_PC_MAX_FRAMES;
    for (u32 frame = 0; frame < cycleFrames; ++frame) {
      u32 index = (depopCursor + frame) & (DEPOP_RING - 1);
      buffer[frame] += depop[st][channel][index];
      depop[st][channel][index] = 0;
    }
  }
}

// the studios that feed this one, with what they made of the previous cycle
static void mixStudioInputs(u8 st, DSPstudioinfo *stp) {
  if (stp->main[salFrame] == NULL)
    return;
  s32 *studioMain = stp->main[salFrame];
  s32 *auxACur = stp->auxA[salAuxFrame];
  s32 *auxBCur = stp->auxB[salAuxFrame];
  for (u8 inputIdx = 0; inputIdx < stp->numInputs; ++inputIdx) {
    DSPinput *input = &stp->in[inputIdx];
    DSPstudioinfo *srcStudio = &dspStudio[input->studio];
    s32 *srcMain = srcStudio->main[salFrame ^ 1];
    if (srcMain == NULL)
      continue;

    u32 rate = salPCMixRate();
    u64 previousTick = previousCycleTick();
    u32 previousFrames = previousCycleFrames();
    for (u32 channel = 0; channel < 5; ++channel) {
      const s32 *source = channel < 3 ? srcMain + channel * SAL_SAMPLES_PER_FRAME
                                      : rearMain[input->studio][salFrame ^ 1][channel - 3];
      if (previousFrames == cycleFrames && rate % CYCLES_PER_SECOND == 0) {
        memcpy(adaptedWork[channel], source, cycleFrames * sizeof(s32));
      } else {
        salPCConvertStudioCycle(adaptedWork[channel], cycleFrames, rate, cycleTick, source,
                                previousFrames, rate, previousTick,
                                studioHistory[st][inputIdx][channel]);
      }
      u32 base = channel * SAL_SAMPLES_PER_FRAME;
      for (u32 frame = 0; frame < cycleFrames; ++frame) {
        s32 value = adaptedWork[channel][frame];
        if (channel < 3) {
          studioMain[base + frame] += (s32)((s64)value * input->vol >> 15);
        } else {
          rearMain[st][salFrame][channel - 3][frame] += (s32)((s64)value * input->vol >> 15);
          value = (s32)((s64)value * SURROUND_DOWNMIX_GAIN >> 15);
          base = 2 * SAL_PC_MAX_FRAMES;
        }
        auxACur[base + frame] += (s32)((s64)value * input->volA >> 15);
        auxBCur[base + frame] += (s32)((s64)value * input->volB >> 15);
      }
    }
  }
}

/* Legacy callbacks always receive three 160-sample, 32 kHz buffers. The
 * previous cycle is processed, preserving the existing triple rotation. */
static void runEffects(u8 st, DSPstudioinfo *stp) {
  for (u32 bus = 0; bus < 2; ++bus) {
    SND_AUX_CALLBACK callback = bus ? stp->auxBHandler : stp->auxAHandler;
    if (!callback || (bus && stp->type == SND_STUDIO_TYPE_DPL2))
      continue;
    s32 *work = (bus ? stp->auxB : stp->auxA)[(salAuxFrame + 2) % 3];
    u32 rate = salPCMixRate();
    u64 previousTick = previousCycleTick();
    u32 previousFrames = previousCycleFrames();
    for (u32 channel = 0; channel < 3; ++channel) {
      const s32 *source = work + channel * SAL_SAMPLES_PER_FRAME;
      if (rate == EFFECT_RATE)
        memcpy(legacyWork[channel], source, sizeof(legacyWork[channel]));
      else
        salPCConvertCycle(legacyWork[channel], EFFECT_FRAMES, EFFECT_RATE, previousTick, source, previousFrames,
                          rate, previousTick, effectHistory[st][bus][0][channel]);
    }
    SND_AUX_INFO info;
    info.data.bufferUpdate.left = legacyWork[0];
    info.data.bufferUpdate.right = legacyWork[1];
    info.data.bufferUpdate.surround = legacyWork[2];
    callback(SND_AUX_REASON_BUFFERUPDATE, &info, bus ? stp->auxBUser : stp->auxAUser);
    for (u32 channel = 0; channel < 3; ++channel) {
      if (rate == EFFECT_RATE)
        memcpy(adaptedWork[channel], legacyWork[channel], sizeof(legacyWork[channel]));
      else
        salPCConvertCycle(adaptedWork[channel], cycleFrames, rate, cycleTick, legacyWork[channel],
                          EFFECT_FRAMES, EFFECT_RATE, cycleTick, effectHistory[st][bus][1][channel]);
      s32 *main = stp->main[salFrame] + channel * SAL_SAMPLES_PER_FRAME;
      s32 *back = auxReturn[st][bus][channel];
      for (u32 frame = 0; frame < cycleFrames; ++frame) {
        main[frame] += back[frame];
        back[frame] = adaptedWork[channel][frame];
      }
    }
  }
}

static void mixMaster(u8 st, DSPstudioinfo *stp) {
  s32 *studioMain = stp->main[salFrame];
  if (studioMain != NULL) {
    s32 *studioL = studioMain;
    s32 *studioR = studioMain + SAL_SAMPLES_PER_FRAME;
    s32 *studioS = studioMain + SAL_SAMPLES_PER_FRAME * 2;
    mixStudioOutput(studioL, studioR,
                    stp->type == SND_STUDIO_TYPE_DPL2 && salPCChannels() == 2 ? NULL : studioS);
    for (u32 channel = 0; channel < 2; ++channel)
      for (u32 frame = 0; frame < cycleFrames; ++frame)
        mixBufferRear[channel][frame] += rearMain[st][salFrame][channel][frame];
  }

  if (stp->type == SND_STUDIO_TYPE_DPL2 && salPCChannels() == 2) {
    s32 *dpl2Rear = stp->auxB[salAuxFrame];
    if (dpl2Rear != NULL)
      foldStereoToOutput(dpl2Rear, dpl2Rear + SAL_SAMPLES_PER_FRAME);
  }
}

#ifdef PORT_AURORA
static void traceMix(void) {
  if (TRACE_AUDIO && cycleTick % 1000 == 0) {
    extern SEQ_INSTANCE *seqActiveRoot;
    for (const SEQ_INSTANCE *SEQ = seqActiveRoot; SEQ != NULL; SEQ = SEQ->next) {
      unsigned AUDIBLE = 0;
      for (u32 i = 0; i < salNumVoices; ++i) {
        if (dspVoice[i].state == DSP_VOICE_STATE_PLAYING && !synthVoice[i].fxFlag &&
            synthVoice[i].midiSet == SEQ->index &&
            (lastContribution[i][0] != 0 || lastContribution[i][1] != 0)) {
          ++AUDIBLE;
        }
      }
      fprintf(stderr, "fepor: music tick %llu %x %u %u\n", (unsigned long long)cycleTick,
              SEQ->publicId, (unsigned)SEQ->section[0].loopCnt, AUDIBLE);
    }
  }
  if (TRACE_AUDIO) {
    // the most voices at once. the console has time for about 40 and cuts the lowest priorities off
    static u32 MOST;
    u32 COUNT = 0;
    for (u32 i = 0; i < salNumVoices; ++i)
      COUNT += dspVoice[i].state == DSP_VOICE_STATE_PLAYING;
    if (COUNT > MOST) {
      MOST = COUNT;
      fprintf(stderr, "fepor: most voices %u %llu\n", MOST, (unsigned long long)cycleTick);
    }
  }
}
#endif

static void writeOutput(s16 *dest) {
  u32 channels = salPCChannels();
  for (u32 i = 0; i < cycleFrames; ++i) {
    s16 *frame = dest + i * channels;
    frame[0] = clamp16(mixBufferL[i]);
    frame[1] = clamp16(mixBufferR[i]);
    if (channels > 2) {
      u32 rear = channels == 4 ? 2 : 4;
      s32 left = mixBufferRear[0][i], right = mixBufferRear[1][i];
      if (channels >= 6)
        frame[2] = frame[3] = 0;
      if (channels == 8) {
        left = (s32)((s64)left * SURROUND_DOWNMIX_GAIN >> 15);
        right = (s32)((s64)right * SURROUND_DOWNMIX_GAIN >> 15);
        frame[6] = clamp16(left);
        frame[7] = clamp16(right);
      }
      frame[rear] = clamp16(left);
      frame[rear + 1] = clamp16(right);
    }
  }
}

void salCtrlDsp(s16 *dest) {
  renderOffset = 0;
#ifdef PORT_AURORA
  beginGroupGains();
#endif
  memset(mixBufferL, 0, sizeof(mixBufferL));
  memset(mixBufferR, 0, sizeof(mixBufferR));
  memset(mixBufferRear, 0, sizeof(mixBufferRear));

  for (u8 st = 0; st < salMaxStudioNum; ++st) {
    DSPstudioinfo *stp = &dspStudio[st];
    if (stp->state != DSP_STUDIO_STATE_ACTIVE)
      continue;
    clearStudio(st, stp);
    for (DSPvoice *vp = stp->voiceRoot; vp != NULL;) {
      renderOffset = 0;
      DSPvoice *nextVp = vp->next; /* save in case voice is deactivated */
      if (vp->state != DSP_VOICE_STATE_INACTIVE)
        renderVoice(stp, vp);
      vp = nextVp;
    }
    mixDepop(st, stp);
    mixStudioInputs(st, stp);
    runEffects(st, stp);
    if (stp->isMaster)
      mixMaster(st, stp);
  }

#ifdef PORT_AURORA
  traceMix();
#endif
  depopCursor = (depopCursor + cycleFrames) & (DEPOP_RING - 1);
  renderOffset = 0;
  if (dest)
    writeOutput(dest);
}

bool salInitAi(SND_SOME_CALLBACK callback, u32 flags, u32 *outFreq) {
  (void)flags;
  salPCResetOutput(callback);
#ifdef PORT_AURORA
  TRACE_AUDIO = getenv("FEPOR_AUDIO_TRACE") != NULL;
  groupStarted = false;
#endif
  memset(voiceResampler, 0, sizeof(voiceResampler));
  memset(lastContribution, 0, sizeof(lastContribution));
  memset(depop, 0, sizeof(depop));
  depopCursor = renderOffset = 0;
  initResampleTables();
  synthInfo.numSamples = 32;
  *outFreq = salPCMixRate();
  return true;
}

bool salInitDsp(u32 flags) {
  (void)flags;
  return true;
}
bool salExitDsp(void) { return true; }
void salStartDsp(u16 *cmdList) { (void)cmdList; }

#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 1)
bool salInitDspCtrl(u8 voices, u8 studios, u32 dpl2) {
#else
bool salInitDspCtrl(u8 voices, u32 dpl2) {
  u8 studios = SAL_MAX_STUDIONUM;
#endif
  salNumVoices = voices;
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 1)
  salMaxStudioNum = studios;
#endif
  memset(dspStudio, 0, sizeof(dspStudio));
  dspVoice = salMalloc(voices * sizeof(*dspVoice));
  if (!dspVoice)
    return false;
  memset(dspVoice, 0, voices * sizeof(*dspVoice));
  for (u32 i = 0; i < voices; ++i) {
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
    dspVoice[i].virtualSampleID = 0xffffffff;
#endif
    memset(&dspVoice[i].lastUpdate, 0xff, sizeof(dspVoice[i].lastUpdate));
  }
  for (u32 i = 0; i < studios; ++i) {
    DSPstudioinfo *studio = &dspStudio[i];
    studio->main[0] = salMalloc(SAL_PC_STUDIO_BYTES);
    if (!studio->main[0]) {
      salExitDspCtrl();
      return false;
    }
    memset(studio->main[0], 0, SAL_PC_STUDIO_BYTES);
    studio->main[1] = studio->main[0] + 3 * SAL_SAMPLES_PER_FRAME;
    for (u32 j = 0; j < 3; ++j) {
      studio->auxA[j] = studio->main[0] + (2 + j) * 3 * SAL_SAMPLES_PER_FRAME;
      studio->auxB[j] = studio->main[0] + (5 + j) * 3 * SAL_SAMPLES_PER_FRAME;
    }
  }
  salActivateStudio(0, 1, dpl2 ? SND_STUDIO_TYPE_DPL2 : SND_STUDIO_TYPE_STD);
  return true;
}

bool salExitDspCtrl(void) {
  for (u32 i = 0; i < salMaxStudioNum; ++i) {
    if (dspStudio[i].main[0])
      salFree(dspStudio[i].main[0]);
  }
  memset(dspStudio, 0, sizeof(dspStudio));
  if (dspVoice)
    salFree(dspVoice);
  dspVoice = NULL;
  return true;
}

/* The native renderer owns studio storage and rate-adapter history. Keep the
 * shared sal* boundary, with each backend defining its own implementation. */
void salActivateStudio(u8 studio, u32 isMaster, SND_STUDIO_TYPE type) {
  DSPstudioinfo *state = &dspStudio[studio];
  memset(state->main[0], 0, SAL_PC_STUDIO_BYTES);
  resetStudioHistory(studio);
  memset(rearMain[studio], 0, sizeof(rearMain[studio]));
  memset(depop[studio], 0, sizeof(depop[studio]));
  state->voiceRoot = NULL;
  state->alienVoiceRoot = NULL;
  state->state = DSP_STUDIO_STATE_ACTIVE;
  state->isMaster = isMaster;
  state->numInputs = 0;
  state->type = type;
  state->auxAHandler = state->auxBHandler = NULL;
  state->auxAUser = state->auxBUser = NULL;
}

/* Hardware HRTF storage is not used by the native panner. */
void salInitHRTFBuffer(void) {}

/* Native teardown also retires virtual instances, including voice stealing and
 * explicit hwOff. Unlink first so a STOP callback can safely reenter APIs. */
void salDeactivateVoice(DSPvoice *voice) {
  if (voice->state == DSP_VOICE_STATE_INACTIVE)
    return;
  retireContribution(voice);
  if (voice->prev)
    voice->prev->next = voice->next;
  else
    dspStudio[voice->studio].voiceRoot = voice->next;
  if (voice->next)
    voice->next->prev = voice->prev;
  voice->state = DSP_VOICE_STATE_INACTIVE;
#if MUSY_VERSION >= MUSY_VERSION_CHECK(1, 5, 3)
  if (voice->virtualSampleID != UINT32_MAX) {
    salSynthSendMessage(voice, HW_MESSAGE_VIRTUAL_SAMPLE_END);
    voice->virtualSampleID = UINT32_MAX;
  }
#endif
  voice->vSampleInfo.inLoopBuffer = 0;
}

void salReconnectVoice(DSPvoice *voice, u8 studio) {
  if (voice->studio == studio)
    return;
  if (voice->state != DSP_VOICE_STATE_INACTIVE) {
    if (voice->state == DSP_VOICE_STATE_PLAYING) {
      /* The old studio owns its detached tail. The live decoder, envelope and
       * virtual instance continue in the new studio with a 5 ms gain ramp. */
      retireContribution(voice);
      voice->lastVolL = voice->lastVolR = voice->lastVolS = 0;
      voice->lastVolLa = voice->lastVolRa = voice->lastVolSa = 0;
      voice->lastVolLb = voice->lastVolRb = voice->lastVolSb = 0;
      voice->lastVolRear[0] = voice->lastVolRear[1] = 0;
    }
    if (voice->prev)
      voice->prev->next = voice->next;
    else
      dspStudio[voice->studio].voiceRoot = voice->next;
    if (voice->next)
      voice->next->prev = voice->prev;
    voice->next = dspStudio[studio].voiceRoot;
    if (voice->next)
      voice->next->prev = voice;
    voice->prev = NULL;
    dspStudio[studio].voiceRoot = voice;
  }
  voice->studio = studio;
}
