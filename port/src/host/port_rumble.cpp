#include "game/port_rumble.h"

#include "game/port_pad_bench.h"
#include "port_button_icons.hpp"
#include "port_controls.hpp"

#include <dolphin/pad.h>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_timer.h>

#include <cstdint>

// see include/game/port_rumble.h

namespace {

// a pad read of the PAL game, and what a pulse may last longer before it is ended from outside
constexpr int READ_MS = 20;
constexpr int SPARE_MS = 80;

SDL_TimerID TIMER;

// on SDL's timer thread, so it also comes while the game loads, waits for a shader or has crashed
Uint32 SDLCALL end_pulse(void *DATA, SDL_TimerID, Uint32) {
  if (SDL_Gamepad *GAMEPAD = SDL_GetGamepadFromID(static_cast<SDL_JoystickID>(reinterpret_cast<uintptr_t>(DATA)))) {
    SDL_RumbleGamepad(GAMEPAD, 0, 0, 0);
  }
  return 0;
}

// FEPOR_TEST_RUMBLE_PLAIN=1 leaves the motor to the game and Aurora alone, as it was
bool plain() {
  static const bool PLAIN = SDL_getenv("FEPOR_TEST_RUMBLE_PLAIN") != nullptr;
  return PLAIN;
}

void forget_timer() {
  if (TIMER) SDL_RemoveTimer(TIMER);
  TIMER = 0;
}

} // namespace

extern "C" int fepor_rumble_wanted(void) {
  if (plain()) return 1;
  return fepor_icons::pad_in_use() && (fepor_bench_on() || SDL_GetKeyboardFocus() != nullptr);
}

extern "C" void fepor_rumble_started(int READS) {
  SDL_Gamepad *GAMEPAD = fepor_controls::port_gamepad();
  if (!GAMEPAD || plain()) return;
  // Aurora starts the motor without an end. the same strength again only gives SDL the time to end it, which it also needs to stop a
  // controller that is closed while it rumbles. an adapter has one strength
  u16 LOW, HIGH;
  if (!PADGetRumbleIntensity(0, &LOW, &HIGH)) LOW = HIGH = 1;
  const Uint32 MS = static_cast<Uint32>(READS * READ_MS + SPARE_MS);
  SDL_RumbleGamepad(GAMEPAD, LOW, HIGH, MS);
  forget_timer();
  TIMER = SDL_AddTimer(MS, end_pulse, reinterpret_cast<void *>(static_cast<uintptr_t>(SDL_GetGamepadID(GAMEPAD))));
}

extern "C" int fepor_rumble_stop(void) {
  if (plain()) return 0;
  const bool RUNNING = TIMER != 0;
  forget_timer();
  int COUNT = 0;
  SDL_JoystickID *LIST = SDL_GetGamepads(&COUNT);
  for (int i = 0; LIST && i < COUNT; i++) {
    // only an open one can rumble. SDL sends nothing to a motor that already stands still
    if (SDL_Gamepad *GAMEPAD = SDL_GetGamepadFromID(LIST[i])) SDL_RumbleGamepad(GAMEPAD, 0, 0, 0);
  }
  SDL_free(LIST);
  return RUNNING;
}
