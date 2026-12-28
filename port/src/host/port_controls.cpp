#include "game/port_clock.h"
#include "game/port_controls.h"
#include "game/port_options.h"
#include "game/port_pad_bench.h"
#include "port_button_icons.hpp"
#include "port_controls.hpp"
#include "port_page_text.hpp"
#include "port_options.hpp"

#include <aurora/binding.hpp>
#include <aurora/input.hpp>
#include <aurora/pad.hpp>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_joystick.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_stdinc.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// the Controls page's bindings, the Xbox defaults and the test drivers. Aurora keeps the profiles (input.json in the user
// directory): a keyboard profile for port 1 and one profile per controller model. this file only reads and edits them

namespace pad = aurora::pad;
namespace binding = aurora::binding;
namespace input = aurora::input;
using binding::Binding;
using binding::PhysicalInput;

namespace {

// a control the game reads. an axis control is two slots, one per direction, told apart by the sign of the binding's scale
struct Slot {
  const char *KEY;
  binding::ControlId CONTROL;
  int SIGN;
  // the analog trigger behind L and R, bound with the click on the controller side
  binding::ControlId ANALOG;
};

std::vector<Slot> SLOTS;
binding::ControlId MENU_CONTROL;
size_t MENU_SLOT;
bool READY;

// the test switches
// Alone is a test with no controller but the scripted pad. every test mode hides the controllers of the machine from SDL, so a pad on the
// desk never takes port 1 and the run does not read the user's own
enum class Mode { None, Alone, Xbox, Keys, Bench };
Mode MODE = Mode::None;
// an Xbox One S pad. the machine's own Xbox pads are 045e:028e, which the ignore list below leaves out
// the other pads FEPOR_TEST_PAD can name play the script the same way
struct TestPad {
  const char *NAME;
  unsigned int VID;
  unsigned int PID;
  const char *TITLE;
};
const TestPad TEST_PADS[] = {
    {"xbox", 0x045e, 0x02ea, "fepor test Xbox 360 controller"}, {"ps4", 0x054c, 0x09cc, "fepor test PS4 controller"},
    {"ps5", 0x054c, 0x0ce6, "fepor test PS5 controller"},       {"switch", 0x057e, 0x2009, "fepor test Switch Pro controller"},
    {"gamecube", 0x057e, 0x0337, "fepor test GameCube adapter"}, {"unknown", 0x1234, 0x5678, "fepor test pad"},
};
const TestPad *TEST_PAD = &TEST_PADS[0];
SDL_JoystickID VIRTUAL_ID;
input::SourceId VIRTUAL_SOURCE;
unsigned int LAST_MASK;
bool TEST_PIN;

struct TestPress {
  unsigned long long DOWN;
  unsigned long long UP;
  SDL_GamepadButton BUTTON;
  bool SENT_DOWN;
  bool SENT_UP;
};
std::vector<TestPress> TEST_PRESSES;

struct TestRebind {
  unsigned long long TICK;
  bool KEYBOARD;
  std::string SLOT;
  std::string SPEC;
  bool DONE;
};
std::vector<TestRebind> TEST_REBINDS;

// counters for the state rows
unsigned int ADDED;
unsigned int REMOVED;
unsigned int SEEDED;
unsigned int REBINDS;
unsigned int SAVES;
unsigned int UI_DRAWS;
unsigned int UI_REJECTED;
unsigned int PAD_CHANGES;
unsigned int PAD_HASH = 2166136261u;
unsigned int PAD_LAST = 0xffffffffu;
unsigned int TEST_PRESS_COUNT;
input::LayerId SEED_LAYER = input::kInvalidLayerId;

// the capture the page has asked Aurora for
struct Pending {
  bool ACTIVE = false;
  bool KEYBOARD = false;
  size_t SLOT = 0;
};
Pending PENDING;
std::atomic<bool> CAPTURE_READY{false};
PhysicalInput CAPTURED;
fepor_controls::Notice NOTICE = fepor_controls::Notice::None;

const char *const XBOX_BUTTONS[] = {"south", "east", "west", "north", "back", "guide", "start", "lstick", "rstick",
                                    "lshoulder", "rshoulder", "dpad_up", "dpad_down", "dpad_left", "dpad_right"};
const char *const XBOX_AXES[] = {"leftx", "lefty", "rightx", "righty", "ltrigger", "rtrigger"};

void build_slots() {
  const pad::Controls &C = pad::controls();
  SLOTS = {
      {"a", C.a, 0, binding::kInvalidControlId},
      {"b", C.b, 0, binding::kInvalidControlId},
      {"x", C.x, 0, binding::kInvalidControlId},
      {"y", C.y, 0, binding::kInvalidControlId},
      {"z", C.z, 0, binding::kInvalidControlId},
      {"start", C.start, 0, binding::kInvalidControlId},
      {"l", C.l, 0, C.triggerL},
      {"r", C.r, 0, C.triggerR},
      {"dpad_up", C.up, 0, binding::kInvalidControlId},
      {"dpad_down", C.down, 0, binding::kInvalidControlId},
      {"dpad_left", C.left, 0, binding::kInvalidControlId},
      {"dpad_right", C.right, 0, binding::kInvalidControlId},
      {"stick_up", C.leftY, 1, binding::kInvalidControlId},
      {"stick_down", C.leftY, -1, binding::kInvalidControlId},
      {"stick_left", C.leftX, -1, binding::kInvalidControlId},
      {"stick_right", C.leftX, 1, binding::kInvalidControlId},
      {"cstick_up", C.rightY, 1, binding::kInvalidControlId},
      {"cstick_down", C.rightY, -1, binding::kInvalidControlId},
      {"cstick_left", C.rightX, -1, binding::kInvalidControlId},
      {"cstick_right", C.rightX, 1, binding::kInvalidControlId},
      {"menu", MENU_CONTROL, 0, binding::kInvalidControlId},
  };
  MENU_SLOT = SLOTS.size() - 1;
}

const Slot *find_slot(const std::string &KEY) {
  for (const Slot &S : SLOTS) {
    if (KEY == S.KEY) return &S;
  }
  return nullptr;
}

bool keyboard_input(const PhysicalInput &IN) {
  return IN.control.is<PhysicalInput::Key>() || IN.control.is<PhysicalInput::MouseButton>();
}

bool controller_input(const PhysicalInput &IN) {
  return IN.control.is<PhysicalInput::GamepadButton>() || IN.control.is<PhysicalInput::GamepadAxis>();
}

bool accepts(const pad::ProfileTarget &T, const PhysicalInput &IN) {
  return T.kind == pad::ProfileTarget::Kind::Keyboard ? keyboard_input(IN) : controller_input(IN);
}

bool is_trigger_axis(const PhysicalInput &IN) {
  const auto *AXIS = IN.control.get_if<PhysicalInput::GamepadAxis>();
  return AXIS && (AXIS->axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || AXIS->axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
}

input::SourceId port_source() { return pad::port_controller(0); }

pad::ProfileTarget keyboard_target() { return pad::ProfileTarget::keyboard(0); }

SDL_Gamepad *gamepad_of(input::SourceId SOURCE) {
  return SOURCE ? SDL_GetGamepadFromID(input::gamepad_for_source(SOURCE)) : nullptr;
}

bool is_xbox(input::SourceId SOURCE) {
  SDL_Gamepad *GAMEPAD = gamepad_of(SOURCE);
  if (!GAMEPAD) return false;
  const SDL_GamepadType TYPE = SDL_GetGamepadType(GAMEPAD);
  return TYPE == SDL_GAMEPAD_TYPE_XBOX360 || TYPE == SDL_GAMEPAD_TYPE_XBOXONE;
}

// a Switch Pro pad or Joy-Cons. Nintendo's own GameCube pad for the Switch reports the Pro type
bool is_nintendo(input::SourceId SOURCE) {
  SDL_Gamepad *GAMEPAD = gamepad_of(SOURCE);
  if (!GAMEPAD || SDL_GetGamepadProduct(GAMEPAD) == 0x2073) return false;
  const SDL_GamepadType TYPE = SDL_GetGamepadType(GAMEPAD);
  return TYPE == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO || TYPE == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT ||
         TYPE == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT || TYPE == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
}

// the bindings of one slot on one profile
std::vector<Binding> slot_list(const pad::ProfileTarget &T, const Slot &S) {
  std::vector<Binding> OUT;
  const bool CONTROLLER = T.kind == pad::ProfileTarget::Kind::Controller;
  const auto add = [&](binding::ControlId CONTROL) {
    for (const Binding &B : pad::bindings_for_control(T, CONTROL)) {
      if (!accepts(T, B.input)) continue;
      if (S.SIGN != 0 && (B.scale < 0.0f) != (S.SIGN < 0)) continue;
      OUT.push_back(B);
    }
  };
  add(S.CONTROL);
  if (CONTROLLER && S.ANALOG) add(S.ANALOG);
  return OUT;
}

void save() {
  if (pad::save_profiles()) SAVES++;
}

// the same physical input must not drive two slots, so binding it takes it off every other slot of the profile
void take_input(const pad::ProfileTarget &T, const PhysicalInput &IN) {
  std::vector<binding::ControlId> DONE;
  const auto sweep = [&](binding::ControlId CONTROL) {
    if (!CONTROL || std::find(DONE.begin(), DONE.end(), CONTROL) != DONE.end()) return;
    DONE.push_back(CONTROL);
    std::vector<Binding> LIST = pad::bindings_for_control(T, CONTROL);
    const size_t BEFORE = LIST.size();
    std::erase_if(LIST, [&](const Binding &B) { return binding::same_input(B.input, IN); });
    if (LIST.size() != BEFORE) pad::set_binding(T, CONTROL, std::move(LIST));
  };
  for (const Slot &S : SLOTS) {
    sweep(S.CONTROL);
    sweep(S.ANALOG);
  }
}

bool bind_slot(const pad::ProfileTarget &T, const Slot &S, PhysicalInput IN) {
  if (!accepts(T, IN)) return false;
  IN.source = input::kInvalidSourceId;
  take_input(T, IN);
  const bool CONTROLLER = T.kind == pad::ProfileTarget::Kind::Controller;
  Binding NEW;
  NEW.input = IN;
  NEW.scale = S.SIGN < 0 ? -1.0f : 1.0f;
  std::vector<Binding> LIST = pad::bindings_for_control(T, S.CONTROL);
  std::erase_if(LIST, [&](const Binding &B) { return S.SIGN == 0 || (B.scale < 0.0f) == (S.SIGN < 0); });
  if (CONTROLLER && S.ANALOG) {
    // a trigger axis drives the analog value and Aurora derives the click from it, anything else is the click itself
    if (is_trigger_axis(IN)) {
      LIST.clear();
      pad::set_binding(T, S.ANALOG, {NEW});
    } else {
      LIST = {NEW};
      pad::set_binding(T, S.ANALOG, {});
    }
  } else {
    LIST.push_back(NEW);
  }
  if (!pad::set_binding(T, S.CONTROL, std::move(LIST))) return false;
  REBINDS++;
  save();
  return true;
}

void clear_slot(const pad::ProfileTarget &T, const Slot &S) {
  std::vector<Binding> LIST = pad::bindings_for_control(T, S.CONTROL);
  std::erase_if(LIST, [&](const Binding &B) { return S.SIGN == 0 || (B.scale < 0.0f) == (S.SIGN < 0); });
  pad::set_binding(T, S.CONTROL, std::move(LIST));
  if (T.kind == pad::ProfileTarget::Kind::Controller && S.ANALOG) pad::set_binding(T, S.ANALOG, {});
  REBINDS++;
  save();
}

// the Xbox layout. Aurora's own table for Xbox pads follows the GameCube's button positions (Xbox B in the place of X),
// so the game's confirm and cancel would sit on A and X. here B cancels and X is X, as on PlayStation and Standard pads
void seed_xbox(input::SourceId SOURCE) {
  const pad::ProfileTarget T = pad::ProfileTarget::controller(SOURCE);
  const pad::Controls &C = pad::controls();
  Binding EAST;
  EAST.input.control = PhysicalInput::GamepadButton{SDL_GAMEPAD_BUTTON_EAST};
  Binding WEST;
  WEST.input.control = PhysicalInput::GamepadButton{SDL_GAMEPAD_BUTTON_WEST};
  pad::set_binding(T, C.b, {EAST});
  pad::set_binding(T, C.x, {WEST});
  SEEDED++;
}

// the Nintendo layout, by the label on the button: A on the right confirms and B at the bottom cancels, as on the console.
// sdl names a button by its place and tells the label apart, so the label is asked once and nothing is swapped twice. R, ZL,
// ZR, + and - are Aurora's defaults already
void seed_nintendo(input::SourceId SOURCE) {
  const pad::ProfileTarget T = pad::ProfileTarget::controller(SOURCE);
  const pad::Controls &C = pad::controls();
  SDL_Gamepad *GAMEPAD = gamepad_of(SOURCE);
  const struct {
    binding::ControlId CONTROL;
    SDL_GamepadButtonLabel LABEL;
    SDL_GamepadButton USUAL;
  } FACES[] = {{C.a, SDL_GAMEPAD_BUTTON_LABEL_A, SDL_GAMEPAD_BUTTON_EAST},
               {C.b, SDL_GAMEPAD_BUTTON_LABEL_B, SDL_GAMEPAD_BUTTON_SOUTH},
               {C.x, SDL_GAMEPAD_BUTTON_LABEL_X, SDL_GAMEPAD_BUTTON_NORTH},
               {C.y, SDL_GAMEPAD_BUTTON_LABEL_Y, SDL_GAMEPAD_BUTTON_WEST}};
  for (const auto &FACE : FACES) {
    SDL_GamepadButton BUTTON = FACE.USUAL;
    for (int i = SDL_GAMEPAD_BUTTON_SOUTH; i <= SDL_GAMEPAD_BUTTON_NORTH; i++) {
      if (SDL_GetGamepadButtonLabel(GAMEPAD, static_cast<SDL_GamepadButton>(i)) == FACE.LABEL) BUTTON = static_cast<SDL_GamepadButton>(i);
    }
    Binding B;
    B.input.control = PhysicalInput::GamepadButton{BUTTON};
    pad::set_binding(T, FACE.CONTROL, {B});
  }
  SEEDED++;
}

// what every controller gets while it still has Aurora's own values. a GameCube one has a real click and a stick that rests well,
// and the game cuts the first 15 steps of it anyway. on the others L and R count at half pull, not at 95 percent, and the motors
// run at three quarters: the game's pulses last 80 to 320 ms, in which a motor at half strength hardly gets going
void settle(input::SourceId SOURCE) {
  const pad::ProfileTarget T = pad::ProfileTarget::controller(SOURCE);
  const pad::Profile *P = pad::profile(T);
  if (!P) return;
  const pad::ProfileSettings FRESH;
  pad::ProfileSettings NEW = P->settings;
  if (NEW.emulateTriggers) {
    if (NEW.leftTriggerThreshold == FRESH.leftTriggerThreshold) NEW.leftTriggerThreshold = 0.5f;
    if (NEW.rightTriggerThreshold == FRESH.rightTriggerThreshold) NEW.rightTriggerThreshold = 0.5f;
    if (NEW.rumbleIntensityLow == FRESH.rumbleIntensityLow && NEW.rumbleIntensityHigh == FRESH.rumbleIntensityHigh) {
      NEW.rumbleIntensityLow = NEW.rumbleIntensityHigh = 0.75f;
    }
  } else {
    if (NEW.leftStickDeadZone == FRESH.leftStickDeadZone) NEW.leftStickDeadZone = 0.0f;
    if (NEW.rightStickDeadZone == FRESH.rightStickDeadZone) NEW.rightStickDeadZone = 0.0f;
  }
  if (!(NEW == P->settings)) pad::set_settings(T, NEW);
}

void seed_if_fresh(input::SourceId SOURCE) {
  settle(SOURCE);
  if (!is_xbox(SOURCE) && !is_nintendo(SOURCE)) return;
  const pad::Profile *P = pad::profile(pad::ProfileTarget::controller(SOURCE));
  if (P && P->bindings.empty()) fepor_controls::seed_controller(SOURCE);
}

void reset_controller(input::SourceId SOURCE) {
  const pad::ProfileTarget T = pad::ProfileTarget::controller(SOURCE);
  pad::reset_to_defaults(T);
  // the sliders too
  if (const pad::Profile *P = pad::profile(T)) {
    pad::ProfileSettings SETTINGS;
    SETTINGS.emulateTriggers = P->settings.emulateTriggers;
    pad::set_settings(T, SETTINGS);
  }
  settle(SOURCE);
  fepor_controls::seed_controller(SOURCE);
  save();
}

void reset_keyboard() {
  pad::reset_to_defaults(keyboard_target());
  save();
}

input::EventResult on_seed_event(const input::InputEvent &EVENT, void *) {
  if (EVENT.source.kind != input::InputSource::Kind::Controller) return input::EventResult::Pass;
  const auto *CHANGE = EVENT.payload.get_if<input::InputEvent::SourceChanged>();
  if (!CHANGE) return input::EventResult::Pass;
  using Change = input::InputEvent::SourceChanged::Change;
  if (CHANGE->change == Change::Disconnected) {
    REMOVED++;
  } else if (CHANGE->change == Change::Connected) {
    ADDED++;
    if (TEST_PIN && input::gamepad_for_source(EVENT.source.id) == VIRTUAL_ID) {
      VIRTUAL_SOURCE = EVENT.source.id;
      // a test never lets a real controller take port 1
      pad::set_port_controller(0, EVENT.source.id);
    }
    seed_if_fresh(EVENT.source.id);
  }
  return input::EventResult::Pass;
}

// --- the test drivers ---

void push_button(SDL_GamepadButton BUTTON, bool DOWN) {
  if (!VIRTUAL_ID) return;
  SDL_Event EVENT;
  SDL_zero(EVENT);
  EVENT.type = DOWN ? SDL_EVENT_GAMEPAD_BUTTON_DOWN : SDL_EVENT_GAMEPAD_BUTTON_UP;
  EVENT.gbutton.which = VIRTUAL_ID;
  EVENT.gbutton.button = static_cast<Uint8>(BUTTON);
  EVENT.gbutton.down = DOWN;
  SDL_PushEvent(&EVENT);
}

void push_axis(SDL_GamepadAxis AXIS, int VALUE) {
  if (!VIRTUAL_ID) return;
  SDL_Event EVENT;
  SDL_zero(EVENT);
  EVENT.type = SDL_EVENT_GAMEPAD_AXIS_MOTION;
  EVENT.gaxis.which = VIRTUAL_ID;
  EVENT.gaxis.axis = static_cast<Uint8>(AXIS);
  EVENT.gaxis.value = static_cast<Sint16>(std::clamp(VALUE, -32768, 32767));
  SDL_PushEvent(&EVENT);
}

void push_key(SDL_Scancode CODE, bool DOWN) {
  SDL_Event EVENT;
  SDL_zero(EVENT);
  EVENT.type = DOWN ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
  EVENT.key.scancode = CODE;
  EVENT.key.key = SDL_GetKeyFromScancode(CODE, SDL_KMOD_NONE, false);
  EVENT.key.down = DOWN;
  SDL_PushEvent(&EVENT);
}

bool attach_virtual() {
  if (VIRTUAL_ID) return true;
  SDL_VirtualJoystickDesc DESC;
  SDL_INIT_INTERFACE(&DESC);
  DESC.type = SDL_JOYSTICK_TYPE_GAMEPAD;
  DESC.vendor_id = static_cast<Uint16>(TEST_PAD->VID);
  DESC.product_id = static_cast<Uint16>(TEST_PAD->PID);
  DESC.naxes = SDL_GAMEPAD_AXIS_COUNT;
  DESC.nbuttons = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1;
  DESC.button_mask = (1u << (SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1)) - 1;
  DESC.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1;
  DESC.name = TEST_PAD->TITLE;
  VIRTUAL_ID = SDL_AttachVirtualJoystick(&DESC);
  if (!VIRTUAL_ID) {
    std::fprintf(stderr, "fepor: cannot attach the test controller: %s\n", SDL_GetError());
    return false;
  }
  std::printf("fepor: test controller attached (instance %u)\n", static_cast<unsigned int>(VIRTUAL_ID));
  return true;
}

void detach_virtual() {
  if (!VIRTUAL_ID) return;
  SDL_DetachVirtualJoystick(VIRTUAL_ID);
  std::printf("fepor: test controller detached (instance %u)\n", static_cast<unsigned int>(VIRTUAL_ID));
  VIRTUAL_ID = 0;
  VIRTUAL_SOURCE = input::kInvalidSourceId;
  LAST_MASK = 0;
}

struct MaskButton {
  unsigned int MASK;
  SDL_GamepadButton BUTTON;
  // the Xbox trigger that clicks the GameCube trigger, or invalid
  SDL_GamepadAxis AXIS;
  const char *CONTROL;
};

// what the driver presses on the Xbox pad for each GameCube bit. written out here and not read from the defaults, so a
// wrong default fails the case
const MaskButton MASK_BUTTONS[] = {
    {0x0100, SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_AXIS_INVALID, "a"},
    {0x0200, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_AXIS_INVALID, "b"},
    {0x0400, SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_AXIS_INVALID, "x"},
    {0x0800, SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_AXIS_INVALID, "y"},
    {0x1000, SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_AXIS_INVALID, "start"},
    {0x0010, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_AXIS_INVALID, "z"},
    {0x0040, SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, "l"},
    {0x0020, SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, "r"},
    {0x0008, SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_AXIS_INVALID, "dpad_up"},
    {0x0004, SDL_GAMEPAD_BUTTON_DPAD_DOWN, SDL_GAMEPAD_AXIS_INVALID, "dpad_down"},
    {0x0001, SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_AXIS_INVALID, "dpad_left"},
    {0x0002, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_AXIS_INVALID, "dpad_right"},
};

// the same buttons where a Nintendo pad and the GameCube adapter have them
SDL_GamepadButton test_button(const MaskButton &B) {
  const std::string NAME = TEST_PAD->NAME;
  const bool SWITCH = NAME == "switch";
  if (!SWITCH && NAME != "gamecube") return B.BUTTON;
  switch (B.BUTTON) {
  case SDL_GAMEPAD_BUTTON_SOUTH: return SWITCH ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_SOUTH;
  case SDL_GAMEPAD_BUTTON_EAST: return SWITCH ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_WEST;
  case SDL_GAMEPAD_BUTTON_WEST: return SWITCH ? SDL_GAMEPAD_BUTTON_NORTH : SDL_GAMEPAD_BUTTON_EAST;
  case SDL_GAMEPAD_BUTTON_NORTH: return SWITCH ? SDL_GAMEPAD_BUTTON_WEST : SDL_GAMEPAD_BUTTON_NORTH;
  default: return B.BUTTON;
  }
}

std::optional<SDL_Scancode> profile_key(const char *SLOT) {
  const Slot *S = find_slot(SLOT);
  if (!S) return std::nullopt;
  for (const Binding &B : pad::bindings_for_control(keyboard_target(), S->CONTROL)) {
    if (const auto *KEY = B.input.control.get_if<PhysicalInput::Key>()) return KEY->scancode;
  }
  return std::nullopt;
}

int token_index(const char *const *TABLE, int COUNT, const std::string &NAME) {
  for (int i = 0; i < COUNT; i++) {
    if (NAME == TABLE[i]) return i;
  }
  return -1;
}

// a test input as text: key:<scancode name, spaces written as _>, button:<token> or axis:<token><+|->. the tokens are the ones of
// the state rows, south, east, back, dpad_up and leftx, lefty, ltrigger and so on
PhysicalInput parse_input(const std::string &SPEC, bool *OK) {
  PhysicalInput IN;
  *OK = false;
  const size_t COLON = SPEC.find(':');
  if (COLON == std::string::npos) return IN;
  const std::string KIND = SPEC.substr(0, COLON);
  std::string NAME = SPEC.substr(COLON + 1);
  if (KIND == "key") {
    std::replace(NAME.begin(), NAME.end(), '_', ' ');
    const SDL_Scancode CODE = SDL_GetScancodeFromName(NAME.c_str());
    if (CODE == SDL_SCANCODE_UNKNOWN) return IN;
    IN.control = PhysicalInput::Key{CODE};
  } else if (KIND == "button") {
    const int BUTTON = token_index(XBOX_BUTTONS, SDL_arraysize(XBOX_BUTTONS), NAME);
    if (BUTTON < 0) return IN;
    IN.control = PhysicalInput::GamepadButton{static_cast<SDL_GamepadButton>(BUTTON)};
  } else if (KIND == "axis" && !NAME.empty()) {
    const char SIGN = NAME.back();
    NAME.pop_back();
    const int AXIS = token_index(XBOX_AXES, SDL_arraysize(XBOX_AXES), NAME);
    if (AXIS < 0 || (SIGN != '+' && SIGN != '-')) return IN;
    IN.control = PhysicalInput::GamepadAxis{
        static_cast<SDL_GamepadAxis>(AXIS),
        SIGN == '+' ? PhysicalInput::GamepadAxis::Direction::Positive : PhysicalInput::GamepadAxis::Direction::Negative};
  } else {
    return IN;
  }
  *OK = true;
  return IN;
}

void parse_test_env() {
  const char *PAD_ENV = std::getenv("FEPOR_TEST_PAD");
  if (PAD_ENV && std::strcmp(PAD_ENV, "none") == 0) MODE = Mode::Alone;
  for (const TestPad &P : TEST_PADS) {
    if (!PAD_ENV || std::strcmp(PAD_ENV, P.NAME) != 0) continue;
    MODE = Mode::Xbox;
    TEST_PAD = &P;
  }
  if (PAD_ENV && std::strcmp(PAD_ENV, "keys") == 0) MODE = Mode::Keys;
  if (const char *TEXT = std::getenv("FEPOR_TEST_PAD_BUTTONS")) {
    std::stringstream LIST(TEXT);
    std::string ITEM;
    while (std::getline(LIST, ITEM, ',')) {
      const size_t A = ITEM.find(':');
      const size_t B = A == std::string::npos ? A : ITEM.find(':', A + 1);
      if (B == std::string::npos) continue;
      const int BUTTON = token_index(XBOX_BUTTONS, SDL_arraysize(XBOX_BUTTONS), ITEM.substr(B + 1));
      if (BUTTON < 0) continue;
      TEST_PRESSES.push_back({std::strtoull(ITEM.c_str(), nullptr, 10), std::strtoull(ITEM.c_str() + A + 1, nullptr, 10),
                              static_cast<SDL_GamepadButton>(BUTTON), false, false});
    }
  }
  if (const char *TEXT = std::getenv("FEPOR_TEST_REBIND")) {
    std::stringstream LIST(TEXT);
    std::string ITEM;
    while (std::getline(LIST, ITEM, ',')) {
      std::vector<std::string> PARTS;
      std::stringstream FIELDS(ITEM);
      std::string FIELD;
      for (int i = 0; i < 3 && std::getline(FIELDS, FIELD, ':'); i++) PARTS.push_back(FIELD);
      std::string SPEC;
      std::getline(FIELDS, SPEC);
      if (PARTS.size() != 3 || SPEC.empty()) continue;
      TEST_REBINDS.push_back({std::strtoull(PARTS[0].c_str(), nullptr, 10), PARTS[1] == "kb", PARTS[2], SPEC, false});
    }
  }
}

void start_capture(bool KEYBOARD, size_t SLOT);

// a rebind through the same functions the page uses, with the spec in place of a captured input. "clear" clears the slot
void run_test_rebind(TestRebind &R) {
  R.DONE = true;
  if (R.SLOT == "settings") {
    const input::SourceId SOURCE = port_source();
    const pad::Profile *P = SOURCE ? pad::profile(pad::ProfileTarget::controller(SOURCE)) : nullptr;
    if (!P || R.SPEC.rfind("deadzone=", 0) != 0) return;
    pad::ProfileSettings SETTINGS = P->settings;
    SETTINGS.leftStickDeadZone = SETTINGS.rightStickDeadZone = std::strtof(R.SPEC.c_str() + 9, nullptr);
    if (pad::set_settings(pad::ProfileTarget::controller(SOURCE), SETTINGS)) save();
    std::printf("fepor: test rebind settings %s\n", R.SPEC.c_str());
    return;
  }
  const Slot *S = find_slot(R.SLOT);
  if (!S) {
    std::fprintf(stderr, "fepor: test rebind of unknown slot %s\n", R.SLOT.c_str());
    return;
  }
  // the page's own flow: "capture" is a click on bind, and the next keys or buttons are what the player would press
  if (R.SPEC == "capture") {
    start_capture(R.KEYBOARD, static_cast<size_t>(S - SLOTS.data()));
    return;
  }
  if (R.SPEC.rfind("pushkey:", 0) == 0) {
    std::string NAME = R.SPEC.substr(8);
    std::replace(NAME.begin(), NAME.end(), '_', ' ');
    const SDL_Scancode CODE = NAME == "backquote" ? SDL_SCANCODE_GRAVE : SDL_GetScancodeFromName(NAME.c_str());
    push_key(CODE, true);
    push_key(CODE, false);
    return;
  }
  if (R.SPEC.rfind("pushbutton:", 0) == 0) {
    const int BUTTON = token_index(XBOX_BUTTONS, SDL_arraysize(XBOX_BUTTONS), R.SPEC.substr(11));
    if (BUTTON >= 0) {
      push_button(static_cast<SDL_GamepadButton>(BUTTON), true);
      push_button(static_cast<SDL_GamepadButton>(BUTTON), false);
    }
    return;
  }
  const pad::ProfileTarget T = R.KEYBOARD ? keyboard_target() : pad::ProfileTarget::controller(port_source());
  if (R.SPEC == "clear") {
    clear_slot(T, *S);
  } else if (R.SPEC == "reset") {
    if (R.KEYBOARD) reset_keyboard();
    else reset_controller(port_source());
  } else {
    bool OK = false;
    const PhysicalInput IN = parse_input(R.SPEC, &OK);
    if (!OK || !bind_slot(T, *S, IN)) {
      std::fprintf(stderr, "fepor: test rebind %s %s failed\n", R.SLOT.c_str(), R.SPEC.c_str());
      return;
    }
  }
  std::printf("fepor: test rebind %s %s %s\n", R.KEYBOARD ? "kb" : "pad", R.SLOT.c_str(), R.SPEC.c_str());
}

// --- state rows ---

std::string token(const PhysicalInput &IN) {
  std::string OUT = IN.control.match(
      [](PhysicalInput::Key K) {
        std::string NAME = SDL_GetScancodeName(K.scancode);
        std::replace(NAME.begin(), NAME.end(), ' ', '_');
        return "key:" + NAME;
      },
      [](PhysicalInput::MouseButton M) { return "mouse:" + std::to_string(M.button); },
      [](PhysicalInput::GamepadButton B) {
        const bool KNOWN = B.button >= 0 && B.button <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT;
        return std::string("button:") + (KNOWN ? XBOX_BUTTONS[B.button] : std::to_string(B.button));
      },
      [](PhysicalInput::GamepadAxis A) {
        const bool KNOWN = A.axis >= 0 && A.axis < SDL_GAMEPAD_AXIS_COUNT;
        std::string NAME = std::string("axis:") + (KNOWN ? XBOX_AXES[A.axis] : std::to_string(A.axis));
        using Direction = PhysicalInput::GamepadAxis::Direction;
        if (A.direction == Direction::Positive) NAME += "+";
        if (A.direction == Direction::Negative) NAME += "-";
        return NAME;
      });
  return OUT;
}

std::string slot_tokens(const pad::ProfileTarget &T, const Slot &S) {
  std::string OUT;
  for (const Binding &B : slot_list(T, S)) {
    OUT += OUT.empty() ? "" : "+";
    OUT += token(B.input);
  }
  return OUT.empty() ? "none" : OUT;
}

// Aurora's label for a stick direction is "Left Stick Y-", which is up. the page names the way instead, and the keys and the
// directions in the game's language. everything else is written on the key or the button itself
std::string input_text(const PhysicalInput &IN, SDL_Gamepad *GAMEPAD, fepor_pc::Lang LANG) {
  using fepor_page::Word;
  using Direction = PhysicalInput::GamepadAxis::Direction;
  const auto word = [&](Word W) { return fepor_page::word(W, LANG); };
  if (const auto *KEY = IN.control.get_if<PhysicalInput::Key>()) {
    switch (KEY->scancode) {
    case SDL_SCANCODE_UP: return word(Word::Up);
    case SDL_SCANCODE_DOWN: return word(Word::Down);
    case SDL_SCANCODE_LEFT: return word(Word::Left);
    case SDL_SCANCODE_RIGHT: return word(Word::Right);
    case SDL_SCANCODE_RETURN: return word(Word::KeyEnter);
    case SDL_SCANCODE_SPACE: return word(Word::KeySpace);
    default: break;
    }
  }
  if (const auto *BUTTON = IN.control.get_if<PhysicalInput::GamepadButton>()) {
    switch (BUTTON->button) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return word(Word::Dpad) + " " + word(Word::WayUp);
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return word(Word::Dpad) + " " + word(Word::WayDown);
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return word(Word::Dpad) + " " + word(Word::WayLeft);
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return word(Word::Dpad) + " " + word(Word::WayRight);
    default: break;
    }
  }
  if (const auto *AXIS = IN.control.get_if<PhysicalInput::GamepadAxis>()) {
    const bool LEFT = AXIS->axis == SDL_GAMEPAD_AXIS_LEFTX || AXIS->axis == SDL_GAMEPAD_AXIS_LEFTY;
    const bool RIGHT = AXIS->axis == SDL_GAMEPAD_AXIS_RIGHTX || AXIS->axis == SDL_GAMEPAD_AXIS_RIGHTY;
    const bool HORIZONTAL = AXIS->axis == SDL_GAMEPAD_AXIS_LEFTX || AXIS->axis == SDL_GAMEPAD_AXIS_RIGHTX;
    if ((LEFT || RIGHT) && AXIS->direction != Direction::Full) {
      const bool NEGATIVE = AXIS->direction == Direction::Negative;
      const Word WAY = HORIZONTAL ? (NEGATIVE ? Word::WayLeft : Word::WayRight) : (NEGATIVE ? Word::WayUp : Word::WayDown);
      return word(LEFT ? Word::StickLeft : Word::StickRight) + " " + word(WAY);
    }
  }
  return fepor_pc::encode(binding::input_label(IN, GAMEPAD));
}

std::vector<input::SourceId> controllers() {
  std::vector<input::SourceId> OUT;
  for (const input::InputSource &SRC : input::sources()) {
    if (SRC.kind == input::InputSource::Kind::Controller && pad::controller_identity(SRC.id)) OUT.push_back(SRC.id);
  }
  return OUT;
}

} // namespace

namespace fepor_controls {

binding::ControlId menu_control() {
  if (!MENU_CONTROL) {
    MENU_CONTROL = binding::register_control({.name = "fepor.menu", .kind = binding::ControlKind::Button, .conflictGroup = "aurora.pad"});
  }
  return MENU_CONTROL;
}

bool game_control(binding::ControlId ID) {
  return ID != MENU_CONTROL && std::any_of(SLOTS.begin(), SLOTS.end(), [ID](const Slot &S) { return S.CONTROL == ID || (S.ANALOG && S.ANALOG == ID); });
}

bool seed_controller(input::SourceId SOURCE) {
  if (is_xbox(SOURCE)) {
    seed_xbox(SOURCE);
  } else if (is_nintendo(SOURCE)) {
    seed_nintendo(SOURCE);
  } else {
    return false;
  }
  return true;
}

std::vector<Binding> slot_bindings(const char *SLOT, bool KEYBOARD) {
  const Slot *S = READY ? find_slot(SLOT) : nullptr;
  if (!S || (!KEYBOARD && !port_source())) return {};
  return slot_list(KEYBOARD ? keyboard_target() : pad::ProfileTarget::controller(port_source()), *S);
}

SDL_Gamepad *port_gamepad() { return READY ? gamepad_of(port_source()) : nullptr; }

} // namespace fepor_controls

namespace {

// --- the page ---

void start_capture(bool KEYBOARD, size_t SLOT) {
  PENDING = {true, KEYBOARD, SLOT};
  CAPTURE_READY = false;
  NOTICE = fepor_controls::Notice::None;
  binding::capture_next([](const PhysicalInput &IN) {
    CAPTURED = IN;
    CAPTURE_READY = true;
  });
}

void end_capture() {
  binding::cancel_capture();
  PENDING = Pending();
  CAPTURE_READY = false;
}

// the page takes the next captured input. a key or button for the wrong column, or from a controller that is not on port 1,
// is ignored and the capture goes on. Escape or a left click cancels
void take_capture() {
  if (!PENDING.ACTIVE || !CAPTURE_READY.exchange(false)) return;
  const PhysicalInput IN = CAPTURED;
  const bool KEYBOARD = PENDING.KEYBOARD;
  if (const auto *KEY = IN.control.get_if<PhysicalInput::Key>()) {
    if (KEY->scancode == SDL_SCANCODE_ESCAPE) {
      end_capture();
      return;
    }
    if (KEY->scancode == SDL_SCANCODE_F1) {
      const size_t SLOT = PENDING.SLOT;
      start_capture(KEYBOARD, SLOT);
      NOTICE = fepor_controls::Notice::Taken;
      UI_REJECTED++;
      return;
    }
  }
  if (const auto *MOUSE = IN.control.get_if<PhysicalInput::MouseButton>()) {
    if (MOUSE->button == SDL_BUTTON_LEFT) {
      end_capture();
      return;
    }
  }
  pad::ProfileTarget T = keyboard_target();
  bool USABLE = KEYBOARD ? keyboard_input(IN) : controller_input(IN) && IN.source == port_source();
  if (!KEYBOARD) T = pad::ProfileTarget::controller(port_source());
  if (!USABLE) {
    start_capture(KEYBOARD, PENDING.SLOT);
    return;
  }
  const size_t SLOT = PENDING.SLOT;
  end_capture();
  if (!bind_slot(T, SLOTS[SLOT], IN)) NOTICE = fepor_controls::Notice::Refused;
}

// the keyboard defaults of port 1. Aurora has none for the GameCube pad (only for the Wii one), so without them a player with no
// controller could not play. Reset keyboard returns to these. none of the keys is F1 or Escape
void set_default_keys() {
  static const std::pair<const char *, SDL_Scancode> KEYS[] = {
      {"a", SDL_SCANCODE_X},           {"b", SDL_SCANCODE_Z},          {"x", SDL_SCANCODE_C},
      {"y", SDL_SCANCODE_V},           {"z", SDL_SCANCODE_B},          {"start", SDL_SCANCODE_RETURN},
      {"l", SDL_SCANCODE_Q},           {"r", SDL_SCANCODE_E},          {"dpad_up", SDL_SCANCODE_UP},
      {"dpad_down", SDL_SCANCODE_DOWN}, {"dpad_left", SDL_SCANCODE_LEFT}, {"dpad_right", SDL_SCANCODE_RIGHT},
      {"stick_up", SDL_SCANCODE_W},    {"stick_down", SDL_SCANCODE_S}, {"stick_left", SDL_SCANCODE_A},
      {"stick_right", SDL_SCANCODE_D}, {"cstick_up", SDL_SCANCODE_I},  {"cstick_down", SDL_SCANCODE_K},
      {"cstick_left", SDL_SCANCODE_J}, {"cstick_right", SDL_SCANCODE_L},
  };
  std::vector<Binding> LIST;
  for (const auto &KEY : KEYS) {
    const Slot *S = find_slot(KEY.first);
    if (!S) continue;
    Binding B;
    B.input.control = PhysicalInput::Key{KEY.second};
    B.target = S->CONTROL;
    B.scale = S->SIGN < 0 ? -1.0f : 1.0f;
    LIST.push_back(B);
  }
  pad::set_default_keyboard_bindings(0, std::move(LIST));
}

} // namespace

// --- what the Controls page shows and does (port_page.cpp draws it) ---

namespace fepor_controls {

namespace {

pad::ProfileTarget target(Column COLUMN) {
  return COLUMN == Column::Keyboard ? keyboard_target() : pad::ProfileTarget::controller(port_source());
}

bool usable(Column COLUMN) { return READY && (COLUMN == Column::Keyboard || port_source()); }

} // namespace

int slot_count() { return static_cast<int>(SLOTS.size()); }

const char *slot_key(int SLOT) { return SLOTS[SLOT].KEY; }

int menu_slot() { return static_cast<int>(MENU_SLOT); }

std::vector<Label> labels(int SLOT, Column COLUMN, fepor_pc::Lang LANG) {
  std::vector<Label> OUT;
  if (!usable(COLUMN)) return OUT;
  if (COLUMN == Column::Keyboard && SLOT == menu_slot()) {
    PhysicalInput KEY;
    KEY.control = PhysicalInput::Key{SDL_SCANCODE_F1};
    return {{fepor_icons::input_icon(KEY), "F1"}};
  }
  const pad::ProfileTarget T = target(COLUMN);
  SDL_Gamepad *GAMEPAD = COLUMN == Column::Controller ? gamepad_of(T.id) : nullptr;
  for (const Binding &B : slot_list(T, SLOTS[SLOT])) {
    const fepor_art::Icon ICON = fepor_icons::input_icon(B.input);
    // an adapter's L is a click and an axis, one button to the player
    const bool SHOWN = ICON.KIND != fepor_art::Kind::None && std::any_of(OUT.begin(), OUT.end(), [&](const Label &L) { return L.ICON == ICON; });
    if (!SHOWN) OUT.push_back({ICON, input_text(B.input, GAMEPAD, LANG)});
  }
  return OUT;
}

bool wait_for_input(int SLOT, Column COLUMN) {
  if (!usable(COLUMN) || (COLUMN == Column::Keyboard && SLOT == menu_slot())) return false;
  start_capture(COLUMN == Column::Keyboard, static_cast<size_t>(SLOT));
  return true;
}

void stop_waiting() {
  if (PENDING.ACTIVE) end_capture();
}

bool waiting(int SLOT, Column COLUMN) {
  return PENDING.ACTIVE && PENDING.SLOT == static_cast<size_t>(SLOT) && PENDING.KEYBOARD == (COLUMN == Column::Keyboard);
}

bool waiting() { return PENDING.ACTIVE; }

Notice notice() { return NOTICE; }

bool can_confirm() {
  const Slot *A = READY ? find_slot("a") : nullptr;
  return !A || !slot_list(target(port_source() ? Column::Controller : Column::Keyboard), *A).empty();
}

void clear(int SLOT, Column COLUMN) {
  NOTICE = Notice::None;
  if (usable(COLUMN) && !(COLUMN == Column::Keyboard && SLOT == menu_slot())) clear_slot(target(COLUMN), SLOTS[SLOT]);
}

void clear_all(Column COLUMN) {
  if (!usable(COLUMN)) return;
  pad::clear_bindings(target(COLUMN));
  save();
}

void reset_all(Column COLUMN) {
  if (!usable(COLUMN)) return;
  if (COLUMN == Column::Keyboard) reset_keyboard();
  else reset_controller(port_source());
}

bool controller_connected() { return READY && port_source(); }

std::vector<std::string> ports(int *NOW) {
  std::vector<std::string> OUT = {"", ""};
  const pad::PortPreference PREFERENCE = pad::port_preference(0);
  *NOW = PREFERENCE.state == pad::PortAssignment::None ? 1 : 0;
  const input::SourceId SOURCE = port_source();
  if (PREFERENCE.state == pad::PortAssignment::Auto && SOURCE) OUT[0] = input::source_name(SOURCE);
  bool FOUND = PREFERENCE.state != pad::PortAssignment::Controller;
  for (const input::SourceId ID : controllers()) {
    if (!FOUND && ID == SOURCE) {
      FOUND = true;
      *NOW = static_cast<int>(OUT.size());
    }
    OUT.push_back(input::source_name(ID));
  }
  // the chosen controller is not connected
  if (!FOUND) {
    *NOW = static_cast<int>(OUT.size());
    OUT.push_back(PREFERENCE.identity.name);
  }
  return OUT;
}

void choose_port(int CHOICE) {
  const std::vector<input::SourceId> LIST = controllers();
  if (CHOICE == 0) pad::set_port_auto(0);
  else if (CHOICE == 1) pad::clear_port(0);
  else if (CHOICE - 2 < static_cast<int>(LIST.size())) pad::set_port_controller(0, LIST[CHOICE - 2]);
  else return;
  save();
}

bool read_settings(Settings *OUT) {
  const input::SourceId SOURCE = READY ? port_source() : input::kInvalidSourceId;
  const pad::Profile *P = SOURCE ? pad::profile(pad::ProfileTarget::controller(SOURCE)) : nullptr;
  if (!P) return false;
  *OUT = {P->settings.leftStickDeadZone, P->settings.rightStickDeadZone, P->settings.leftTriggerThreshold};
  return true;
}

void change_settings(const Settings &NEW) {
  const input::SourceId SOURCE = port_source();
  const pad::Profile *P = SOURCE ? pad::profile(pad::ProfileTarget::controller(SOURCE)) : nullptr;
  if (!P) return;
  pad::ProfileSettings SETTINGS = P->settings;
  SETTINGS.leftStickDeadZone = NEW.STICK;
  SETTINGS.rightStickDeadZone = NEW.CAMERA;
  SETTINGS.leftTriggerThreshold = SETTINGS.rightTriggerThreshold = NEW.TRIGGER;
  pad::set_settings(pad::ProfileTarget::controller(SOURCE), SETTINGS);
}

void save_settings() { save(); }

void page_frame() {
  if (!READY) return;
  UI_DRAWS++;
  // a capture that ended while the page was not drawn leaves nothing to take
  if (PENDING.ACTIVE && !binding::capturing() && !CAPTURE_READY) PENDING = Pending();
  take_capture();
}

} // namespace fepor_controls

extern "C" void fepor_controls_init(void) {
  fepor_controls::menu_control();
  build_slots();
  parse_test_env();
  Binding BACK;
  BACK.input.control = PhysicalInput::GamepadButton{SDL_GAMEPAD_BUTTON_BACK};
  BACK.target = MENU_CONTROL;
  pad::set_default_controller_bindings({BACK});
  set_default_keys();

  input::LayerDescriptor SEED;
  SEED.label = "fepor.controls";
  SEED.priority = 60;
  SEED.onEvent = on_seed_event;
  SEED_LAYER = input::register_layer(SEED);
  READY = true;
  if (fepor_bench_init(std::getenv("FEPOR_TEST_PAD"))) {
    MODE = Mode::Bench;
  } else if (MODE != Mode::None) {
    char ONLY[32];
    std::snprintf(ONLY, sizeof(ONLY), "0x%04x/0x%04x", TEST_PAD->VID, TEST_PAD->PID);
    // all devices but the test's own are skipped. the hint is read when SDL lists controllers, which is after this
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT, MODE == Mode::Xbox ? ONLY : "0xfefe/0x0001");
  }
  if (MODE == Mode::Xbox) {
    TEST_PIN = true;
    // aurora starts the joystick subsystems at its first update, a virtual joystick needs them now
    if (!SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD)) {
      std::fprintf(stderr, "fepor: cannot start the controller subsystem: %s\n", SDL_GetError());
    }
    attach_virtual();
  }
}

extern "C" void fepor_controls_tick(void) {
  if (!READY) return;
  fepor_bench_tick();
  const unsigned long long TICK = fepor_tick_count();
  for (TestPress &P : TEST_PRESSES) {
    if (!P.SENT_DOWN && TICK >= P.DOWN) {
      P.SENT_DOWN = true;
      TEST_PRESS_COUNT++;
      push_button(P.BUTTON, true);
    }
    if (P.SENT_DOWN && !P.SENT_UP && TICK >= P.UP) {
      P.SENT_UP = true;
      push_button(P.BUTTON, false);
    }
  }
  for (TestRebind &R : TEST_REBINDS) {
    if (!R.DONE && TICK >= R.TICK) run_test_rebind(R);
  }
}

extern "C" int fepor_controls_test_buttons(unsigned int MASK) {
  if (MODE == Mode::Bench) {
    fepor_bench_buttons(MASK);
    return 1;
  }
  if (MODE != Mode::Xbox && MODE != Mode::Keys) return 0;
  const unsigned int CHANGED = MASK ^ LAST_MASK;
  for (const MaskButton &B : MASK_BUTTONS) {
    if (!(CHANGED & B.MASK)) continue;
    const bool DOWN = (MASK & B.MASK) != 0;
    if (MODE == Mode::Xbox) {
      if (B.AXIS != SDL_GAMEPAD_AXIS_INVALID) {
        push_axis(B.AXIS, DOWN ? 32767 : 0);
      } else {
        push_button(test_button(B), DOWN);
      }
    } else if (const auto KEY = profile_key(B.CONTROL)) {
      push_key(*KEY, DOWN);
    }
  }
  LAST_MASK = MASK;
  return 1;
}

extern "C" void fepor_controls_test_press(const char *BUTTON, int DOWN) {
  const int INDEX = token_index(XBOX_BUTTONS, SDL_arraysize(XBOX_BUTTONS), BUTTON);
  if (INDEX >= 0) push_button(static_cast<SDL_GamepadButton>(INDEX), DOWN != 0);
}

extern "C" void fepor_controls_test_axis(const char *AXIS, int VALUE) {
  const int INDEX = token_index(XBOX_AXES, SDL_arraysize(XBOX_AXES), AXIS);
  if (INDEX >= 0) push_axis(static_cast<SDL_GamepadAxis>(INDEX), VALUE);
}

extern "C" unsigned int fepor_controls_test_lookahead(void) { return MODE == Mode::Xbox || MODE == Mode::Keys || MODE == Mode::Bench ? 1u : 0u; }

extern "C" int fepor_controls_fixture(const char *NAME, int *OK) {
  const std::string FIXTURE = NAME;
  if (fepor_bench_step(NAME, OK)) return 1;
  if (FIXTURE.rfind("ct1-", 0) != 0) return 0;
  *OK = 1;
  if (FIXTURE == "ct1-plug") {
    *OK = attach_virtual() ? 1 : 0;
  } else if (FIXTURE == "ct1-unplug") {
    detach_virtual();
  } else if (FIXTURE == "ct1-axes") {
    // the stick right and up, the C stick left and down, the left trigger all the way and the right one a third of the way
    push_axis(SDL_GAMEPAD_AXIS_LEFTX, 32767);
    push_axis(SDL_GAMEPAD_AXIS_LEFTY, -32767);
    push_axis(SDL_GAMEPAD_AXIS_RIGHTX, -32767);
    push_axis(SDL_GAMEPAD_AXIS_RIGHTY, 32767);
    push_axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 32767);
    push_axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 10900);
  } else if (FIXTURE == "ct1-axes-small") {
    // a stick nudge inside the default dead zone, which reads as centred, and past the 15 steps the game itself cuts
    push_axis(SDL_GAMEPAD_AXIS_LEFTX, 6200);
    push_axis(SDL_GAMEPAD_AXIS_LEFTY, 0);
    push_axis(SDL_GAMEPAD_AXIS_RIGHTX, 0);
    push_axis(SDL_GAMEPAD_AXIS_RIGHTY, 0);
    push_axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 0);
    push_axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 0);
  } else if (FIXTURE == "ct1-axes-off") {
    for (int i = 0; i < SDL_GAMEPAD_AXIS_COUNT; i++) push_axis(static_cast<SDL_GamepadAxis>(i), 0);
  } else {
    *OK = 0;
  }
  return 1;
}

extern "C" void fepor_controls_frame(unsigned int FRAME, unsigned int BUTTONS) {
  const unsigned int WORD = BUTTONS & 0xffffu;
  if (WORD == PAD_LAST) return;
  PAD_LAST = WORD;
  PAD_CHANGES++;
  PAD_HASH = (PAD_HASH ^ FRAME) * 16777619u;
  PAD_HASH = (PAD_HASH ^ WORD) * 16777619u;
}

extern "C" void fepor_controls_stats(FeporControlsStats *STATS) {
  *STATS = FeporControlsStats();
  STATS->TEST_MODE = MODE == Mode::Xbox ? 1 : MODE == Mode::Keys ? 2 : MODE == Mode::Alone ? 3 : MODE == Mode::Bench ? 4 : 0;
  int COUNT = 0;
  for (const input::InputSource &SRC : input::sources()) {
    if (SRC.kind == input::InputSource::Kind::Controller && pad::controller_identity(SRC.id)) COUNT++;
  }
  STATS->CONTROLLERS = COUNT;
  STATS->ADDED = ADDED;
  STATS->REMOVED = REMOVED;
  STATS->SEEDED = SEEDED;
  STATS->REBINDS = REBINDS;
  STATS->SAVES = SAVES;
  STATS->UI_DRAWS = UI_DRAWS;
  STATS->UI_REJECTED = UI_REJECTED;
  STATS->UI_CAPTURING = PENDING.ACTIVE ? 1 : 0;
  STATS->PAD_CHANGES = PAD_CHANGES;
  STATS->PAD_HASH = PAD_HASH;
  STATS->TEST_PRESSES = TEST_PRESS_COUNT;
  const input::SourceId SOURCE = READY ? port_source() : input::kInvalidSourceId;
  STATS->PORT_STATE = static_cast<int>(READY ? pad::port_preference(0).state : pad::PortAssignment::None);
  if (SDL_Gamepad *GAMEPAD = gamepad_of(SOURCE)) {
    STATS->PORT_TYPE = static_cast<int>(SDL_GetGamepadType(GAMEPAD));
    const std::string NAME = input::source_name(SOURCE);
    std::snprintf(STATS->PORT_NAME, sizeof(STATS->PORT_NAME), "%s", NAME.c_str());
  } else {
    std::snprintf(STATS->PORT_NAME, sizeof(STATS->PORT_NAME), "none");
  }
}

extern "C" void fepor_controls_binding_rows(void (*EMIT)(const char *KEY, const char *VALUE)) {
  if (!READY) return;
  const input::SourceId SOURCE = port_source();
  for (const Slot &S : SLOTS) {
    const std::string KEYBOARD = slot_tokens(keyboard_target(), S);
    EMIT((std::string("ct1.bind.kb.") + S.KEY).c_str(), KEYBOARD.c_str());
    const std::string CONTROLLER = SOURCE ? slot_tokens(pad::ProfileTarget::controller(SOURCE), S) : std::string("no_controller");
    EMIT((std::string("ct1.bind.pad.") + S.KEY).c_str(), CONTROLLER.c_str());
  }
  if (const pad::Profile *P = SOURCE ? pad::profile(pad::ProfileTarget::controller(SOURCE)) : nullptr) {
    char TEXT[32];
    std::snprintf(TEXT, sizeof(TEXT), "%.3f", static_cast<double>(P->settings.leftStickDeadZone));
    EMIT("ct1.settings.left_dead_zone", TEXT);
    std::snprintf(TEXT, sizeof(TEXT), "%.3f", static_cast<double>(P->settings.leftTriggerThreshold));
    EMIT("ct1.settings.click_point", TEXT);
  }
}
