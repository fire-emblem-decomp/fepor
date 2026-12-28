#include "game/port_pad_bench.h"

#include "game/port_clock.h"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_joystick.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_timer.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

// the virtual controllers of the controller cases, see include/game/port_pad_bench.h

namespace {

struct Kind {
  const char *NAME;
  Uint16 VID;
  Uint16 PID;
  const char *TITLE;
};
const Kind KINDS[] = {
    // not an Xbox 360 pad, which a real one on the desk of whoever runs the test may be
    {"xbox", 0x045e, 0x02ea, "bench Xbox One S controller"},
    {"ps4", 0x054c, 0x09cc, "bench PS4 controller"},         {"ps5", 0x054c, 0x0ce6, "bench PS5 controller"},
    {"switch", 0x057e, 0x2009, "bench Switch Pro controller"}, {"gamecube", 0x057e, 0x0337, "bench GameCube adapter"},
    {"unknown", 0x1234, 0x5678, "bench pad"},
};
const char *const BUTTONS[] = {"south", "east", "west", "north", "back", "guide", "start", "lstick", "rstick",
                               "lshoulder", "rshoulder", "dpad_up", "dpad_down", "dpad_left", "dpad_right"};
const char *const AXES[] = {"leftx", "lefty", "rightx", "righty", "ltrigger", "rtrigger"};

struct Pad {
  const Kind *KIND = nullptr;
  SDL_JoystickID ID = 0;
  bool RUNNING = false;
  unsigned long long TICK0 = 0;
  Uint64 MS0 = 0;
};
constexpr int PADS = 4;
Pad PAD[PADS];
bool ON;
int USED;
unsigned int LAST_MASK;
struct Flap {
  int INDEX = 0;
  std::string KIND;
  unsigned long long EVERY = 0;
  unsigned long long NEXT = 0;
};
Flap FLAP;
// SDL calls the motors from the thread that rumbles, which a timer's is too
std::mutex MOTOR_LOCK;
FeporBenchRumble MOTORS;

bool SDLCALL on_rumble(void *DATA, Uint16 LOW, Uint16 HIGH) {
  const int INDEX = static_cast<int>(reinterpret_cast<intptr_t>(DATA));
  const std::lock_guard<std::mutex> HOLD(MOTOR_LOCK);
  Pad &P = PAD[INDEX];
  const unsigned long long TICK = fepor_tick_count();
  const Uint64 MS = SDL_GetTicks();
  // an adapter's soft stop is a 1 in the second number
  const bool RUN = P.KIND && P.KIND->PID == 0x0337 ? LOW != 0 : LOW != 0 || HIGH != 0;
  if (RUN && !P.RUNNING) {
    P.TICK0 = TICK;
    P.MS0 = MS;
    MOTORS.STARTS++;
    MOTORS.RUNNING++;
  } else if (!RUN && P.RUNNING) {
    MOTORS.STOPS++;
    MOTORS.RUNNING--;
    MOTORS.LONGEST_TICKS = std::max(MOTORS.LONGEST_TICKS, static_cast<unsigned int>(TICK - P.TICK0));
    MOTORS.LONGEST_MS = std::max(MOTORS.LONGEST_MS, static_cast<unsigned int>(MS - P.MS0));
  }
  if (RUN) {
    MOTORS.LOW = LOW;
    MOTORS.HIGH = HIGH;
  }
  P.RUNNING = RUN;
  std::printf("fepor: bench rumble pad %d low %u high %u tick %llu ms %llu\n", INDEX + 1, LOW, HIGH, TICK, static_cast<unsigned long long>(MS));
  return true;
}

int index_of(const char *const *TABLE, int COUNT, const std::string &NAME) {
  for (int i = 0; i < COUNT; i++) {
    if (NAME == TABLE[i]) return i;
  }
  return -1;
}

bool plug(int INDEX, const std::string &NAME) {
  Pad &P = PAD[INDEX];
  if (P.ID) return false;
  const auto FOUND = std::find_if(std::begin(KINDS), std::end(KINDS), [&](const Kind &K) { return NAME == K.NAME; });
  if (FOUND == std::end(KINDS)) return false;
  P.KIND = FOUND;
  SDL_VirtualJoystickDesc DESC;
  SDL_INIT_INTERFACE(&DESC);
  DESC.type = SDL_JOYSTICK_TYPE_GAMEPAD;
  DESC.vendor_id = FOUND->VID;
  DESC.product_id = FOUND->PID;
  DESC.naxes = SDL_GAMEPAD_AXIS_COUNT;
  DESC.nbuttons = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1;
  DESC.button_mask = (1u << (SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1)) - 1;
  DESC.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1;
  DESC.name = FOUND->TITLE;
  DESC.userdata = reinterpret_cast<void *>(static_cast<intptr_t>(INDEX));
  DESC.Rumble = on_rumble;
  P.ID = SDL_AttachVirtualJoystick(&DESC);
  if (!P.ID) std::fprintf(stderr, "fepor: cannot plug in the bench controller: %s\n", SDL_GetError());
  else std::printf("fepor: bench pad %d plugged in, %s\n", INDEX + 1, FOUND->NAME);
  return P.ID != 0;
}

bool pull(int INDEX) {
  Pad &P = PAD[INDEX];
  if (!P.ID) return false;
  SDL_DetachVirtualJoystick(P.ID);
  std::printf("fepor: bench pad %d pulled\n", INDEX + 1);
  P.ID = 0;
  const std::lock_guard<std::mutex> HOLD(MOTOR_LOCK);
  // a pulled controller has no power
  if (P.RUNNING) MOTORS.RUNNING--;
  P.RUNNING = false;
  return true;
}

bool set_button(int INDEX, int BUTTON, bool DOWN) {
  SDL_Joystick *STICK = PAD[INDEX].ID ? SDL_GetJoystickFromID(PAD[INDEX].ID) : nullptr;
  return STICK && BUTTON >= 0 && SDL_SetJoystickVirtualButton(STICK, BUTTON, DOWN);
}

bool set_axis(int INDEX, int AXIS, int VALUE) {
  SDL_Joystick *STICK = PAD[INDEX].ID ? SDL_GetJoystickFromID(PAD[INDEX].ID) : nullptr;
  if (!STICK || AXIS < 0) return false;
  // a trigger rests at the lowest value of its axis
  if (AXIS >= SDL_GAMEPAD_AXIS_LEFT_TRIGGER) VALUE = VALUE * 2 - 32768;
  return SDL_SetJoystickVirtualAxis(STICK, AXIS, static_cast<Sint16>(std::clamp(VALUE, -32768, 32767)));
}

} // namespace

extern "C" int fepor_bench_init(const char *VALUE) {
  std::stringstream LIST(VALUE ? VALUE : "");
  std::string ITEM;
  if (!std::getline(LIST, ITEM, ':') || ITEM != "bench") return 0;
  ON = true;
  std::string ONLY;
  for (const Kind &K : KINDS) {
    char ENTRY[24];
    std::snprintf(ENTRY, sizeof(ENTRY), "%s0x%04x/0x%04x", ONLY.empty() ? "" : ",", K.VID, K.PID);
    ONLY += ENTRY;
  }
  SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT, ONLY.c_str());
  // a test window has no focus
  SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
  if (!SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD)) {
    std::fprintf(stderr, "fepor: cannot start the controller subsystem: %s\n", SDL_GetError());
  }
  for (int i = 0; i < PADS && std::getline(LIST, ITEM, ':'); i++) plug(i, ITEM);
  return 1;
}

extern "C" int fepor_bench_on(void) { return ON; }

extern "C" int fepor_bench_step(const char *NAME, int *OK) {
  std::vector<std::string> WORDS;
  std::stringstream LIST(NAME);
  std::string ITEM;
  while (std::getline(LIST, ITEM, ':')) WORDS.push_back(ITEM);
  if (WORDS.empty() || WORDS[0].rfind("ct2-", 0) != 0) return 0;
  WORDS.resize(4);
  *OK = 0;
  const int INDEX = std::atoi(WORDS[1].c_str()) - 1;
  if (!ON || INDEX < 0 || INDEX >= PADS) return 1;
  const std::string WHAT = WORDS[0].substr(4);
  if (WHAT == "plug") *OK = plug(INDEX, WORDS[2]);
  else if (WHAT == "pull") *OK = pull(INDEX);
  else if (WHAT == "down" || WHAT == "up") *OK = set_button(INDEX, index_of(BUTTONS, SDL_arraysize(BUTTONS), WORDS[2]), WHAT == "down");
  else if (WHAT == "axis") *OK = set_axis(INDEX, index_of(AXES, SDL_arraysize(AXES), WORDS[2]), std::atoi(WORDS[3].c_str()));
  else if (WHAT == "flap") {
    FLAP = {INDEX, WORDS[2], std::strtoull(WORDS[3].c_str(), nullptr, 10), fepor_tick_count()};
    *OK = 1;
  } else if (WHAT == "key") {
    std::replace(WORDS[2].begin(), WORDS[2].end(), '_', ' ');
    *OK = 1;
    for (const bool DOWN : {true, false}) {
      SDL_Event EVENT;
      SDL_zero(EVENT);
      EVENT.type = DOWN ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
      EVENT.key.scancode = SDL_GetScancodeFromName(WORDS[2].c_str());
      EVENT.key.key = SDL_GetKeyFromScancode(EVENT.key.scancode, SDL_KMOD_NONE, false);
      EVENT.key.down = DOWN;
      if (EVENT.key.scancode == SDL_SCANCODE_UNKNOWN || !SDL_PushEvent(&EVENT)) *OK = 0;
    }
  } else if (WHAT == "use") {
    USED = INDEX;
    LAST_MASK = 0;
    *OK = 1;
  }
  return 1;
}

extern "C" void fepor_bench_tick(void) {
  if (!FLAP.EVERY || fepor_tick_count() < FLAP.NEXT) return;
  FLAP.NEXT += FLAP.EVERY;
  if (PAD[FLAP.INDEX].ID) pull(FLAP.INDEX);
  else plug(FLAP.INDEX, FLAP.KIND);
}

// where a controller has the button of each GameCube bit, by what the button does. a wrong default of the port fails the case
extern "C" void fepor_bench_buttons(unsigned int MASK) {
  const bool SWITCH = PAD[USED].KIND && std::string(PAD[USED].KIND->NAME) == "switch";
  const struct {
    unsigned int BIT;
    int BUTTON;
  } FACES[] = {{0x100, SWITCH ? 1 : 0}, {0x200, SWITCH ? 0 : 1}, {0x400, SWITCH ? 3 : 2}, {0x800, SWITCH ? 2 : 3},
               {0x1000, SDL_GAMEPAD_BUTTON_START}, {0x10, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER}, {8, SDL_GAMEPAD_BUTTON_DPAD_UP},
               {4, SDL_GAMEPAD_BUTTON_DPAD_DOWN}, {1, SDL_GAMEPAD_BUTTON_DPAD_LEFT}, {2, SDL_GAMEPAD_BUTTON_DPAD_RIGHT}};
  const unsigned int CHANGED = MASK ^ LAST_MASK;
  for (const auto &F : FACES) {
    if (CHANGED & F.BIT) set_button(USED, F.BUTTON, (MASK & F.BIT) != 0);
  }
  if (CHANGED & 0x40) set_axis(USED, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, MASK & 0x40 ? 32767 : 0);
  if (CHANGED & 0x20) set_axis(USED, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, MASK & 0x20 ? 32767 : 0);
  LAST_MASK = MASK;
}

extern "C" void fepor_bench_rumble(FeporBenchRumble *OUT) {
  const std::lock_guard<std::mutex> HOLD(MOTOR_LOCK);
  *OUT = MOTORS;
}
