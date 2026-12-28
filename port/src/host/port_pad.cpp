#include "game/port_pad.h"

#include "game/port_rumble.h"
#include "port_controls.hpp"

#include <aurora/input.hpp>
#include <aurora/pad.hpp>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>

// see include/game/port_pad.h

namespace pad = aurora::pad;
namespace input = aurora::input;

namespace {

// --- the range of a stick ---

// a full push of a GameCube stick along one axis, and of Aurora's
constexpr int CONSOLE_FULL = 100;
constexpr int HOST_FULL = 127;

// ClampStick of the SDK for a stick of today
void clamp_stick(s8 *PX, s8 *PY, int MOST, int CORNER, int LEAST) {
  const auto console = [LEAST](int V) {
    V = std::abs(V) * CONSOLE_FULL / HOST_FULL;
    return V <= LEAST ? 0 : V - LEAST;
  };
  int X = console(*PX), Y = console(*PY);
  const int MAJOR = X >= Y ? X : Y, MINOR = X >= Y ? Y : X;
  // the gate is an octagon with its corners at MOST on the axes and at CORNER on the diagonals
  const int D = CORNER * MAJOR + (MOST - CORNER) * MINOR;
  if (CORNER * MOST < D) {
    X = CORNER * MOST * X / D;
    Y = CORNER * MOST * Y / D;
  }
  *PX = static_cast<s8>(*PX < 0 ? -X : X);
  *PY = static_cast<s8>(*PY < 0 ? -Y : Y);
}

void clamp_trigger(u8 *TRIGGER) {
  constexpr u8 LEAST = 30, MOST = 180;
  *TRIGGER = *TRIGGER <= LEAST ? 0 : static_cast<u8>((*TRIGGER > MOST ? MOST : *TRIGGER) - LEAST);
}

// --- the controller in the player's hands ---

// a controller in use keeps port 1 until it was left alone for this many ticks, half a second, as the button icons do
constexpr unsigned long long QUIET = 25;

struct Use {
  unsigned long long LAST = 0;
  bool USED = false;
  std::set<int> HELD;
};
std::map<input::SourceId, Use> USES;
unsigned long long CLOCK;
unsigned int SWITCHES;

bool left_alone(input::SourceId SOURCE) {
  const Use &U = USES[SOURCE];
  return U.HELD.empty() && (!U.USED || CLOCK - U.LAST >= QUIET);
}

void note(input::SourceId SOURCE, int CONTROL, bool DOWN) {
  Use &U = USES[SOURCE];
  U.LAST = CLOCK;
  U.USED = true;
  if (DOWN) U.HELD.insert(CONTROL);
  else U.HELD.erase(CONTROL);
}

void take_port(input::SourceId SOURCE) {
  const input::SourceId NOW = pad::port_controller(0);
  if (SOURCE == NOW || pad::port_preference(0).state != pad::PortAssignment::Auto || fepor_controls::waiting() || !left_alone(NOW)) return;
  fepor_rumble_stop();
  // Automatic keeps the controller it has, so it gets the new one first. nothing of this is saved
  pad::set_port_controller(0, SOURCE);
  pad::set_port_auto(0);
  SWITCHES++;
  std::printf("fepor: port 1 goes to %s\n", input::source_name(SOURCE).c_str());
}

input::EventResult on_event(const input::InputEvent &EVENT, void *) {
  if (EVENT.source.kind != input::InputSource::Kind::Controller) return input::EventResult::Pass;
  const input::SourceId SOURCE = EVENT.source.id;
  if (EVENT.payload.is<input::InputEvent::Cancelled>()) {
    USES.erase(SOURCE);
  } else if (const auto *BUTTON = EVENT.payload.get_if<input::InputEvent::ButtonChanged>()) {
    if (BUTTON->pressed) take_port(SOURCE);
    note(SOURCE, BUTTON->button, BUTTON->pressed);
  } else if (const auto *AXIS = EVENT.payload.get_if<input::InputEvent::AxisChanged>()) {
    // a stick alone doesn't take the port, a worn one or a pad that is laid down would
    const int CONTROL = 1000 + AXIS->axis;
    const bool PUSHED = std::fabs(AXIS->value) >= 0.5f;
    if (PUSHED || USES[SOURCE].HELD.count(CONTROL)) note(SOURCE, CONTROL, PUSHED);
  }
  return input::EventResult::Pass;
}

} // namespace

extern "C" void fepor_pad_clamp(PADStatus *STATUS) {
  for (int i = 0; i < PAD_CHANMAX; i++) {
    PADStatus &S = STATUS[i];
    if (S.err != PAD_ERR_NONE) continue;
    clamp_stick(&S.stickX, &S.stickY, 72, 40, 15);
    clamp_stick(&S.substickX, &S.substickY, 59, 31, 15);
    clamp_trigger(&S.triggerLeft);
    clamp_trigger(&S.triggerRight);
  }
}

extern "C" void fepor_pad_init(void) {
  input::LayerDescriptor WATCH;
  WATCH.label = "fepor.pad";
  // over the button icons, which look at the controller of port 1
  WATCH.priority = 1100;
  WATCH.onEvent = on_event;
  input::register_layer(WATCH);
}

extern "C" void fepor_pad_tick(void) { CLOCK++; }

extern "C" unsigned int fepor_pad_switches(void) { return SWITCHES; }
