// plays a list of sounds one by one, see include/game/port_sound_list.h
#include "m2c/m2c_prelude.h"

#include "game/port_audio.h"
#include "game/port_sound_list.h"
#include "game/proto/sound_functions.h"
#include "game/proto/sound.h"
#include "game/proto/sound_manager.h"
#include "game/sound/sound_slots.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

// the sound library's clock, 256 steps per millisecond of sound made
extern "C" u64 synthRealTime;
// the game sweeps two sequencer controls of every song from boot on (SndSequencesTick): the step per retrace and where it is
extern "C" s16 lbl_803750D8;
extern "C" s16 lbl_80375AB8;

namespace {

struct Row {
  std::string KIND;    // sfx, or bgm for the streams and songs of the music slots
  std::string LABEL;
  int GROUP;           // sample group of the magic bank, 0 when the label's group is always loaded
  int VOLUME;          // sfx: percent, bgm: fade in time
  unsigned LIMIT;      // milliseconds until the sound is stopped
  unsigned GAP;        // milliseconds of silence after it
  int FADE = 0;        // milliseconds the stop of a bgm takes, may be left out
};

enum class Step { OFF, NEXT, LOADING, PLAYING, SILENCE };

std::vector<Row> ROWS;
size_t AT;
Step NOW = Step::OFF;
u64 SINCE;
int SLOT;
int GROUP_LOADED;
bool FADING;

u64 sound_ms() { return synthRealTime >> 8; }

void enter(Step NEXT) {
  NOW = NEXT;
  SINCE = sound_ms();
}

bool playing(const Row &R) {
  if (SLOT < 0) return false;
  return ((R.KIND == "bgm" ? BGM_SLOTS[SLOT] : SFX_SLOTS[SLOT]).FLAGS & 1) != 0;
}

}  // namespace

int fepor_sound_list_start(void) {
  const char *PATH = std::getenv("FEPOR_SOUND_LIST");
  if (!PATH || !*PATH) return 0;
  std::ifstream FILE(PATH);
  std::string LINE;
  while (std::getline(FILE, LINE)) {
    Row R;
    std::istringstream TEXT(LINE);
    if (TEXT >> R.KIND >> R.LABEL >> R.GROUP >> R.VOLUME >> R.LIMIT >> R.GAP) {
      if (!(TEXT >> R.FADE)) R.FADE = 0;
      ROWS.push_back(R);
    }
  }
  BGMStopAll(0);
  ENVStopAll(0);
  // held still, or a song would depend on when it starts
  lbl_803750D8 = 0;
  lbl_80375AB8 = 0;
  enter(Step::SILENCE);
  return !ROWS.empty();
}

int fepor_sound_list_poll(void) {
  if (NOW == Step::OFF) return 0;
  const u64 PASSED = sound_ms() - SINCE;
  if (NOW == Step::SILENCE && PASSED >= (AT == 0 ? 3000 : ROWS[AT - 1].GAP)) {
    if (AT == ROWS.size()) {
      NOW = Step::OFF;
      return 1;
    }
    const int GROUP = ROWS[AT].GROUP;
    if (GROUP == 0 || GROUP == GROUP_LOADED) {
      NOW = Step::NEXT;
    } else {
      UnitSoundsUnload();
      UnitSoundsLoad(static_cast<u8>(GROUP));
      GROUP_LOADED = GROUP;
      enter(Step::LOADING);
      return 0;
    }
  }
  if (NOW == Step::LOADING && PASSED >= 1000 && SndGroupIsLoaded(0)) NOW = Step::NEXT;
  if (NOW == Step::NEXT) {
    Row &R = ROWS[AT];
    SLOT = R.KIND == "bgm" ? BGMPlay(R.LABEL.data(), R.VOLUME) : SFXPlay(R.LABEL.c_str(), R.VOLUME);
    enter(Step::PLAYING);
    std::printf("fepor: sound row %zu %s slot %d ms %llu\n", AT, R.LABEL.c_str(), SLOT, static_cast<unsigned long long>(SINCE));
    return 0;
  }
  if (NOW == Step::PLAYING && !FADING && ROWS[AT].FADE > 0 && PASSED >= ROWS[AT].LIMIT) {
    BGMStopAll(ROWS[AT].FADE);
    FADING = true;
    return 0;
  }
  if (NOW == Step::PLAYING && (!playing(ROWS[AT]) || (!FADING && PASSED >= ROWS[AT].LIMIT))) {
    FADING = false;
    if (playing(ROWS[AT])) {
      if (ROWS[AT].KIND == "bgm") {
        BGMStopAll(0);
      } else {
        SFXStop(static_cast<s8>(SLOT), 0);
      }
    }
    std::printf("fepor: sound end %zu ms %llu\n", AT, static_cast<unsigned long long>(sound_ms()));
    AT++;
    enter(Step::SILENCE);
  }
  return 0;
}

void fepor_sound_trace(const char *WHAT, const char *LABEL, int FIRST, int SECOND) {
  static const bool TRACE = std::getenv("FEPOR_AUDIO_TRACE") != nullptr;
  if (!TRACE) return;
  if (std::strcmp(WHAT, "pan") == 0) {
    // the game sets the side of every placed sound each frame, only a change is worth a line
    static int LAST[40];
    if (FIRST < 0 || FIRST >= 40 || LAST[FIRST] == SECOND + 1) return;
    LAST[FIRST] = SECOND + 1;
  }
  std::fprintf(stderr, "fepor: sound call %s %s %d %d %llu\n", WHAT, LABEL ? LABEL : "-", FIRST, SECOND,
               static_cast<unsigned long long>(synthRealTime >> 8));
}
