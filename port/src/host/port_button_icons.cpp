#include "port_button_icons.hpp"

#include "game/port_options.h"
#include "game/port_pad.h"
#include "port_controls.hpp"

#include <aurora/binding.hpp>
#include <aurora/input.hpp>
#include <aurora/pad.hpp>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_scancode.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <memory>
#include <optional>
#include <set>
#include <utility>

// which button icons are on screen. the device used last picks the set, the bindings of port 1 pick the icon of an action.
// the drawing is in port_button_art.cpp and port_button_draw.cpp

namespace pad = aurora::pad;
namespace binding = aurora::binding;
namespace input = aurora::input;
using binding::Binding;
using binding::PhysicalInput;
using fepor_art::Icon;
using fepor_art::Look;
using fepor_art::Prompt;
using fepor_art::Sign;
using Shape = fepor_art::Kind;

namespace {

using fepor_icons::Kind;
using Place = fepor_corner::Place;

// --- the device in use ---

// a device in use keeps the icons until it was left alone for this many ticks (half a second), so two devices at once never
// make them flicker
constexpr unsigned long long QUIET = 25;

enum { PAD = 0, KEYS = 1 };

struct Device {
  bool USED = false;
  unsigned long long LAST = 0;
  // buttons, keys and stick directions that are down
  std::set<int> HELD;
};
Device DEVICES[2];
// counts the calls of fepor_icons_tick, one per game tick and one per frame of the port's own page, where no tick passes
unsigned long long CLOCK;
// what the player holds. until the first press it is the pad when there is one
int CURRENT = KEYS;
bool CHOSEN;
unsigned int SWITCHES;
input::LayerId LAYER = input::kInvalidLayerId;

void use(int WHICH, int CONTROL) {
  DEVICES[WHICH].USED = true;
  DEVICES[WHICH].LAST = CLOCK;
  DEVICES[WHICH].HELD.insert(CONTROL);
}

// only a key that does something in the game counts, not a volume or screenshot key
bool bound(const PhysicalInput &IN) {
  const std::shared_ptr<const binding::BindingSet> SET = pad::binding_set(0);
  if (!SET) return false;
  return std::any_of(SET->bindings.begin(), SET->bindings.end(), [&](const Binding &B) { return binding::same_input(B.input, IN); });
}

input::EventResult on_event(const input::InputEvent &EVENT, void *) {
  using Source = input::InputSource::Kind;
  if (EVENT.payload.is<input::InputEvent::Cancelled>()) {
    if (EVENT.source.kind == Source::Keyboard) DEVICES[KEYS].HELD.clear();
    if (EVENT.source.kind == Source::Controller) DEVICES[PAD].HELD.clear();
    return input::EventResult::Pass;
  }
  if (EVENT.source.kind == Source::Keyboard) {
    if (const auto *KEY = EVENT.payload.get_if<input::InputEvent::KeyChanged>()) {
      PhysicalInput IN;
      IN.control = PhysicalInput::Key{KEY->scancode};
      if (!KEY->pressed) {
        DEVICES[KEYS].HELD.erase(KEY->scancode);
      } else if (!KEY->repeat && bound(IN)) {
        use(KEYS, KEY->scancode);
      }
    }
  } else if (EVENT.source.kind == Source::Mouse) {
    if (const auto *MOUSE = EVENT.payload.get_if<input::InputEvent::PointerChanged>()) {
      PhysicalInput IN;
      IN.control = PhysicalInput::MouseButton{MOUSE->button};
      const int CONTROL = 1000 + MOUSE->button;
      if (MOUSE->phase == input::InputEvent::PointerChanged::Phase::Up) {
        DEVICES[KEYS].HELD.erase(CONTROL);
      } else if (MOUSE->phase == input::InputEvent::PointerChanged::Phase::Down && bound(IN)) {
        use(KEYS, CONTROL);
      }
    }
  } else if (EVENT.source.kind == Source::Controller && EVENT.source.id == pad::port_controller(0)) {
    if (const auto *BUTTON = EVENT.payload.get_if<input::InputEvent::ButtonChanged>()) {
      if (BUTTON->pressed) {
        use(PAD, BUTTON->button);
      } else {
        DEVICES[PAD].HELD.erase(BUTTON->button);
      }
    } else if (const auto *AXIS = EVENT.payload.get_if<input::InputEvent::AxisChanged>()) {
      // half a push, so neither a worn stick nor a pad that is laid down counts
      const int CONTROL = 1000 + AXIS->axis;
      if (std::fabs(AXIS->value) >= 0.5f) {
        if (!DEVICES[PAD].HELD.count(CONTROL)) use(PAD, CONTROL);
      } else {
        DEVICES[PAD].HELD.erase(CONTROL);
      }
    }
  }
  return input::EventResult::Pass;
}

void follow_device() {
  const unsigned long long NOW = CLOCK;
  const bool CONNECTED = fepor_controls::port_gamepad() != nullptr;
  if (!CONNECTED) {
    DEVICES[PAD] = Device();
    if (CURRENT == PAD && CHOSEN) SWITCHES++;
    CURRENT = KEYS;
    // the next pad that is plugged in shows at once if no key was pressed since
    if (!DEVICES[KEYS].USED) CHOSEN = false;
    return;
  }
  for (Device &D : DEVICES) {
    if (!D.HELD.empty()) D.LAST = NOW;
  }
  if (!CHOSEN && !DEVICES[KEYS].USED) CURRENT = PAD;
  const int OTHER = 1 - CURRENT;
  if (DEVICES[CURRENT].USED || DEVICES[OTHER].USED) CHOSEN = true;
  if (!DEVICES[OTHER].USED) return;
  const bool NEWER = !DEVICES[CURRENT].USED || DEVICES[OTHER].LAST > DEVICES[CURRENT].LAST;
  if (NEWER && (!DEVICES[CURRENT].USED || NOW - DEVICES[CURRENT].LAST >= QUIET)) {
    CURRENT = OTHER;
    SWITCHES++;
  }
}

// --- the set ---

// Nintendo's GameCube pad for the Switch, which sdl calls a Pro pad
bool is_gamecube(SDL_Gamepad *GAMEPAD) {
  return GAMEPAD && (SDL_GetGamepadType(GAMEPAD) == SDL_GAMEPAD_TYPE_GAMECUBE || SDL_GetGamepadProduct(GAMEPAD) == 0x2073);
}

Kind pad_kind(SDL_Gamepad *GAMEPAD) {
  if (is_gamecube(GAMEPAD)) return Kind::GameCube;
  switch (GAMEPAD ? SDL_GetGamepadType(GAMEPAD) : SDL_GAMEPAD_TYPE_UNKNOWN) {
  case SDL_GAMEPAD_TYPE_PS3:
  case SDL_GAMEPAD_TYPE_PS4:
  case SDL_GAMEPAD_TYPE_PS5:
    return Kind::PlayStation;
  case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
  case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
  case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
  case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:
    return Kind::Switch;
  default:
    return Kind::Xbox;
  }
}

// the older cases compare pictures with the GameCube icons, so Auto keeps them in a test run unless FEPOR_BUTTON_ICONS=1
bool auto_follows() {
  static const bool FOLLOWS = [] {
    if (const char *FORCED = std::getenv("FEPOR_BUTTON_ICONS"); FORCED && *FORCED) return std::strcmp(FORCED, "0") != 0;
    const char *WINDOW_MODE = std::getenv("FEPOR_WINDOW");
    return !(WINDOW_MODE && std::strcmp(WINDOW_MODE, "background") == 0);
  }();
  return FOLLOWS;
}

Kind choose_kind() {
  switch (fepor_option_int(FEPOR_OPT_UI_BUTTON_ICONS)) {
  case 1: return Kind::GameCube;
  case 2: return Kind::Xbox;
  case 3: return Kind::PlayStation;
  case 4: return Kind::Switch;
  case 5: return Kind::Keyboard;
  default: break;
  }
  if (!auto_follows()) return Kind::GameCube;
  return CURRENT == KEYS ? Kind::Keyboard : pad_kind(fepor_controls::port_gamepad());
}

// --- icons of inputs ---

Icon icon(Shape SHAPE, const std::string &TEXT, Look LOOK = Look::Silver, Sign SIGN = Sign::None, int ARROWS = 0, bool RIGHT = false) {
  Icon I;
  I.KIND = SHAPE;
  I.TEXT = TEXT;
  I.LOOK = LOOK;
  I.SIGN = SIGN;
  I.ARROWS = ARROWS;
  I.RIGHT = RIGHT;
  return I;
}

SDL_GamepadButtonLabel usual_label(Kind KIND, SDL_GamepadButton BUTTON) {
  const int AT = BUTTON - SDL_GAMEPAD_BUTTON_SOUTH;
  static const SDL_GamepadButtonLabel XBOX[] = {SDL_GAMEPAD_BUTTON_LABEL_A, SDL_GAMEPAD_BUTTON_LABEL_B, SDL_GAMEPAD_BUTTON_LABEL_X,
                                                SDL_GAMEPAD_BUTTON_LABEL_Y};
  static const SDL_GamepadButtonLabel SONY[] = {SDL_GAMEPAD_BUTTON_LABEL_CROSS, SDL_GAMEPAD_BUTTON_LABEL_CIRCLE,
                                                SDL_GAMEPAD_BUTTON_LABEL_SQUARE, SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE};
  static const SDL_GamepadButtonLabel NINTENDO[] = {SDL_GAMEPAD_BUTTON_LABEL_B, SDL_GAMEPAD_BUTTON_LABEL_A, SDL_GAMEPAD_BUTTON_LABEL_Y,
                                                    SDL_GAMEPAD_BUTTON_LABEL_X};
  return (KIND == Kind::PlayStation ? SONY : KIND == Kind::Switch ? NINTENDO : XBOX)[AT];
}

Icon face_icon(Kind KIND, SDL_GamepadButton BUTTON, SDL_Gamepad *GAMEPAD) {
  SDL_GamepadButtonLabel LABEL = SDL_GAMEPAD_BUTTON_LABEL_UNKNOWN;
  // the pad knows its own labels, but a set the player chose for another pad shows that set's
  if (GAMEPAD && pad_kind(GAMEPAD) == KIND) LABEL = SDL_GetGamepadButtonLabel(GAMEPAD, BUTTON);
  if (LABEL == SDL_GAMEPAD_BUTTON_LABEL_UNKNOWN) LABEL = usual_label(KIND, BUTTON);
  const bool COLOURED = KIND == Kind::Xbox;
  switch (LABEL) {
  case SDL_GAMEPAD_BUTTON_LABEL_A: return icon(Shape::Face, "A", COLOURED ? Look::Green : Look::Silver);
  case SDL_GAMEPAD_BUTTON_LABEL_B: return icon(Shape::Face, "B", COLOURED ? Look::Red : Look::Silver);
  case SDL_GAMEPAD_BUTTON_LABEL_X: return icon(Shape::Face, "X", COLOURED ? Look::Blue : Look::Silver);
  case SDL_GAMEPAD_BUTTON_LABEL_Y: return icon(Shape::Face, "Y", COLOURED ? Look::Amber : Look::Silver);
  case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return icon(Shape::Face, "", Look::Dark, Sign::Cross);
  case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: return icon(Shape::Face, "", Look::Dark, Sign::Circle);
  case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: return icon(Shape::Face, "", Look::Dark, Sign::Square);
  case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: return icon(Shape::Face, "", Look::Dark, Sign::Triangle);
  default: return Icon();
  }
}

Icon button_icon(Kind KIND, SDL_GamepadButton BUTTON, SDL_Gamepad *GAMEPAD) {
  const bool SONY = KIND == Kind::PlayStation, NINTENDO = KIND == Kind::Switch;
  if (KIND == Kind::GameCube) {
    // only the Controls page names an adapter's buttons with our icons
    // Nintendo's pad for the Switch has L, R and Z in other places than an adapter
    const bool FOR_SWITCH = GAMEPAD && SDL_GetGamepadProduct(GAMEPAD) == 0x2073;
    if (BUTTON == (FOR_SWITCH ? SDL_GAMEPAD_BUTTON_BACK : SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) return icon(Shape::Bumper, "Z", Look::Silver, Sign::None, 0, true);
    if (FOR_SWITCH && BUTTON == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) return icon(Shape::Trigger, "L");
    if (FOR_SWITCH && BUTTON == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) return icon(Shape::Trigger, "R", Look::Silver, Sign::None, 0, true);
    if (BUTTON == SDL_GAMEPAD_BUTTON_SOUTH) return icon(Shape::Face, "A", Look::Green);
    if (BUTTON == SDL_GAMEPAD_BUTTON_WEST) return icon(Shape::Face, "B", Look::Red);
    if (BUTTON == SDL_GAMEPAD_BUTTON_EAST) return icon(Shape::Face, "X");
    if (BUTTON == SDL_GAMEPAD_BUTTON_NORTH) return icon(Shape::Face, "Y");
    if (BUTTON == SDL_GAMEPAD_BUTTON_MISC3) return icon(Shape::Trigger, "L");
    if (BUTTON == SDL_GAMEPAD_BUTTON_MISC4) return icon(Shape::Trigger, "R", Look::Silver, Sign::None, 0, true);
    if (BUTTON != SDL_GAMEPAD_BUTTON_START && (BUTTON < SDL_GAMEPAD_BUTTON_DPAD_UP || BUTTON > SDL_GAMEPAD_BUTTON_DPAD_RIGHT)) return Icon();
  }
  switch (BUTTON) {
  case SDL_GAMEPAD_BUTTON_SOUTH:
  case SDL_GAMEPAD_BUTTON_EAST:
  case SDL_GAMEPAD_BUTTON_WEST:
  case SDL_GAMEPAD_BUTTON_NORTH: return face_icon(KIND, BUTTON, GAMEPAD);
  case SDL_GAMEPAD_BUTTON_BACK:
    return icon(Shape::Small, "", SONY || NINTENDO ? Look::Dark : Look::Silver, SONY ? Sign::Share : NINTENDO ? Sign::Minus : Sign::Windows);
  case SDL_GAMEPAD_BUTTON_START:
    return icon(Shape::Small, "", SONY || NINTENDO ? Look::Dark : Look::Silver, SONY ? Sign::Options : NINTENDO ? Sign::Plus : Sign::Lines);
  case SDL_GAMEPAD_BUTTON_GUIDE: return icon(Shape::Plate, "HOME");
  case SDL_GAMEPAD_BUTTON_LEFT_STICK: return icon(Shape::Face, SONY ? "L3" : "LS");
  case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return icon(Shape::Face, SONY ? "R3" : "RS");
  case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return icon(Shape::Bumper, SONY ? "L1" : NINTENDO ? "L" : "LB");
  case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return icon(Shape::Bumper, SONY ? "R1" : NINTENDO ? "R" : "RB", Look::Silver, Sign::None, 0, true);
  case SDL_GAMEPAD_BUTTON_DPAD_UP: return icon(Shape::Dpad, "", Look::Silver, Sign::None, fepor_art::ARROW_UP);
  case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return icon(Shape::Dpad, "", Look::Silver, Sign::None, fepor_art::ARROW_DOWN);
  case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return icon(Shape::Dpad, "", Look::Silver, Sign::None, fepor_art::ARROW_LEFT);
  case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return icon(Shape::Dpad, "", Look::Silver, Sign::None, fepor_art::ARROW_RIGHT);
  case SDL_GAMEPAD_BUTTON_TOUCHPAD: return icon(Shape::Plate, "PAD");
  case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1: return icon(Shape::Plate, "P1");
  case SDL_GAMEPAD_BUTTON_LEFT_PADDLE1: return icon(Shape::Plate, "P2");
  case SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2: return icon(Shape::Plate, "P3");
  case SDL_GAMEPAD_BUTTON_LEFT_PADDLE2: return icon(Shape::Plate, "P4");
  case SDL_GAMEPAD_BUTTON_MISC1: return icon(Shape::Plate, "M1");
  case SDL_GAMEPAD_BUTTON_MISC2: return icon(Shape::Plate, "M2");
  case SDL_GAMEPAD_BUTTON_MISC3: return icon(Shape::Plate, "M3");
  case SDL_GAMEPAD_BUTTON_MISC4: return icon(Shape::Plate, "M4");
  case SDL_GAMEPAD_BUTTON_MISC5: return icon(Shape::Plate, "M5");
  case SDL_GAMEPAD_BUTTON_MISC6: return icon(Shape::Plate, "M6");
  default: return Icon();
  }
}

Icon axis_icon(Kind KIND, const PhysicalInput::GamepadAxis &AXIS) {
  const bool SONY = KIND == Kind::PlayStation, NINTENDO = KIND == Kind::Switch;
  const bool PLAIN = KIND == Kind::GameCube;
  if (AXIS.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER) return icon(Shape::Trigger, PLAIN ? "L" : SONY ? "L2" : NINTENDO ? "ZL" : "LT");
  if (AXIS.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) return icon(Shape::Trigger, PLAIN ? "R" : SONY ? "R2" : NINTENDO ? "ZR" : "RT", Look::Silver, Sign::None, 0, true);
  const bool ACROSS = AXIS.axis == SDL_GAMEPAD_AXIS_LEFTX || AXIS.axis == SDL_GAMEPAD_AXIS_RIGHTX;
  const bool LEFT = AXIS.axis == SDL_GAMEPAD_AXIS_LEFTX || AXIS.axis == SDL_GAMEPAD_AXIS_LEFTY;
  int ARROWS = 0;
  using Direction = PhysicalInput::GamepadAxis::Direction;
  if (AXIS.direction != Direction::Positive) ARROWS |= ACROSS ? fepor_art::ARROW_LEFT : fepor_art::ARROW_UP;
  if (AXIS.direction != Direction::Negative) ARROWS |= ACROSS ? fepor_art::ARROW_RIGHT : fepor_art::ARROW_DOWN;
  return icon(Shape::Stick, LEFT ? "L" : PLAIN ? "C" : "R", Look::Silver, Sign::None, ARROWS);
}

Icon key_icon(SDL_Scancode CODE) {
  static const struct {
    SDL_Scancode CODE;
    const char *TEXT;
    int ARROW;
  } NAMES[] = {
      {SDL_SCANCODE_UP, "", fepor_art::ARROW_UP}, {SDL_SCANCODE_DOWN, "", fepor_art::ARROW_DOWN},
      {SDL_SCANCODE_LEFT, "", fepor_art::ARROW_LEFT}, {SDL_SCANCODE_RIGHT, "", fepor_art::ARROW_RIGHT},
      {SDL_SCANCODE_RETURN, "ENTER", 0}, {SDL_SCANCODE_ESCAPE, "ESC", 0}, {SDL_SCANCODE_SPACE, "SPACE", 0}, {SDL_SCANCODE_TAB, "TAB", 0},
      {SDL_SCANCODE_BACKSPACE, "BACK\nSPACE", 0}, {SDL_SCANCODE_CAPSLOCK, "CAPS", 0}, {SDL_SCANCODE_LSHIFT, "SHIFT", 0},
      {SDL_SCANCODE_RSHIFT, "RIGHT\nSHIFT", 0}, {SDL_SCANCODE_LCTRL, "CTRL", 0}, {SDL_SCANCODE_RCTRL, "RIGHT\nCTRL", 0},
      {SDL_SCANCODE_LALT, "ALT", 0}, {SDL_SCANCODE_RALT, "RIGHT\nALT", 0}, {SDL_SCANCODE_LGUI, "WIN", 0}, {SDL_SCANCODE_RGUI, "RIGHT\nWIN", 0},
      {SDL_SCANCODE_INSERT, "INS", 0}, {SDL_SCANCODE_DELETE, "DEL", 0}, {SDL_SCANCODE_HOME, "HOME", 0}, {SDL_SCANCODE_END, "END", 0},
      {SDL_SCANCODE_PAGEUP, "PAGE\nUP", 0}, {SDL_SCANCODE_PAGEDOWN, "PAGE\nDOWN", 0}, {SDL_SCANCODE_PRINTSCREEN, "PRINT", 0},
      {SDL_SCANCODE_SCROLLLOCK, "SCROLL\nLOCK", 0}, {SDL_SCANCODE_PAUSE, "PAUSE", 0}, {SDL_SCANCODE_APPLICATION, "MENU", 0},
      {SDL_SCANCODE_NUMLOCKCLEAR, "NUM\nLOCK", 0}, {SDL_SCANCODE_KP_ENTER, "NUM\nENTER", 0}, {SDL_SCANCODE_KP_PLUS, "NUM\n+", 0},
      {SDL_SCANCODE_KP_MINUS, "NUM\n-", 0}, {SDL_SCANCODE_KP_MULTIPLY, "NUM\n*", 0}, {SDL_SCANCODE_KP_DIVIDE, "NUM\n/", 0},
      {SDL_SCANCODE_KP_PERIOD, "NUM\n.", 0}, {SDL_SCANCODE_KP_0, "NUM\n0", 0},
  };
  for (const auto &NAME : NAMES) {
    if (NAME.CODE == CODE) return icon(Shape::Key, NAME.TEXT, Look::Silver, Sign::None, NAME.ARROW);
  }
  if (CODE >= SDL_SCANCODE_KP_1 && CODE <= SDL_SCANCODE_KP_9) {
    return icon(Shape::Key, std::string("NUM\n") + static_cast<char>('1' + (CODE - SDL_SCANCODE_KP_1)));
  }
  // the letter on the player's own keyboard, whatever its layout
  std::string TEXT = SDL_GetKeyName(SDL_GetKeyFromScancode(CODE, SDL_KMOD_NONE, false));
  if (TEXT.empty() || !fepor_art::has_shapes(TEXT)) TEXT = SDL_GetScancodeName(CODE);
  std::transform(TEXT.begin(), TEXT.end(), TEXT.begin(), [](unsigned char C) { return C < 0x80 ? static_cast<char>(std::toupper(C)) : static_cast<char>(C); });
  if (TEXT.empty() || !fepor_art::has_shapes(TEXT)) TEXT = "?";
  if (const size_t SPACE = TEXT.find(' '); SPACE != std::string::npos) TEXT[SPACE] = '\n';
  return icon(Shape::Key, TEXT);
}

Icon icon_of(const PhysicalInput &IN, Kind KIND, SDL_Gamepad *GAMEPAD) {
  return IN.control.match([](PhysicalInput::Key K) { return key_icon(K.scancode); },
                          [](PhysicalInput::MouseButton M) { return icon(Shape::Mouse, "", Look::Silver, Sign::None, M.button); },
                          [&](PhysicalInput::GamepadButton B) { return button_icon(KIND, B.button, GAMEPAD); },
                          [&](PhysicalInput::GamepadAxis A) { return axis_icon(KIND, A); });
}

// the place on a GameCube pad (A south, B west, X east, Y north) of the button that a face button of another pad stands for
SDL_GamepadButton gamecube_button(SDL_GamepadButton BUTTON, bool NINTENDO) {
  switch (BUTTON) {
  case SDL_GAMEPAD_BUTTON_SOUTH: return NINTENDO ? SDL_GAMEPAD_BUTTON_WEST : SDL_GAMEPAD_BUTTON_SOUTH;
  case SDL_GAMEPAD_BUTTON_EAST: return NINTENDO ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_WEST;
  case SDL_GAMEPAD_BUTTON_WEST: return NINTENDO ? SDL_GAMEPAD_BUTTON_NORTH : SDL_GAMEPAD_BUTTON_EAST;
  case SDL_GAMEPAD_BUTTON_NORTH: return NINTENDO ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_NORTH;
  default: return BUTTON;
  }
}

// --- icons of actions ---

// the input an action has on the device of the set. a chosen pad set without a pad shows the usual layout of that pad
std::optional<PhysicalInput> slot_input(const std::string &SLOT, Kind KIND) {
  const bool KEYBOARD = KIND == Kind::Keyboard;
  if (KEYBOARD || fepor_controls::port_gamepad()) {
    const std::vector<Binding> LIST = fepor_controls::slot_bindings(SLOT.c_str(), KEYBOARD);
    if (LIST.empty()) return std::nullopt;
    // a key before a mouse button
    for (const Binding &B : LIST) {
      if (KEYBOARD && B.input.control.is<PhysicalInput::Key>()) return B.input;
    }
    return LIST[0].input;
  }
  using Direction = PhysicalInput::GamepadAxis::Direction;
  PhysicalInput IN;
  const bool SWITCH = KIND == Kind::Switch;
  const auto button = [&](SDL_GamepadButton BUTTON) { IN.control = PhysicalInput::GamepadButton{BUTTON}; };
  const auto axis = [&](SDL_GamepadAxis AXIS, Direction WAY) { IN.control = PhysicalInput::GamepadAxis{AXIS, WAY}; };
  if (SLOT == "a") button(SWITCH ? SDL_GAMEPAD_BUTTON_EAST : SDL_GAMEPAD_BUTTON_SOUTH);
  else if (SLOT == "b") button(SWITCH ? SDL_GAMEPAD_BUTTON_SOUTH : SDL_GAMEPAD_BUTTON_EAST);
  else if (SLOT == "x") button(SWITCH ? SDL_GAMEPAD_BUTTON_NORTH : SDL_GAMEPAD_BUTTON_WEST);
  else if (SLOT == "y") button(SWITCH ? SDL_GAMEPAD_BUTTON_WEST : SDL_GAMEPAD_BUTTON_NORTH);
  else if (SLOT == "z") button(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
  else if (SLOT == "start") button(SDL_GAMEPAD_BUTTON_START);
  else if (SLOT == "menu") button(SDL_GAMEPAD_BUTTON_BACK);
  else if (SLOT == "l") axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, Direction::Full);
  else if (SLOT == "r") axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, Direction::Full);
  else if (SLOT == "dpad_up") button(SDL_GAMEPAD_BUTTON_DPAD_UP);
  else if (SLOT == "dpad_down") button(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
  else if (SLOT == "dpad_left") button(SDL_GAMEPAD_BUTTON_DPAD_LEFT);
  else if (SLOT == "dpad_right") button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
  else if (SLOT == "stick_up") axis(SDL_GAMEPAD_AXIS_LEFTY, Direction::Negative);
  else if (SLOT == "stick_down") axis(SDL_GAMEPAD_AXIS_LEFTY, Direction::Positive);
  else if (SLOT == "stick_left") axis(SDL_GAMEPAD_AXIS_LEFTX, Direction::Negative);
  else if (SLOT == "stick_right") axis(SDL_GAMEPAD_AXIS_LEFTX, Direction::Positive);
  else if (SLOT == "cstick_up") axis(SDL_GAMEPAD_AXIS_RIGHTY, Direction::Negative);
  else if (SLOT == "cstick_down") axis(SDL_GAMEPAD_AXIS_RIGHTY, Direction::Positive);
  else if (SLOT == "cstick_left") axis(SDL_GAMEPAD_AXIS_RIGHTX, Direction::Negative);
  else if (SLOT == "cstick_right") axis(SDL_GAMEPAD_AXIS_RIGHTX, Direction::Positive);
  else return std::nullopt;
  return IN;
}

const char *const WAYS[] = {"_up", "_down", "_left", "_right"};

// below this height a keyboard cluster of four small caps cannot be read
constexpr unsigned int SMALL_PICTURE = 600;
bool SMALL;
// and below this one it is hard to. the four arrow keys do the same as the four of the stick then, as long as they are the d-pad
constexpr unsigned int LOW_PICTURE = 900;
bool SHORT_KEYS;

bool arrow_keys_move() {
  static const std::pair<const char *, SDL_Scancode> KEYS[] = {
      {"dpad_up", SDL_SCANCODE_UP}, {"dpad_down", SDL_SCANCODE_DOWN}, {"dpad_left", SDL_SCANCODE_LEFT}, {"dpad_right", SDL_SCANCODE_RIGHT}};
  return std::all_of(std::begin(KEYS), std::end(KEYS), [](const auto &KEY) {
    PhysicalInput IN;
    IN.control = PhysicalInput::Key{KEY.second};
    const std::vector<Binding> LIST = fepor_controls::slot_bindings(KEY.first, true);
    return std::any_of(LIST.begin(), LIST.end(), [&](const Binding &B) { return binding::same_input(B.input, IN); });
  });
}

// a stick or d-pad as one icon when its directions sit together, or each direction's own
Prompt group_prompt(const std::string &GROUP, int FROM, int COUNT, bool ARROWED, Kind KIND) {
  Prompt OUT;
  SDL_Gamepad *GAMEPAD = fepor_controls::port_gamepad();
  int ARROWS = 0;
  for (int i = FROM; i < FROM + COUNT; i++) {
    const std::optional<PhysicalInput> IN = slot_input(GROUP + WAYS[i], KIND);
    if (!IN) return Prompt();
    OUT.ICONS.push_back(icon_of(*IN, KIND, GAMEPAD));
    if (OUT.ICONS.back().KIND == Shape::None) return Prompt();
    ARROWS |= 1 << i;
  }
  const Icon FIRST = OUT.ICONS[0];
  const bool TOGETHER = std::all_of(OUT.ICONS.begin(), OUT.ICONS.end(), [&](const Icon &I) { return I.KIND == FIRST.KIND && I.TEXT == FIRST.TEXT; });
  const bool STICK = FIRST.KIND == Shape::Stick, DPAD = FIRST.KIND == Shape::Dpad, ARROW_KEYS = FIRST.KIND == Shape::Key && FIRST.ARROWS;
  if (TOGETHER && (STICK || DPAD)) {
    Icon ONE = FIRST;
    ONE.ARROWS = ARROWED || (DPAD && COUNT < 4) ? ARROWS : 0;
    OUT.ICONS = {ONE};
  } else if (KIND == Kind::Keyboard && ((SMALL && (COUNT == 4 || ARROW_KEYS)) || (SHORT_KEYS && GROUP != "cstick"))) {
    OUT.ICONS = {icon(Shape::Key, "", Look::Silver, Sign::None, ARROWS)};
  } else if (COUNT == 2) {
    // left and right stand side by side
    OUT.ICONS[0].RIGHT = false;
    OUT.ICONS[1].RIGHT = FROM == 2;
  }
  return OUT;
}

Prompt single_prompt(const std::string &SLOT, Kind KIND) {
  Prompt OUT;
  if (const std::optional<PhysicalInput> IN = slot_input(SLOT, KIND)) {
    const Icon I = icon_of(*IN, KIND, fepor_controls::port_gamepad());
    if (I.KIND != Shape::None) OUT.ICONS.push_back(I);
  }
  return OUT;
}

// a menu moves with the stick or the d-pad, so without a stick the d-pad's inputs stand for it
Prompt stick_prompt(int FROM, int COUNT, bool ARROWED, Kind KIND) {
  const Prompt STICK = group_prompt("stick", FROM, COUNT, ARROWED, KIND);
  return STICK.ICONS.empty() ? group_prompt("dpad", FROM, COUNT, ARROWED, KIND) : STICK;
}

Prompt make_prompt(int CODE, Kind KIND) {
  if (KIND == Kind::GameCube) return Prompt();
  switch (CODE) {
  case 0x27: return single_prompt("a", KIND);
  case 0x28: return single_prompt("b", KIND);
  case 0x29: return group_prompt("cstick", 0, 4, false, KIND);
  case 0x2A: return single_prompt("y", KIND);
  case 0x2B: return single_prompt("x", KIND);
  case 0x2C: return stick_prompt(0, 4, false, KIND);
  case 0x2D:
  case 0x2E: return single_prompt("l", KIND);
  case 0x2F:
  case 0x30: return single_prompt("r", KIND);
  case 0x31: return group_prompt("dpad", 0, 4, false, KIND);
  case 0x32: return single_prompt("start", KIND);
  case 0x33:
  case 0x34: return single_prompt("z", KIND);
  case 0x35: return stick_prompt(0, 2, true, KIND);
  case 0x36: return stick_prompt(2, 2, true, KIND);
  case 0x38: return stick_prompt(0, 4, true, KIND);
  default: return Prompt();
  }
}

// --- a GameCube pad with other bindings ---

struct Cell {
  int CODE = 0;
  int CELLS = 1;
};

// the game's cell of the pad button an input is
Cell gamecube_cell(const PhysicalInput &IN) {
  SDL_Gamepad *GAMEPAD = fepor_controls::port_gamepad();
  const bool FOR_SWITCH = GAMEPAD && SDL_GetGamepadProduct(GAMEPAD) == 0x2073;
  if (const auto *AXIS = IN.control.get_if<PhysicalInput::GamepadAxis>()) {
    if (AXIS->axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER) return {0x2D, 2};
    if (AXIS->axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) return {0x2F, 2};
    return {AXIS->axis == SDL_GAMEPAD_AXIS_LEFTX || AXIS->axis == SDL_GAMEPAD_AXIS_LEFTY ? 0x2C : 0x29, 1};
  }
  const auto *BUTTON = IN.control.get_if<PhysicalInput::GamepadButton>();
  switch (BUTTON ? BUTTON->button : SDL_GAMEPAD_BUTTON_INVALID) {
  case SDL_GAMEPAD_BUTTON_SOUTH: return {0x27, 1};
  case SDL_GAMEPAD_BUTTON_WEST: return {0x28, 1};
  case SDL_GAMEPAD_BUTTON_EAST: return {0x2B, 1};
  case SDL_GAMEPAD_BUTTON_NORTH: return {0x2A, 1};
  case SDL_GAMEPAD_BUTTON_START: return {0x32, 1};
  case SDL_GAMEPAD_BUTTON_BACK: return FOR_SWITCH ? Cell{0x33, 2} : Cell();
  case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return FOR_SWITCH ? Cell{0x2D, 2} : Cell();
  case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return FOR_SWITCH ? Cell{0x2F, 2} : Cell{0x33, 2};
  case SDL_GAMEPAD_BUTTON_MISC3: return {0x2D, 2};
  case SDL_GAMEPAD_BUTTON_MISC4: return {0x2F, 2};
  case SDL_GAMEPAD_BUTTON_DPAD_UP:
  case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
  case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
  case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return {0x31, 1};
  default: return Cell();
  }
}

Cell make_cell(int CODE) {
  const char *SLOT = nullptr;
  switch (CODE) {
  case 0x27: SLOT = "a"; break;
  case 0x28: SLOT = "b"; break;
  case 0x2A: SLOT = "y"; break;
  case 0x2B: SLOT = "x"; break;
  case 0x32: SLOT = "start"; break;
  case 0x33: SLOT = "z"; break;
  case 0x2D: SLOT = "l"; break;
  case 0x2F: SLOT = "r"; break;
  default: return Cell();
  }
  const std::vector<Binding> LIST = fepor_controls::slot_bindings(SLOT, false);
  if (LIST.empty()) return Cell();
  const Cell OUT = gamecube_cell(LIST[0].input);
  return OUT.CODE == CODE ? Cell() : OUT;
}

// --- the places in the map's corner ---

const char *const ACTIONS[] = {"a", "b", "x", "y", "z", "start"};

Place make_place(int ACTION, Kind KIND) {
  const std::optional<PhysicalInput> IN = slot_input(ACTIONS[ACTION], KIND);
  if (!IN) return Place::Free;
  if (const auto *AXIS = IN->control.get_if<PhysicalInput::GamepadAxis>()) {
    switch (AXIS->axis) {
    case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: return Place::LeftTrigger;
    case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: return Place::RightTrigger;
    case SDL_GAMEPAD_AXIS_LEFTX:
    case SDL_GAMEPAD_AXIS_LEFTY: return Place::LeftStick;
    default: return Place::RightStick;
    }
  }
  const auto *BUTTON = IN->control.get_if<PhysicalInput::GamepadButton>();
  switch (BUTTON ? BUTTON->button : SDL_GAMEPAD_BUTTON_INVALID) {
  case SDL_GAMEPAD_BUTTON_SOUTH: return Place::Bottom;
  case SDL_GAMEPAD_BUTTON_EAST: return Place::Right;
  case SDL_GAMEPAD_BUTTON_WEST: return Place::Left;
  case SDL_GAMEPAD_BUTTON_NORTH: return Place::Top;
  case SDL_GAMEPAD_BUTTON_START: return Place::Start;
  case SDL_GAMEPAD_BUTTON_BACK: return Place::Back;
  case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return Place::LeftBumper;
  case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return Place::RightBumper;
  case SDL_GAMEPAD_BUTTON_LEFT_STICK: return Place::LeftStick;
  case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return Place::RightStick;
  case SDL_GAMEPAD_BUTTON_DPAD_UP:
  case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
  case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
  case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return Place::Dpad;
  default: return Place::Free;
  }
}

// --- what is shown now ---

struct State {
  Kind KIND = Kind::GameCube;
  std::array<Prompt, fepor_icons::LAST_CODE - fepor_icons::FIRST_CODE + 1> PROMPTS;
  std::array<Cell, fepor_icons::LAST_CODE - fepor_icons::FIRST_CODE + 1> CELLS;
  std::array<Place, 6> PLACES{};
};
State NOW;
unsigned int GENERATION;
bool READY;
// the bindings NOW was made from. Aurora publishes a new set when one changes
std::shared_ptr<const binding::BindingSet> BINDINGS;
SDL_Gamepad *GAMEPAD_THEN;

void refresh() {
  if (!READY) return;
  const Kind KIND = choose_kind();
  FeporWindowInfo WINDOW;
  fepor_options_window_info(&WINDOW);
  // the smaller of the window and of the game's internal picture
  const unsigned int LINES = std::min(WINDOW.FB_HEIGHT, WINDOW.NATIVE_HEIGHT);
  const bool LOW = LINES != 0 && LINES < SMALL_PICTURE;
  const bool ARROWS = LINES != 0 && LINES < LOW_PICTURE && arrow_keys_move();
  std::shared_ptr<const binding::BindingSet> SET = pad::binding_set(0);
  SDL_Gamepad *GAMEPAD = fepor_controls::port_gamepad();
  if (GENERATION && KIND == NOW.KIND && LOW == SMALL && ARROWS == SHORT_KEYS && SET == BINDINGS && GAMEPAD == GAMEPAD_THEN) return;
  if (!GENERATION || KIND != NOW.KIND) {
    static const char *const NAMES[] = {"gamecube", "xbox", "playstation", "switch", "keyboard"};
    std::printf("fepor: button icons %s\n", NAMES[static_cast<int>(KIND)]);
  }
  GENERATION++;
  SMALL = LOW;
  SHORT_KEYS = ARROWS;
  BINDINGS = std::move(SET);
  GAMEPAD_THEN = GAMEPAD;
  NOW.KIND = KIND;
  // the player asked for the original icons, or the pad is an adapter whose buttons may do other things
  const bool ADAPTER = KIND == Kind::GameCube && fepor_option_int(FEPOR_OPT_UI_BUTTON_ICONS) == 0 && auto_follows() && is_gamecube(GAMEPAD);
  for (int i = 0; i < static_cast<int>(NOW.PROMPTS.size()); i++) {
    NOW.PROMPTS[i] = make_prompt(fepor_icons::FIRST_CODE + i, KIND);
    NOW.CELLS[i] = ADAPTER ? make_cell(fepor_icons::FIRST_CODE + i) : Cell();
  }
  for (int i = 0; i < 6; i++) NOW.PLACES[i] = KIND == Kind::GameCube || KIND == Kind::Keyboard ? Place::Free : make_place(i, KIND);
}

std::string words(const Prompt &PROMPT) {
  static const char *const SHAPES[] = {"none", "face", "bumper", "trigger", "small", "stick", "dpad", "key", "mouse", "plate"};
  static const char *const SIGNS[] = {"", "cross", "circle", "square", "triangle", "lines", "windows", "plus", "minus", "share", "options"};
  std::string OUT;
  for (const Icon &I : PROMPT.ICONS) {
    std::string TEXT = I.TEXT;
    std::replace(TEXT.begin(), TEXT.end(), '\n', '_');
    if (!OUT.empty()) OUT += "+";
    OUT += std::string(SHAPES[static_cast<int>(I.KIND)]) + ":" + TEXT + SIGNS[static_cast<int>(I.SIGN)];
    if (I.ARROWS) OUT += "/" + std::to_string(I.ARROWS);
  }
  return OUT.empty() ? "original" : OUT;
}

} // namespace

namespace fepor_icons {

Kind kind() { return NOW.KIND; }
std::string describe(const Prompt &PROMPT) { return words(PROMPT); }
unsigned int generation() { return GENERATION; }

const Prompt &code_prompt(int CODE) {
  static const Prompt NONE;
  return CODE < FIRST_CODE || CODE > LAST_CODE ? NONE : NOW.PROMPTS[CODE - FIRST_CODE];
}

bool adapter_cell(int CODE, int *CELL, int *CELLS) {
  if (CODE < FIRST_CODE || CODE > LAST_CODE) return false;
  const Cell &C = NOW.CELLS[CODE - FIRST_CODE];
  *CELL = C.CODE;
  *CELLS = C.CELLS;
  return C.CODE != 0;
}

Place action_place(int ACTION) { return NOW.PLACES[ACTION]; }

Icon input_icon(const PhysicalInput &INPUT) {
  SDL_Gamepad *GAMEPAD = fepor_controls::port_gamepad();
  Kind KIND = pad_kind(GAMEPAD);
  PhysicalInput IN = INPUT;
  switch (fepor_option_int(FEPOR_OPT_UI_BUTTON_ICONS)) {
  case 1: KIND = Kind::GameCube; break;
  case 2: KIND = Kind::Xbox; break;
  case 3: KIND = Kind::PlayStation; break;
  case 4: KIND = Kind::Switch; break;
  default: break;
  }
  if (const auto *BUTTON = IN.control.get_if<PhysicalInput::GamepadButton>(); BUTTON && KIND == Kind::GameCube && !is_gamecube(GAMEPAD)) {
    // on another pad the GameCube's names go by what the button does out of the box, as they do in the hint lines
    IN.control = PhysicalInput::GamepadButton{gamecube_button(BUTTON->button, pad_kind(GAMEPAD) == Kind::Switch)};
  }
  const Icon OUT = icon_of(IN, KIND, GAMEPAD);
  // a key without a name we can draw would be a question mark
  return OUT.KIND == Shape::Key && OUT.TEXT == "?" ? Icon() : OUT;
}

bool pad_in_use() { return CURRENT == PAD; }

std::string with_button(const std::string &TEXT, const std::string &WORD, int CODE) {
  if (NOW.KIND == Kind::GameCube || code_prompt(CODE).ICONS.empty()) return TEXT;
  const auto letter = [&](size_t AT) { return AT < TEXT.size() && (std::isalpha(static_cast<unsigned char>(TEXT[AT])) || (TEXT[AT] & 0x80)); };
  for (size_t AT = TEXT.find(WORD); AT != std::string::npos; AT = TEXT.find(WORD, AT + 1)) {
    if ((AT && letter(AT - 1)) || letter(AT + WORD.size())) continue;
    char MARK[8];
    std::snprintf(MARK, sizeof(MARK), "#P%03X", CODE);
    return TEXT.substr(0, AT) + MARK + TEXT.substr(AT + WORD.size());
  }
  return TEXT;
}

std::vector<Row> rows() {
  static const char *const KINDS[] = {"gamecube", "xbox", "playstation", "switch", "keyboard"};
  std::vector<Row> OUT;
  OUT.push_back({"ic1.kind", KINDS[static_cast<int>(NOW.KIND)]});
  OUT.push_back({"ic1.device", CURRENT == PAD ? "pad" : "keyboard"});
  OUT.push_back({"ic1.switches", std::to_string(SWITCHES)});
  OUT.push_back({"ic1.small", SMALL ? "1" : "0"});
  for (int i = FIRST_CODE; i <= LAST_CODE; i++) {
    char KEY[24];
    std::snprintf(KEY, sizeof(KEY), "ic1.code.%02x", i);
    OUT.push_back({KEY, words(code_prompt(i))});
    int CELL, CELLS;
    if (adapter_cell(i, &CELL, &CELLS)) {
      char VALUE[24];
      std::snprintf(VALUE, sizeof(VALUE), "%02x", CELL);
      OUT.push_back({std::string(KEY) + ".cell", VALUE});
    }
  }
  for (int i = 0; i < 6; i++) OUT.push_back({std::string("ic1.place.") + ACTIONS[i], std::to_string(static_cast<int>(NOW.PLACES[i]))});
  return OUT;
}

} // namespace fepor_icons

extern "C" void fepor_icons_init(void) {
  input::LayerDescriptor WATCH;
  WATCH.label = "fepor.button_icons";
  // above the settings window, which keeps what it uses from the layers below. this one only looks
  WATCH.priority = 1000;
  WATCH.onEvent = on_event;
  LAYER = input::register_layer(WATCH);
  READY = true;
  refresh();
}

extern "C" void fepor_icons_tick(void) {
  CLOCK++;
  // the same two callers
  fepor_pad_tick();
  follow_device();
  refresh();
}
