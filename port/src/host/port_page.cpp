#include "game/port_page.h"

#include "game/port_clock.h"
#include "game/port_controls.h"
#include "game/port_pad_bench.h"
#include "game/port_runtime.h"
#include "game/port_textures.h"
#include "port_button_icons.hpp"
#include "port_controls.hpp"
#include "port_options.hpp"
#include "port_page_art.hpp"
#include "port_page_text.hpp"
#include "port_pc_rows.hpp"
#include "port_pc_text.hpp"

#include <aurora/aurora.h>
#include <aurora/binding.hpp>
#include <aurora/imgui.h>
#include <aurora/input.hpp>
#include <aurora/pad.hpp>
#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <imgui.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_timer.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <future>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// the page is laid out in the game's own 608 by 448 coordinates, with the places the Options screen uses (ConfigDrawList,
// ConfigDrawTitle, ConfigDrawScrollBar and DrawHintLine), and drawn with ImGui's draw list, the only layer that is there whatever the game
// does. the same page on the game's 2D layer would need its heap, its font and its queue, which a movie or a load may hold

namespace {

namespace binding = aurora::binding;
namespace input = aurora::input;
using fepor_controls::Column;
using fepor_controls::Notice;
using fepor_page::Atlas;
using fepor_page::Font;
using fepor_page::Picture;
using fepor_page::Word;
using fepor_pc::Lang;

// --- the art ---

enum Sprite {
  BACKDROP, SHADE, LINE_0, LINE_7 = LINE_0 + 7, PLAQUE, BANNER, PANEL, KNOB_TOP, KNOB_MIDDLE, KNOB_BOTTOM, BAR, BAR_FILL,
  CORNER_TL, EDGE_T, CORNER_TR, EDGE_L, EDGE_R, CORNER_BL, EDGE_B, CORNER_BR, GLOW_END, GLOW_MIDDLE, HAND, ARROW, ARROW_SMALL,
  // the GameCube's button signs, one for each of the game's icon codes
  SIGN_FIRST, SIGN_LAST = SIGN_FIRST + fepor_icons::LAST_CODE - fepor_icons::FIRST_CODE, SPRITES
};

struct Art {
  std::vector<Picture> PICTURES;
  Font FONT;
  bool OK = false;
};

struct Sheet {
  ImTextureID TEXTURE{};
  float WIDTH = 1;
  float HEIGHT = 1;
  std::vector<Atlas::Place> PLACES;
};

std::future<Art> LOADING;
bool LOAD_STARTED;
bool LOAD_DONE;
bool FONT_TRIED;
Font FONT;
bool ART_READY;
Sheet SPRITE_SHEET;
// one per whole enlargement, made when a window of that size first shows the page. aurora keeps its textures to the end
std::map<int, Sheet> FONT_SHEETS;
constexpr int SCALE_MOST = 5;

// a button icon of port_button_art.cpp, drawn for the size it is shown at. the part of its cell that has something in it, in the
// page's pixels
struct ButtonPicture {
  Sheet SHEET;
  float LEFT = 0;
  float WIDTH = 0;
};
std::map<std::string, ButtonPicture> BUTTON_PICTURES;

// a test run without a gpu gets no pictures: aurora hands ImGui to SDL's renderer then, and mesa's OpenGL crashes in its own threads
// on these textures
bool can_upload() { return aurora_get_backend() != BACKEND_NULL; }

fepor_page::File read_disc(const char *PATH) {
  DVDFileInfo INFO;
  std::memset(&INFO, 0, sizeof(INFO));
  if (DVDConvertPathToEntrynum(PATH) < 0 || !DVDOpen(PATH, &INFO)) return {};
  // aurora reads whole blocks of 32
  fepor_page::File DATA((static_cast<size_t>(INFO.length) + 31) / 32 * 32);
  const s32 GOT = DATA.empty() ? 0 : DVDReadPrio(&INFO, DATA.data(), static_cast<s32>(INFO.length), 0, 2);
  DVDClose(&INFO);
  if (GOT < static_cast<s32>(INFO.length)) return {};
  DATA.resize(INFO.length);
  return DATA;
}

// runs on a thread of its own, so the page is there at once and the plain colours stand in until this is done
Art load_art() {
  using fepor_page::cut;
  using fepor_page::decode_texture;
  Art OUT;
  std::vector<Picture> &P = OUT.PICTURES;
  P.resize(SPRITES);
  std::vector<fepor_pc::Pixels> PLAQUES;
  for (const char *PATH : {"window/configmode.tpl", "window/D_configmode.tpl", "window/F_configmode.tpl", "window/S_configmode.tpl",
                           "window/I_configmode.tpl"}) {
    const fepor_page::File FILE = read_disc(PATH);
    const Picture WOOD = decode_texture(FILE, 0);
    if (WOOD.WIDTH != fepor_pc::PLAQUE_WIDTH || WOOD.HEIGHT != fepor_pc::PLAQUE_HEIGHT) return OUT;
    PLAQUES.push_back(WOOD.PIXELS);
    if (PLAQUES.size() > 1) continue;
    P[BANNER] = decode_texture(FILE, 1);
    P[BAR] = decode_texture(FILE, 2);
    P[BAR_FILL] = decode_texture(FILE, 3);
    P[PANEL] = decode_texture(FILE, 4);
    const Sprite FRAME[] = {KNOB_TOP, KNOB_MIDDLE, KNOB_BOTTOM, CORNER_TL, EDGE_T, CORNER_TR, EDGE_L, EDGE_R, CORNER_BL, EDGE_B, CORNER_BR};
    for (int i = 0; i < 11; i++) P[FRAME[i]] = decode_texture(FILE, 5 + i);
  }
  P[PLAQUE].WIDTH = fepor_pc::PLAQUE_WIDTH;
  P[PLAQUE].HEIGHT = fepor_pc::PLAQUE_HEIGHT;
  P[PLAQUE].PIXELS = fepor_pc::blank_plaque(PLAQUES);
  const fepor_page::File BACK = read_disc("window/back.tpl"), MARKS = read_disc("window/xinfo.tpl"), HANDS = read_disc("window/route.tpl"),
                         ARROWS = read_disc("window/arrow.tpl"), ICONS = read_disc("window/icon.tpl");
  P[BACKDROP] = decode_texture(BACK, 0);
  P[SHADE] = decode_texture(BACK, 1);
  for (int i = 0; i < 8; i++) P[LINE_0 + i] = decode_texture(BACK, 2 + i);
  P[GLOW_END] = decode_texture(MARKS, 0x43);
  P[GLOW_MIDDLE] = decode_texture(MARKS, 0x44);
  P[HAND] = decode_texture(HANDS, 0x13);
  P[ARROW] = cut(decode_texture(ARROWS, 0), 0, 0, 16, 32);
  P[ARROW_SMALL] = cut(decode_texture(ARROWS, 1), 0, 0, 8, 16);
  // the numbers of the game's own icon codes, 32 in a row
  const Picture SIGNS = decode_texture(ICONS, 0);
  for (int i = fepor_icons::FIRST_CODE; i <= fepor_icons::LAST_CODE; i++) {
    P[SIGN_FIRST + i - fepor_icons::FIRST_CODE] = cut(SIGNS, i % 32 * 24, i / 32 * 24, 24, 24);
  }
  OUT.FONT = fepor_page::decode_font(read_disc("Fonts/system.gcf"));
  OUT.OK = !OUT.FONT.empty() && std::none_of(P.begin(), P.end(), [](const Picture &A) { return A.empty(); });
  return OUT;
}

Sheet upload(const Atlas &A) {
  Sheet S;
  S.PLACES = A.PLACES;
  if (A.SHEET.empty()) return S;
  S.WIDTH = static_cast<float>(A.SHEET.WIDTH);
  S.HEIGHT = static_cast<float>(A.SHEET.HEIGHT);
  S.TEXTURE = aurora_imgui_add_texture(static_cast<uint32_t>(A.SHEET.WIDTH), static_cast<uint32_t>(A.SHEET.HEIGHT), A.SHEET.PIXELS.data());
  return S;
}

void take_art() {
  if (!LOAD_STARTED) {
    LOAD_STARTED = true;
    // FEPOR_TEST_PAGE_PLAIN=1 shows the page as it is before the disc is read
    if (std::getenv("FEPOR_TEST_PAGE_PLAIN") || !can_upload()) LOAD_DONE = true;
    else LOADING = std::async(std::launch::async, load_art);
  }
  if (LOAD_DONE || LOADING.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return;
  LOAD_DONE = true;
  const Art ART = LOADING.get();
  if (!ART.OK) {
    std::fprintf(stderr, "fepor: the page's art is not on this disc, it stays plain\n");
    return;
  }
  if (FONT.empty()) FONT = ART.FONT;
  SPRITE_SHEET = upload(fepor_page::pack(ART.PICTURES, true));
  ART_READY = true;
}

bool ensure_font() {
  if (!FONT.empty()) return true;
  if (FONT_TRIED || std::getenv("FEPOR_TEST_PAGE_PLAIN") || !can_upload()) return false;
  FONT_TRIED = true;
  FONT = fepor_page::decode_font(read_disc("Fonts/system.gcf"));
  return !FONT.empty();
}

const ButtonPicture &button_picture(const fepor_art::Prompt &PROMPT, int CELLS, float PIXELS) {
  // never smaller than it is shown, and not much larger, there are no mip levels
  const int SCALE = std::clamp(static_cast<int>(std::ceil(PIXELS)), 1, SCALE_MOST);
  std::string KEY = std::to_string(SCALE) + "|" + std::to_string(CELLS);
  for (const fepor_art::Icon &I : PROMPT.ICONS) {
    KEY += "|" + std::to_string(static_cast<int>(I.KIND)) + "," + std::to_string(static_cast<int>(I.LOOK)) + "," + std::to_string(static_cast<int>(I.SIGN)) +
           "," + std::to_string(I.ARROWS) + (I.RIGHT ? "r" : "l") + I.TEXT;
  }
  const auto FOUND = BUTTON_PICTURES.find(KEY);
  if (FOUND != BUTTON_PICTURES.end()) return FOUND->second;
  const fepor_art::Picture ART = fepor_art::draw(PROMPT, CELLS, SCALE);
  Picture P;
  P.WIDTH = ART.WIDTH;
  P.HEIGHT = ART.HEIGHT;
  int FIRST = ART.WIDTH, LAST = 0;
  for (size_t i = 0; i < ART.PIXELS.size(); i++) {
    const fepor_art::Colour &C = ART.PIXELS[i];
    P.PIXELS.push_back({C.R, C.G, C.B, C.A});
    if (C.A < 64) continue;
    const int X = static_cast<int>(i % ART.WIDTH);
    FIRST = std::min(FIRST, X);
    LAST = std::max(LAST, X + 1);
  }
  ButtonPicture OUT;
  OUT.LEFT = static_cast<float>(std::min(FIRST, LAST)) / SCALE;
  OUT.WIDTH = static_cast<float>(std::max(LAST - FIRST, 0)) / SCALE;
  OUT.SHEET = upload(fepor_page::pack({P}, true));
  return BUTTON_PICTURES[KEY] = OUT;
}

const Sheet &font_sheet(float PIXELS) {
  const int SCALE = std::clamp(static_cast<int>(std::ceil(PIXELS - 0.1f)), 1, SCALE_MOST);
  const auto FOUND = FONT_SHEETS.find(SCALE);
  if (FOUND != FONT_SHEETS.end()) return FOUND->second;
  std::vector<Picture> GLYPHS;
  for (const fepor_page::Glyph &G : FONT.GLYPHS) GLYPHS.push_back(fepor_page::enlarge(G, SCALE));
  return FONT_SHEETS[SCALE] = upload(fepor_page::pack(GLYPHS, false));
}

// --- state ---

enum class Act { Up, Down, Left, Right, Confirm, Back, Clear, Previous, Next, Count };
constexpr size_t ACTS = static_cast<size_t>(Act::Count);

bool OPEN;
bool FROM_MENU;
// a test keeps the game running behind the page, which then only shows itself
bool LIVE;
bool DRAWABLE;
int PAGE;
std::array<int, FEPOR_PAGE_COUNT> ROW_AT;
std::array<int, FEPOR_PAGE_COUNT> TOP_AT;
Column COLUMN = Column::Keyboard;
// a reset asks twice. the row that waits for the second press, and the one that shows it was done
int ASKED = -1;
int FINISHED = -1;
// the player goes back with nothing that confirms, and was asked once
bool LEAVING;
unsigned int FRAME;
unsigned int WAIT_SINCE;
bool SLIDING;
FeporPageStats STATS;

constexpr unsigned int FADE_FRAMES = 8;
constexpr unsigned int REPEAT_AFTER = 18;
constexpr unsigned int REPEAT_EVERY = 4;
// a wait for a key ends by itself, for a player whose keyboard is not at hand
constexpr unsigned int WAIT_FRAMES = 600;

Lang language() { return static_cast<Lang>(fepor_page_language()); }
std::string say(Word WORD) { return fepor_page::word(WORD, language()); }

// --- input ---

input::LayerId LAYER = input::kInvalidLayerId;
binding::State BOUND;
// follows the menu button, whether the page is open or not
binding::State MENU_STATE;
std::vector<Act> QUEUE;
std::array<bool, ACTS> FIXED_DOWN;
std::array<unsigned int, ACTS> DOWN_FRAMES;
struct Pointer {
  float X = -1;
  float Y = -1;
  bool MOVED = false;
  bool PRESSED = false;
  bool DOWN = false;
  float WHEEL = 0;
};
Pointer MOUSE;

struct Control {
  binding::ControlId ID;
  float SIGN;
  Act ACT;
};

// the player's own bindings come first, so whatever confirms in the game confirms here
const std::vector<Control> &controls() {
  static const std::vector<Control> LIST = [] {
    const aurora::pad::Controls &C = aurora::pad::controls();
    return std::vector<Control>{
        {C.up, 1, Act::Up},        {C.down, 1, Act::Down},    {C.left, 1, Act::Left},       {C.right, 1, Act::Right},
        {C.leftY, 1, Act::Up},     {C.leftY, -1, Act::Down},  {C.leftX, -1, Act::Left},     {C.leftX, 1, Act::Right},
        {C.a, 1, Act::Confirm},    {C.b, 1, Act::Back},       {C.x, 1, Act::Clear},         {C.l, 1, Act::Previous},
        {C.r, 1, Act::Next},       {C.triggerL, 1, Act::Previous}, {C.triggerR, 1, Act::Next},
    };
  }();
  return LIST;
}

// what a key or a button does when the player's bindings give it nothing to do here, so nobody can lock himself out
Act fixed_key(SDL_Scancode KEY) {
  switch (KEY) {
  case SDL_SCANCODE_UP: return Act::Up;
  case SDL_SCANCODE_DOWN: return Act::Down;
  case SDL_SCANCODE_LEFT: return Act::Left;
  case SDL_SCANCODE_RIGHT: return Act::Right;
  case SDL_SCANCODE_RETURN:
  case SDL_SCANCODE_KP_ENTER:
  case SDL_SCANCODE_SPACE: return Act::Confirm;
  case SDL_SCANCODE_ESCAPE:
  case SDL_SCANCODE_BACKSPACE: return Act::Back;
  case SDL_SCANCODE_DELETE: return Act::Clear;
  case SDL_SCANCODE_PAGEUP: return Act::Previous;
  case SDL_SCANCODE_PAGEDOWN:
  case SDL_SCANCODE_TAB: return Act::Next;
  default: return Act::Count;
  }
}

Act fixed_button(SDL_GamepadButton BUTTON) {
  switch (BUTTON) {
  case SDL_GAMEPAD_BUTTON_DPAD_UP: return Act::Up;
  case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return Act::Down;
  case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return Act::Left;
  case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return Act::Right;
  case SDL_GAMEPAD_BUTTON_SOUTH:
  // for a player who gave the bottom button to Cancel and nothing to Confirm
  case SDL_GAMEPAD_BUTTON_START: return Act::Confirm;
  case SDL_GAMEPAD_BUTTON_EAST: return Act::Back;
  case SDL_GAMEPAD_BUTTON_WEST: return Act::Clear;
  case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return Act::Previous;
  case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return Act::Next;
  default: return Act::Count;
  }
}

void press_fixed(Act ACT, bool DOWN, bool REPEAT) {
  if (ACT == Act::Count) return;
  if (DOWN && !REPEAT) QUEUE.push_back(ACT);
  FIXED_DOWN[static_cast<size_t>(ACT)] = DOWN;
}

void close_page();

// true when one of the player's bindings has something to do here
bool take_bound(const input::InputEvent &EVENT) {
  const binding::MappingResult RESULT = BOUND.process(EVENT);
  bool USED = false;
  std::vector<Act> FOUND;
  for (const Control &C : controls()) {
    if (std::find(RESULT.targets.begin(), RESULT.targets.end(), C.ID) != RESULT.targets.end()) USED = true;
    for (const binding::ControlChange &CHANGE : RESULT.changes) {
      if (CHANGE.control != C.ID || CHANGE.reason != binding::ControlChange::Reason::Input) continue;
      if (CHANGE.value * C.SIGN > 0.5f && CHANGE.previousValue * C.SIGN <= 0.5f) FOUND.push_back(C.ACT);
    }
  }
  // a trigger can be the button and the analog value of L at once
  std::sort(FOUND.begin(), FOUND.end());
  QUEUE.insert(QUEUE.end(), FOUND.begin(), std::unique(FOUND.begin(), FOUND.end()));
  return USED;
}

void take_axis(const input::InputEvent::AxisChanged &AXIS) {
  const auto turn = [](Act ACT, bool DOWN) {
    if (DOWN != FIXED_DOWN[static_cast<size_t>(ACT)]) press_fixed(ACT, DOWN, false);
  };
  if (AXIS.axis == SDL_GAMEPAD_AXIS_LEFTX) {
    turn(Act::Left, AXIS.value < -0.5f);
    turn(Act::Right, AXIS.value > 0.5f);
  } else if (AXIS.axis == SDL_GAMEPAD_AXIS_LEFTY) {
    turn(Act::Up, AXIS.value < -0.5f);
    turn(Act::Down, AXIS.value > 0.5f);
  }
}

void toggle(bool FROM_PAD) {
  if (fepor_option_tools()) {
    fepor_options_tools_toggle();
  } else if (OPEN) {
    close_page();
  } else {
    fepor_page_open(static_cast<FeporPageId>(PAGE), 0);
    if (FROM_PAD) COLUMN = Column::Controller;
  }
}

// true for an event of the menu button on the controller of port 1. a button the game uses as well stays the game's, as in a profile
// from before the menu had a button
bool take_menu_button(const input::InputEvent &EVENT) {
  if (EVENT.source.kind != input::InputSource::Kind::Controller) return false;
  if (EVENT.payload.is<input::InputEvent::Cancelled>()) {
    static_cast<void>(MENU_STATE.reset());
    return false;
  }
  const auto SET = aurora::pad::binding_set(0);
  if (!SET || !SET->references(EVENT.source.id)) return false;
  if (SET != MENU_STATE.bindings()) static_cast<void>(MENU_STATE.set_bindings(SET));
  const binding::ControlId MENU = fepor_controls::menu_control();
  const binding::MappingResult RESULT = MENU_STATE.process(EVENT);
  if (std::find(RESULT.targets.begin(), RESULT.targets.end(), MENU) == RESULT.targets.end()) return false;
  if (std::any_of(RESULT.targets.begin(), RESULT.targets.end(), fepor_controls::game_control)) return false;
  for (const binding::ControlChange &CHANGE : RESULT.changes) {
    if (CHANGE.control != MENU || CHANGE.reason != binding::ControlChange::Reason::Input) continue;
    if (CHANGE.value > 0.5f && CHANGE.previousValue <= 0.5f) toggle(true);
  }
  return true;
}

input::EventResult on_event(const input::InputEvent &EVENT, void *) {
  using Kind = input::InputSource::Kind;
  const Kind KIND = EVENT.source.kind;
  if (const auto *KEY = EVENT.payload.get_if<input::InputEvent::KeyChanged>(); KEY && KEY->scancode == SDL_SCANCODE_F1) {
    if (KEY->pressed && !KEY->repeat) toggle(false);
    return input::EventResult::Consume;
  }
  if (take_menu_button(EVENT)) return input::EventResult::Consume;
  if (!OPEN || LIVE || KIND == Kind::Device) return input::EventResult::Pass;
  if (EVENT.payload.is<input::InputEvent::Cancelled>()) {
    static_cast<void>(BOUND.process(EVENT));
    FIXED_DOWN.fill(false);
    MOUSE.DOWN = false;
    return input::EventResult::Pass;
  }
  if (const auto *POINTER = EVENT.payload.get_if<input::InputEvent::PointerChanged>()) {
    using Phase = input::InputEvent::PointerChanged::Phase;
    MOUSE.MOVED = MOUSE.MOVED || MOUSE.X != POINTER->position.x || MOUSE.Y != POINTER->position.y;
    MOUSE.X = POINTER->position.x;
    MOUSE.Y = POINTER->position.y;
    if (POINTER->phase == Phase::Down && (KIND == Kind::Touch || POINTER->button == SDL_BUTTON_LEFT)) MOUSE.PRESSED = MOUSE.DOWN = true;
    if (POINTER->phase == Phase::Up || POINTER->phase == Phase::Cancel) MOUSE.DOWN = false;
    return input::EventResult::Consume;
  }
  if (const auto *SCROLL = EVENT.payload.get_if<input::InputEvent::Scroll>()) {
    MOUSE.WHEEL += SCROLL->delta.y;
    return input::EventResult::Consume;
  }
  if (KIND != Kind::Keyboard && KIND != Kind::Controller) return input::EventResult::Pass;
  const bool USED = take_bound(EVENT);
  if (const auto *KEY = EVENT.payload.get_if<input::InputEvent::KeyChanged>()) {
    if (!USED || !KEY->pressed) press_fixed(fixed_key(KEY->scancode), KEY->pressed, KEY->repeat);
    return input::EventResult::Consume;
  }
  if (const auto *BUTTON = EVENT.payload.get_if<input::InputEvent::ButtonChanged>()) {
    if (!USED || !BUTTON->pressed) press_fixed(fixed_button(BUTTON->button), BUTTON->pressed, false);
    return input::EventResult::Consume;
  }
  if (const auto *AXIS = EVENT.payload.get_if<input::InputEvent::AxisChanged>()) {
    if (!USED) take_axis(*AXIS);
    return input::EventResult::Consume;
  }
  return input::EventResult::Pass;
}

bool captures(const input::InputSource &SOURCE, void *) { return OPEN && !LIVE && SOURCE.kind != input::InputSource::Kind::Device; }

input::PointerMode pointer_mode(void *) { return OPEN && !LIVE ? input::PointerMode::Visible : input::PointerMode::None; }

// the presses of this frame, with the repeats of what is held
std::vector<Act> take_presses() {
  std::vector<Act> OUT;
  OUT.swap(QUEUE);
  std::array<bool, ACTS> DOWN = FIXED_DOWN;
  for (const Control &C : controls()) {
    if (BOUND.value(C.ID) * C.SIGN > 0.5f) DOWN[static_cast<size_t>(C.ACT)] = true;
  }
  // a stick is rarely pushed straight up or down, and sideways changes what the cursor passes
  if (DOWN[static_cast<size_t>(Act::Up)] || DOWN[static_cast<size_t>(Act::Down)]) {
    DOWN[static_cast<size_t>(Act::Left)] = DOWN[static_cast<size_t>(Act::Right)] = false;
    std::erase_if(OUT, [](Act ACT) { return ACT == Act::Left || ACT == Act::Right; });
  }
  for (const Act ACT : {Act::Up, Act::Down, Act::Left, Act::Right}) {
    const size_t i = static_cast<size_t>(ACT);
    DOWN_FRAMES[i] = DOWN[i] ? DOWN_FRAMES[i] + 1 : 0;
    if (DOWN_FRAMES[i] > REPEAT_AFTER && (DOWN_FRAMES[i] - REPEAT_AFTER) % REPEAT_EVERY == 0) OUT.push_back(ACT);
  }
  return OUT;
}

bool held(Act ACT) { return DOWN_FRAMES[static_cast<size_t>(ACT)] > 0; }

void close_page() {
  if (!OPEN) return;
  OPEN = false;
  fepor_controls::stop_waiting();
  if (SLIDING) fepor_controls::save_settings();
  SLIDING = false;
  std::printf("fepor: page closed at tick %llu\n", fepor_tick_count());
}

// --- the rows ---

struct Row {
  enum class Kind { Input, Choice, Slider, Press };
  std::string NAME;
  std::string HELP;
  Kind KIND = Kind::Press;
  // Input
  int SLOT = 0;
  // Choice: side by side, or one between two arrows
  std::vector<std::string> CHOICES;
  int NOW = 0;
  bool ARROWS = false;
  bool RESTART = false;
  // Slider, 0 to 1
  float PART = 0;
  std::string AMOUNT;
  bool ENABLED = true;
  // Choice and Slider: the new choice, or a part of the slider's length
  std::function<void(int)> CHOOSE;
  std::function<void(float)> SLIDE;
  std::function<void()> PRESS;
};

struct Note {
  std::string TEXT;
  bool HEAD;
};

int pc_row(FeporOption ID) {
  for (int i = 0; i < fepor_pc::ROWS; i++) {
    if (fepor_pc::row(i).ID == ID) return i;
  }
  return 0;
}

// a switch of the option registry with the words of its PC Settings row
Row switch_row(FeporOption ID) {
  const int INDEX = pc_row(ID);
  const Lang LANG = language();
  static const fepor_pc::Words ON = {{"On", "An", "Oui", "Sí", "Sì"}}, OFF = {{"Off", "Aus", "Non", "No", "No"}};
  Row R;
  R.KIND = Row::Kind::Choice;
  R.NAME = fepor_pc::name(INDEX, LANG, [](const char *KEY) { return std::string(KEY); });
  R.HELP = fepor_pc::help(INDEX, LANG);
  R.CHOICES = {fepor_pc::encode(ON.IN[static_cast<int>(LANG)]), fepor_pc::encode(OFF.IN[static_cast<int>(LANG)])};
  R.NOW = fepor_pc::active(INDEX);
  R.RESTART = fepor_pc::restart(INDEX);
  R.ENABLED = fepor_pc::enabled(INDEX);
  R.CHOOSE = [INDEX, NOW = R.NOW](int CHOICE) {
    if (CHOICE != NOW && fepor_pc::step(INDEX, CHOICE - NOW)) fepor_options::save_staged();
  };
  return R;
}

Row press_row(Word NAME, Word HELP, bool ENABLED, std::function<void()> PRESS) {
  Row R;
  R.NAME = say(NAME);
  R.HELP = say(HELP);
  R.ENABLED = ENABLED;
  R.PRESS = std::move(PRESS);
  return R;
}

Row port_row() {
  Row R;
  R.KIND = Row::Kind::Choice;
  R.ARROWS = true;
  R.NAME = say(Word::Controller);
  R.HELP = say(Word::PortHelp);
  R.CHOICES = fepor_controls::ports(&R.NOW);
  for (size_t i = 0; i < R.CHOICES.size(); i++) R.CHOICES[i] = fepor_pc::encode(R.CHOICES[i]);
  R.CHOICES[0] = R.CHOICES[0].empty() ? say(Word::PortAuto) : say(Word::PortAuto) + ": " + R.CHOICES[0];
  R.CHOICES[1] = say(Word::PortNone);
  R.CHOOSE = fepor_controls::choose_port;
  return R;
}

Row zone_row(Word NAME, Word HELP, float fepor_controls::Settings::*FIELD, float LEAST, float MOST) {
  Row R;
  fepor_controls::Settings NOW{};
  R.KIND = Row::Kind::Slider;
  R.NAME = say(NAME);
  R.HELP = say(HELP);
  R.ENABLED = fepor_controls::read_settings(&NOW);
  R.PART = R.ENABLED ? std::clamp((NOW.*FIELD - LEAST) / (MOST - LEAST), 0.0f, 1.0f) : 0.0f;
  R.AMOUNT = R.ENABLED ? std::to_string(static_cast<int>(std::lround(NOW.*FIELD * 100))) + " %" : "-";
  R.SLIDE = [=](float PART) {
    fepor_controls::Settings NEW{};
    if (!fepor_controls::read_settings(&NEW)) return;
    // whole hundredths
    NEW.*FIELD = std::round((LEAST + std::clamp(PART, 0.0f, 1.0f) * (MOST - LEAST)) * 100) / 100;
    fepor_controls::change_settings(NEW);
    SLIDING = true;
  };
  return R;
}

// where control_rows() has Confirm
constexpr int CONFIRM_ROW = 1;

std::vector<Row> control_rows() {
  using fepor_controls::clear_all;
  using fepor_controls::reset_all;
  std::vector<Row> OUT = {port_row()};
  // the order of the page: what the buttons do, the port's own button, then the sticks
  static const char *const ORDER[] = {"a", "b", "x", "y", "z", "start", "l", "r", "menu", "stick_up", "stick_down", "stick_left",
                                      "stick_right", "cstick_up", "cstick_down", "cstick_left", "cstick_right", "dpad_up", "dpad_down",
                                      "dpad_left", "dpad_right"};
  for (const char *KEY : ORDER) {
    Row R;
    R.KIND = Row::Kind::Input;
    for (int i = 0; i < fepor_controls::slot_count(); i++) {
      if (std::strcmp(fepor_controls::slot_key(i), KEY) == 0) R.SLOT = i;
    }
    R.NAME = fepor_page::slot_name(KEY, language());
    R.HELP = fepor_page::slot_help(KEY, language());
    OUT.push_back(R);
  }
  const bool PAD = fepor_controls::controller_connected();
  OUT.push_back(zone_row(Word::StickZone, Word::StickZoneHelp, &fepor_controls::Settings::STICK, 0.0f, 0.5f));
  OUT.push_back(zone_row(Word::CameraZone, Word::CameraZoneHelp, &fepor_controls::Settings::CAMERA, 0.0f, 0.5f));
  OUT.push_back(zone_row(Word::Trigger, Word::TriggerHelp, &fepor_controls::Settings::TRIGGER, 0.1f, 1.0f));
  OUT.push_back(press_row(Word::ResetKeys, Word::ResetKeysHelp, true, [] { reset_all(Column::Keyboard); }));
  OUT.push_back(press_row(Word::ResetPad, Word::ResetPadHelp, PAD, [] { reset_all(Column::Controller); }));
  OUT.push_back(press_row(Word::ClearKeys, Word::ClearKeysHelp, true, [] { clear_all(Column::Keyboard); }));
  OUT.push_back(press_row(Word::ClearPad, Word::ClearPadHelp, PAD, [] { clear_all(Column::Controller); }));
  return OUT;
}

void reset_options() {
  for (int i = 0; i < fepor_option_count(); i++) {
    if (!fepor_options::def(i).SESSION && fepor_options::layer(i) == fepor_options::Layer::Saved) fepor_options::reset_saved(i);
  }
}

std::vector<Row> rows() {
  switch (PAGE) {
  case FEPOR_PAGE_CONTROLS: return control_rows();
  case FEPOR_PAGE_TEXTURES: {
    FeporTextureStats PACK;
    fepor_textures_stats(&PACK);
    return {switch_row(FEPOR_OPT_GRAPHICS_TEXTURE_PACK),
            press_row(Word::ReadAgain, Word::ReadAgainHelp, PACK.PACK_ON != 0, fepor_textures_reload),
            switch_row(FEPOR_OPT_GRAPHICS_TEXTURE_DUMP)};
  }
  default: return {press_row(Word::ResetOptions, Word::ResetOptionsHelp, true, reset_options)};
  }
}

std::string folder(const char *PATH) { return *PATH ? fepor_pc::encode(PATH) : say(Word::NoFolder); }

std::vector<Note> notes() {
  std::vector<Note> OUT;
  if (PAGE == FEPOR_PAGE_TEXTURES) {
    FeporTextureStats PACK;
    fepor_textures_stats(&PACK);
    OUT.push_back({say(Word::PackFolder) + std::to_string(PACK.PACK_FILES), true});
    OUT.push_back({folder(fepor_textures_pack_dir()), false});
    if (fepor_options::start_value(FEPOR_OPT_GRAPHICS_TEXTURE_DUMP).I) {
      // the dump is written into aurora's cache folder while the game runs, the shutdown moves it
      static unsigned int COUNT;
      if (FRAME % 300 == 1) COUNT = fepor_textures_live_dump_files();
      OUT.push_back({say(Word::DumpLive) + std::to_string(COUNT), true});
      OUT.push_back({folder(fepor_textures_live_dump_dir()), false});
    }
    OUT.push_back({say(Word::DumpFolder), true});
    OUT.push_back({folder(fepor_textures_dump_dir()), false});
  } else if (PAGE == FEPOR_PAGE_HELP) {
    const std::string FILE = fepor_options::options_file_path();
    const std::string FOLDER = FILE.substr(0, FILE.find_last_of("/\\"));
    OUT.push_back({say(Word::Version), true});
    OUT.push_back({fepor_page::version(), false});
    OUT.push_back({say(Word::UserFolder), true});
    OUT.push_back({folder(FOLDER.c_str()), false});
    OUT.push_back({say(Word::GuideFile), true});
    OUT.push_back({folder(fepor_options_guide_path()), false});
  }
  return OUT;
}

// --- drawing ---

ImDrawList *LIST;
// where the 608 by 448 page sits in the window
float LEFT, TOP, SCALE_X, SCALE_Y, WINDOW_WIDTH, WINDOW_HEIGHT;
// the pixels of the screen in one of the page's lines
float DENSITY;
float COVER;

struct Hit {
  float X0, Y0, X1, Y1;
  std::function<void()> HOVER;
  std::function<void()> PRESS;
  // a slider follows the pointer, 0 to 1 over the box's width
  std::function<void(float)> DRAG;
};
// what the last frame drew is what the player pointed at
std::vector<Hit> HITS;
std::vector<Hit> NEW_HITS;
std::function<void(float)> DRAGGING;
float DRAG_X0, DRAG_X1;

struct Colour {
  float R, G, B, A;
};
constexpr Colour WHITE{1, 1, 1, 1};
constexpr Colour BLACK{0, 0, 0, 1};
constexpr Colour GREY{0.5f, 0.55f, 0.5f, 1};
constexpr Colour GOLD{0xD4 / 255.0f, 0xC8 / 255.0f, 0x84 / 255.0f, 1};
constexpr Colour TEAL{0x5B / 255.0f, 1, 0xE2 / 255.0f, 1};
// the plain page
constexpr Colour PLAIN_GROUND{0.05f, 0.17f, 0.12f, 1};
constexpr Colour PLAIN_PANEL{0.01f, 0.09f, 0.04f, 1};
constexpr Colour PLAIN_BANNER{0.72f, 0.66f, 0.38f, 1};
constexpr Colour PLAIN_FRAME{0.62f, 0.64f, 0.62f, 1};
constexpr Colour PLAIN_WOOD{0.29f, 0.2f, 0.09f, 1};

Colour with_alpha(Colour C, float A) { return {C.R, C.G, C.B, C.A * A}; }

ImU32 pack_colour(const Colour &C) {
  const auto part = [](float V) { return static_cast<int>(std::clamp(V, 0.0f, 1.0f) * 255.0f + 0.5f); };
  return IM_COL32(part(C.R), part(C.G), part(C.B), part(C.A * COVER));
}

ImVec2 place(float X, float Y) { return ImVec2(LEFT + X * SCALE_X, TOP + Y * SCALE_Y); }

// a wave of the game's clock-driven effects, on the page's own frames
float seconds() { return static_cast<float>(FRAME) / 60.0f; }
float wave(float PERIOD) { return 0.5f + 0.5f * std::sin(6.2831853f * seconds() / PERIOD); }

// the green of a chosen value, palette entry 0x14 of the game
Colour chosen() {
  const float V = 132.0f * wave(1.5f);
  return {(32.0f + V) / 255.0f, (120.0f + V) / 255.0f, (32.0f + V) / 255.0f, 1};
}

void box(float X0, float Y0, float X1, float Y1, const Colour &UP, const Colour &DOWN) {
  LIST->AddRectFilledMultiColor(place(X0, Y0), place(X1, Y1), pack_colour(UP), pack_colour(UP), pack_colour(DOWN), pack_colour(DOWN));
}

// a sprite over a box of the window. U0 to V1 are parts of the picture, swapped to mirror it
void picture_at(Sprite ID, ImVec2 A, ImVec2 B, const Colour &C, float U0 = 0, float V0 = 0, float U1 = 1, float V1 = 1) {
  const Atlas::Place &P = SPRITE_SHEET.PLACES[ID];
  const auto uv = [&](float U, float V) {
    return ImVec2((P.X + U * P.WIDTH) / SPRITE_SHEET.WIDTH, (P.Y + V * P.HEIGHT) / SPRITE_SHEET.HEIGHT);
  };
  LIST->AddImage(SPRITE_SHEET.TEXTURE, A, B, uv(U0, V0), uv(U1, V1), pack_colour(C));
}

void picture(Sprite ID, float X, float Y, float W, float H, const Colour &C = WHITE, bool MIRROR = false) {
  picture_at(ID, place(X, Y), place(X + W, Y + H), C, MIRROR ? 1.0f : 0.0f, 0, MIRROR ? 0.0f : 1.0f, 1);
}

void picture(Sprite ID, float X, float Y, const Colour &C = WHITE) {
  const Atlas::Place &P = SPRITE_SHEET.PLACES[ID];
  picture(ID, X, Y, static_cast<float>(P.WIDTH), static_cast<float>(P.HEIGHT), C);
}

constexpr float PLAIN_SIZE = 20.0f;

// the font's own codes as utf-8, for ImGui's font on the plain page
std::string to_utf8(const std::string &TEXT) {
  std::string OUT;
  for (const unsigned char C : TEXT) {
    const int CODE = C >= 0xA0 ? C + 0x20 : C;
    if (CODE < 0x80) {
      OUT += static_cast<char>(CODE);
    } else {
      OUT += static_cast<char>(0xC0 | CODE >> 6);
      OUT += static_cast<char>(0x80 | (CODE & 0x3F));
    }
  }
  return OUT;
}

float text_width(const std::string &TEXT, float SIZE = 1) {
  if (ART_READY) return FONT.width(TEXT) * SIZE;
  return ImGui::GetFont()->CalcTextSizeA(PLAIN_SIZE * SIZE * SCALE_Y, 1.0e6f, 0, to_utf8(TEXT).c_str()).x / SCALE_X;
}

// returns where it ends
float text(const std::string &TEXT, float X, float Y, const Colour &C, float SIZE = 1) {
  const ImU32 INK = pack_colour(C);
  if (!ART_READY) {
    LIST->AddText(ImGui::GetFont(), PLAIN_SIZE * SIZE * SCALE_Y, place(X, Y + 3 * SIZE), INK, to_utf8(TEXT).c_str());
    return X + text_width(TEXT, SIZE);
  }
  const Sheet &SHEET = font_sheet(DENSITY * SIZE);
  for (const unsigned char CODE : TEXT) {
    const fepor_page::Glyph &G = FONT.GLYPHS[CODE];
    if (G.WIDTH && G.HEIGHT) {
      const Atlas::Place &P = SHEET.PLACES[CODE];
      // the picture has a clear pixel of the font around the glyph
      const float AT_X = X + (G.LEFT - 1) * SIZE, AT_Y = Y + (FONT.ASCENT - G.TOP - 1) * SIZE;
      LIST->AddImage(SHEET.TEXTURE, place(AT_X, AT_Y), place(AT_X + (G.WIDTH + 2) * SIZE, AT_Y + (G.HEIGHT + 2) * SIZE),
                     ImVec2(P.X / SHEET.WIDTH, P.Y / SHEET.HEIGHT),
                     ImVec2((P.X + P.WIDTH) / SHEET.WIDTH, (P.Y + P.HEIGHT) / SHEET.HEIGHT), INK);
    }
    X += G.ADVANCE * SIZE;
  }
  return X;
}

// smaller, and in the end without its middle, so it keeps inside WIDTH
float text_in(std::string TEXT, float X, float Y, float WIDTH, const Colour &C, float SIZE = 1) {
  constexpr float LEAST = 0.6f;
  const float NEEDED = text_width(TEXT, SIZE);
  if (NEEDED <= WIDTH) return text(TEXT, X, Y, C, SIZE);
  const float FITTING = std::max(LEAST * SIZE, SIZE * WIDTH / NEEDED);
  if (text_width(TEXT, FITTING) > WIDTH) {
    size_t CUT = TEXT.size() / 3;
    std::string SHORT = TEXT;
    while (TEXT.size() - CUT > 4 && text_width(SHORT, FITTING) > WIDTH) {
      TEXT.erase(CUT, 1);
      SHORT = TEXT.substr(0, CUT) + "..." + TEXT.substr(CUT);
    }
    TEXT = SHORT;
  }
  return text(TEXT, X, Y + (SIZE - FITTING) * 12, C, FITTING);
}

void hit(float X0, float Y0, float X1, float Y1, std::function<void()> PRESS, std::function<void()> HOVER = {},
         std::function<void(float)> DRAG = {}) {
  NEW_HITS.push_back({X0, Y0, X1, Y1, std::move(HOVER), std::move(PRESS), std::move(DRAG)});
}

// one picture in its own shape over the whole window, however wide. its dark sides are painted, so it is never mirrored
void draw_ground() {
  const ImVec2 END(WINDOW_WIDTH, WINDOW_HEIGHT);
  if (!ART_READY) {
    LIST->AddRectFilled(ImVec2(0, 0), END, pack_colour(PLAIN_GROUND));
    return;
  }
  const Atlas::Place &P = SPRITE_SHEET.PLACES[BACKDROP];
  const float HIGH = std::max(WINDOW_WIDTH * P.HEIGHT / P.WIDTH, WINDOW_HEIGHT);
  const float WIDE = HIGH * P.WIDTH / P.HEIGHT;
  const float X = (WINDOW_WIDTH - WIDE) / 2;
  // it rises slowly and meets itself, as behind the game's menus
  const float SHIFT = static_cast<float>(FRAME % 1024) / 1024.0f * HIGH;
  LIST->PushClipRect(ImVec2(0, 0), END);
  for (float Y = -SHIFT; Y < WINDOW_HEIGHT; Y += HIGH) picture_at(BACKDROP, ImVec2(X, Y), ImVec2(X + WIDE, Y + HIGH), WHITE);
  picture_at(SHADE, ImVec2(0, 0), END, with_alpha(BLACK, 0.62f));
  // lines of the old script that come and go
  for (int i = 0; i < 12; i++) {
    const Atlas::Place &LINE = SPRITE_SHEET.PLACES[LINE_0 + i % 8];
    const float AGE = seconds() / 5.0f + i * 0.37f;
    const float PART = 0.5f + 0.5f * std::cos(6.2831853f * AGE);
    const float AT_X = std::fmod(i * 0.381966f + 0.05f, 1.0f) * WINDOW_WIDTH - LINE.WIDTH * SCALE_X * 0.3f;
    float AT_Y = std::fmod(i * 97.0f + 512.0f * 8 - static_cast<float>(FRAME % 8192) / 2, 512.0f) - 32;
    picture_at(static_cast<Sprite>(LINE_0 + i % 8), ImVec2(AT_X, TOP + AT_Y * SCALE_Y),
               ImVec2(AT_X + LINE.WIDTH * SCALE_X, TOP + (AT_Y + LINE.HEIGHT) * SCALE_Y), {0.75f, 0.75f, 1, 0.4f * PART});
  }
  LIST->PopClipRect();
}

// how far the page's own coordinates reach to both sides
float margin() { return LEFT / SCALE_X + 1; }

const Word PAGE_NAMES[] = {Word::Controls, Word::Textures, Word::Help};

void go_to_page(int NEXT) {
  PAGE = (NEXT + FEPOR_PAGE_COUNT) % FEPOR_PAGE_COUNT;
  ASKED = FINISHED = -1;
}

void draw_title(const std::string &HELP) {
  const float SIDE = margin();
  if (ART_READY) {
    // the two halves of the game's banner, and as many more as the window has room for
    for (int i = 0; 304.0f * i < 304 + SIDE; i++) {
      picture(BANNER, 304.0f + 304 * i, 47, 304, 56, WHITE, i % 2 == 0);
      picture(BANNER, -304.0f * i, 47, 304, 56, WHITE, i % 2 != 0);
    }
    picture(PLAQUE, 23, 18);
  } else {
    box(-SIDE, 47, 608 + SIDE, 103, PLAIN_BANNER, PLAIN_BANNER);
    box(-SIDE, 50, 608 + SIDE, 51, PLAIN_WOOD, PLAIN_WOOD);
    box(-SIDE, 99, 608 + SIDE, 100, PLAIN_WOOD, PLAIN_WOOD);
    box(27, 22, 211, 57, GOLD, GOLD);
    box(30, 25, 208, 54, PLAIN_WOOD, PLAIN_WOOD);
  }
  const std::string TITLE = say(PAGE_NAMES[PAGE]);
  const float SIZE = fepor_pc::title_scale(static_cast<int>(text_width(TITLE)));
  const float X = 118 - text_width(TITLE, SIZE) / 2;
  text(TITLE, X + 1, 26, BLACK, SIZE);
  text(TITLE, X, 25, GOLD, SIZE);
  text_in(HELP, 100, 61, 490, BLACK);

  constexpr float SMALL = 0.9f, GAP = 22;
  float AT = 596 - 12;
  for (const Word NAME : PAGE_NAMES) AT -= text_width(say(NAME), SMALL) + GAP;
  const auto arrow = [&](float AT_X, bool RIGHT) {
    if (ART_READY) picture(ARROW, AT_X, 16, 10, 20, WHITE, RIGHT);
    else text(RIGHT ? ">" : "<", AT_X, 15, GOLD);
    hit(AT_X - 6, 10, AT_X + 16, 44, [RIGHT] { go_to_page(PAGE + (RIGHT ? 1 : -1)); });
  };
  arrow(AT - 14, false);
  AT += GAP / 2;
  for (int i = 0; i < FEPOR_PAGE_COUNT; i++) {
    const std::string NAME = say(PAGE_NAMES[i]);
    const float END = text(NAME, AT, 15, i == PAGE ? chosen() : with_alpha(WHITE, 0.8f), SMALL);
    hit(AT - 8, 10, END + 8, 44, [i] { go_to_page(i); });
    AT = END + GAP;
  }
  arrow(AT - GAP / 2 + 4, true);
}

void draw_panel() {
  if (!ART_READY) {
    box(38, 112, 578, 394, PLAIN_FRAME, PLAIN_FRAME);
    box(40, 114, 576, 392, PLAIN_PANEL, PLAIN_PANEL);
    return;
  }
  picture(PANEL, 32, 108, with_alpha(WHITE, 0.875f));
  picture(CORNER_TL, 32, 107);
  picture(EDGE_T, 68, 108, 474, 8);
  picture(CORNER_TR, 542, 108);
  picture(CORNER_BL, 30, 373);
  picture(EDGE_B, 64, 390, 476, 8);
  picture(CORNER_BR, 540, 373);
  picture(EDGE_L, 32, 124, 8, 258);
  picture(EDGE_R, 575, 124, 8, 258);
}

// the first row's line and the rows that fit
struct Layout {
  float FIRST;
  float PITCH;
  int VISIBLE;
};
Layout layout() { return PAGE == FEPOR_PAGE_CONTROLS ? Layout{137, 30, 8} : Layout{127, 32, 8}; }

constexpr float NAME_X = 66;
constexpr float KEY_X = 252;
constexpr float PAD_X = 392;
constexpr float VALUE_X = 286;
constexpr float RIGHT_X = 544;
constexpr float ROW_HEIGHT = 26;

void select(int ROW) {
  if (ROW == ROW_AT[PAGE]) return;
  ROW_AT[PAGE] = ROW;
  ASKED = FINISHED = -1;
}

void draw_cursor(float Y) {
  if (ART_READY) {
    const Colour C = with_alpha(TEAL, (25 + 50 * wave(1.5f)) / 255.0f);
    picture(GLOW_END, 50, Y + 1, C);
    picture(GLOW_MIDDLE, 90, Y + 1, 110, 24, C);
    picture(GLOW_END, 200, Y + 1, 40, 24, C, true);
    const float S = 4 * (1 + std::cos(6.2831853f * seconds() / 0.5f));
    picture(HAND, 14 - S, Y + 12 + S / 2);
  } else {
    box(50, Y + 1, 240, Y + 25, with_alpha(TEAL, 0.25f), with_alpha(TEAL, 0.25f));
    text(">", 48, Y, GOLD);
  }
}

void press_input(const Row &R) {
  fepor_controls::wait_for_input(R.SLOT, COLUMN);
}

// a wide cell for the shapes that need one: shoulder buttons, and keys with a name
int cells_for(const fepor_art::Icon &I) {
  using Shape = fepor_art::Kind;
  if (I.KIND == Shape::Bumper || I.KIND == Shape::Trigger || I.KIND == Shape::Plate) return 2;
  return I.KIND == Shape::Key && I.TEXT.size() > 2 ? 2 : 1;
}

// a prompt with its left edge at X. returns its width, and only measures without DRAW
float draw_prompt(const fepor_art::Prompt &PROMPT, int CELLS, float X, float Y, bool DRAW = true) {
  const ButtonPicture &B = button_picture(PROMPT, CELLS, DENSITY);
  if (DRAW) {
    const Atlas::Place &P = B.SHEET.PLACES[0];
    LIST->AddImage(B.SHEET.TEXTURE, place(X - B.LEFT, Y), place(X - B.LEFT + 24 * CELLS, Y + 24), ImVec2(P.X / B.SHEET.WIDTH, P.Y / B.SHEET.HEIGHT),
                   ImVec2((P.X + P.WIDTH) / B.SHEET.WIDTH, (P.Y + P.HEIGHT) / B.SHEET.HEIGHT), pack_colour(WHITE));
  }
  return B.WIDTH;
}

// what is bound, as icons, and as text where there is no icon
void draw_labels(const std::vector<fepor_controls::Label> &LABELS, float X, float Y, float WIDTH, const Colour &C) {
  if (LABELS.empty()) {
    text("-", X, Y, GREY);
    return;
  }
  const float END = X + WIDTH;
  for (const fepor_controls::Label &L : LABELS) {
    if (X > END - 20) break;
    if (L.ICON.KIND != fepor_art::Kind::None && can_upload()) {
      X += draw_prompt({{L.ICON}}, cells_for(L.ICON), X, Y + 1) + 6;
    } else {
      X = text_in(L.TEXT, X, Y, END - X, C) + 8;
    }
  }
}

// the light behind the binding that a press changes, as behind the row's name
void draw_cell_light(float X, float Y, float WIDTH) {
  const Colour C = with_alpha(TEAL, (60 + 60 * wave(1.5f)) / 255.0f);
  if (!ART_READY) {
    box(X, Y + 1, X + WIDTH, Y + 25, C, C);
    return;
  }
  picture(GLOW_END, X, Y + 1, C);
  if (WIDTH > 80) picture(GLOW_MIDDLE, X + 40, Y + 1, WIDTH - 80, 24, C);
  picture(GLOW_END, X + WIDTH - 40, Y + 1, 40, 24, C, true);
}

void draw_input(const Row &R, int INDEX, float Y) {
  const bool PAD = fepor_controls::controller_connected();
  for (const Column COL : {Column::Keyboard, Column::Controller}) {
    const bool KEYS = COL == Column::Keyboard;
    const float X = KEYS ? KEY_X : PAD_X, END = KEYS ? PAD_X : RIGHT_X, WIDTH = END - X - 8;
    const bool HERE = INDEX == ROW_AT[PAGE] && COL == COLUMN;
    if (HERE) draw_cell_light(X - 12, Y, 100);
    if (fepor_controls::waiting(R.SLOT, COL)) {
      text_in(say(KEYS ? Word::PressKey : Word::PressButton), X, Y, WIDTH, with_alpha(GOLD, 0.5f + 0.5f * wave(1.0f)));
    } else if (!KEYS && !PAD) {
      text("-", X, Y, HERE ? chosen() : GREY);
    } else {
      draw_labels(fepor_controls::labels(R.SLOT, COL, language()), X, Y, WIDTH, HERE ? chosen() : WHITE);
    }
    const auto point = [INDEX, COL] {
      select(INDEX);
      COLUMN = COL;
    };
    hit(X - 6, Y, END - 6, Y + ROW_HEIGHT, [R, point] {
      point();
      press_input(R);
    }, point);
  }
}

void draw_choice(const Row &R, float Y, bool HERE) {
  const Colour DIM = R.ENABLED ? WHITE : GREY;
  if (R.ARROWS) {
    const float X = KEY_X + 14, WIDTH = RIGHT_X - X - 16;
    const float END = text_in(R.CHOICES[R.NOW], X, Y, WIDTH, HERE ? chosen() : DIM);
    const int LAST = static_cast<int>(R.CHOICES.size()) - 1;
    const auto arrow = [&](float AT_X, bool RIGHT, bool SHOWN) {
      if (!SHOWN) return;
      if (ART_READY) picture(ARROW_SMALL, AT_X, Y + 5, 8, 16, WHITE, RIGHT);
      else text(RIGHT ? ">" : "<", AT_X, Y, GOLD);
      hit(AT_X - 6, Y, AT_X + 14, Y + ROW_HEIGHT, [R, RIGHT] { R.CHOOSE(R.NOW + (RIGHT ? 1 : -1)); });
    };
    arrow(KEY_X, false, R.NOW > 0);
    arrow(END + 6, true, R.NOW < LAST);
    return;
  }
  float X = VALUE_X;
  for (size_t i = 0; i < R.CHOICES.size(); i++) {
    const float END = text(R.CHOICES[i], X, Y, !R.ENABLED ? GREY : static_cast<int>(i) == R.NOW ? chosen() : WHITE);
    if (R.ENABLED) hit(X - 8, Y, END + 8, Y + ROW_HEIGHT, [R, i] { R.CHOOSE(static_cast<int>(i)); });
    X = END + 24;
  }
  if (R.RESTART) text_in(fepor_pc::restart_note(language()), X, Y, RIGHT_X - X, GREY);
}

void draw_slider(const Row &R, float Y) {
  constexpr float X = KEY_X - 2, WIDTH = 208;
  const Colour C = R.ENABLED ? WHITE : with_alpha(WHITE, 0.4f);
  if (ART_READY) {
    picture(BAR, X, Y + 4, C);
    picture_at(BAR_FILL, place(X + 4, Y + 8), place(X + 4 + WIDTH * R.PART, Y + 16), C, 0, 0, WIDTH * R.PART / 216, 0.5f);
  } else {
    box(X, Y + 5, X + WIDTH + 8, Y + 19, PLAIN_FRAME, PLAIN_FRAME);
    box(X + 1, Y + 6, X + WIDTH + 7, Y + 18, BLACK, BLACK);
    box(X + 4, Y + 8, X + 4 + WIDTH * R.PART, Y + 16, with_alpha(TEAL, 0.8f), with_alpha(TEAL, 0.8f));
  }
  text(R.AMOUNT, X + WIDTH + 18, Y, R.ENABLED ? WHITE : GREY);
  if (R.ENABLED) hit(X + 4, Y, X + 4 + WIDTH, Y + ROW_HEIGHT, {}, {}, R.SLIDE);
}

void press_twice(const Row &R, int INDEX) {
  if (!R.ENABLED) return;
  if (PAGE == FEPOR_PAGE_TEXTURES || ASKED == INDEX) {
    R.PRESS();
    ASKED = -1;
    FINISHED = INDEX;
  } else {
    ASKED = INDEX;
    FINISHED = -1;
  }
}

void draw_scrollbar(int COUNT, int VISIBLE) {
  constexpr float X = 549, Y = 136, KNOB = 74, TRAVEL = 152;
  const float AT = Y + TRAVEL * TOP_AT[PAGE] / (COUNT - VISIBLE);
  if (ART_READY) {
    picture(KNOB_TOP, X, AT);
    picture(KNOB_MIDDLE, X, AT + 4, 16, 62);
    picture(KNOB_BOTTOM, X, AT + 66);
  } else {
    box(X + 5, Y, X + 11, Y + TRAVEL + KNOB, BLACK, BLACK);
    box(X + 5, AT, X + 11, AT + KNOB, with_alpha(TEAL, 0.7f), with_alpha(TEAL, 0.7f));
  }
  // the knob's middle goes where the pointer is
  hit(X - 4, Y - 4, X + 20, Y + TRAVEL + KNOB + 4, [=] {
    const float PART = std::clamp(((MOUSE.Y - TOP) / SCALE_Y - Y - KNOB / 2) / TRAVEL, 0.0f, 1.0f);
    TOP_AT[PAGE] = static_cast<int>(std::lround(PART * (COUNT - VISIBLE)));
    select(std::clamp(ROW_AT[PAGE], TOP_AT[PAGE], TOP_AT[PAGE] + VISIBLE - 1));
  });
}

void draw_rows(const std::vector<Row> &ROWS) {
  const Layout L = layout();
  if (PAGE == FEPOR_PAGE_CONTROLS) {
    constexpr float SMALL = 0.8f;
    text(say(Word::Keyboard), KEY_X, 117, GOLD, SMALL);
    text(say(Word::Controller), PAD_X, 117, GOLD, SMALL);
  }
  const int COUNT = static_cast<int>(ROWS.size());
  for (int i = TOP_AT[PAGE]; i < std::min(COUNT, TOP_AT[PAGE] + L.VISIBLE); i++) {
    const Row &R = ROWS[i];
    const float Y = L.FIRST + (i - TOP_AT[PAGE]) * L.PITCH;
    const bool HERE = i == ROW_AT[PAGE];
    if (HERE) draw_cursor(Y);
    // the boxes of the values lie over this one
    hit(NAME_X - 10, Y, RIGHT_X, Y + ROW_HEIGHT, [R, i] {
      select(i);
      if (R.KIND == Row::Kind::Press) press_twice(R, i);
    }, [i] { select(i); });
    text_in(R.NAME, NAME_X, Y, (PAGE == FEPOR_PAGE_CONTROLS ? KEY_X : VALUE_X) - NAME_X - 6, R.ENABLED ? WHITE : GREY);
    switch (R.KIND) {
    case Row::Kind::Input: draw_input(R, i, Y); break;
    case Row::Kind::Choice: draw_choice(R, Y, HERE); break;
    case Row::Kind::Slider: draw_slider(R, Y); break;
    case Row::Kind::Press:
      if (ASKED == i) text_in(say(Word::Again), VALUE_X, Y, RIGHT_X - VALUE_X, GOLD);
      if (FINISHED == i) text_in(say(Word::Done), VALUE_X, Y, RIGHT_X - VALUE_X, chosen());
      break;
    }
  }
  if (COUNT > L.VISIBLE) draw_scrollbar(COUNT, L.VISIBLE);
  float Y = L.FIRST + COUNT * L.PITCH + 10;
  for (const Note &NOTE : notes()) {
    text_in(NOTE.TEXT, NAME_X, Y, RIGHT_X - NAME_X, NOTE.HEAD ? GREY : WHITE, NOTE.HEAD ? 0.8f : 0.85f);
    Y += NOTE.HEAD ? 22 : 28;
  }
}

void act(Act ACT, const std::vector<Row> &ROWS);

// what a hint line of the game shows for an icon code now (port_button_icons.cpp): the button of the device used last that is bound to
// it, or the GameCube's own picture. with nothing bound it is the key or the button that works whatever is bound. returns the width,
// and only measures without DRAW
float draw_sign(int CODE, SDL_Scancode KEY, SDL_GamepadButton BUTTON, float X, float Y, bool DRAW) {
  using aurora::binding::PhysicalInput;
  if (!can_upload()) return 0;
  // L and R turn the pages
  const std::vector<int> CODES = CODE == 0x2D ? std::vector<int>{0x2D, 0x2F} : std::vector<int>{CODE};
  const bool PICTURES = CODE && fepor_icons::kind() == fepor_icons::Kind::GameCube && ART_READY;
  float WIDTH = 0;
  for (const int EACH : CODES) {
    const fepor_art::Prompt &PROMPT = fepor_icons::code_prompt(EACH);
    if (CODE && !PROMPT.ICONS.empty()) {
      WIDTH += (WIDTH > 0 ? 2 : 0);
      WIDTH += draw_prompt(PROMPT, PROMPT.ICONS.size() == 1 ? cells_for(PROMPT.ICONS[0]) : 1, X + WIDTH, Y, DRAW);
    } else if (PICTURES) {
      int CELL, CELLS;
      if (!fepor_icons::adapter_cell(EACH, &CELL, &CELLS)) {
        CELL = EACH;
        CELLS = CODE == 0x2D ? 2 : 1;
      }
      // the pair of wide pictures has room at its ends
      const float FROM = WIDTH > 0 ? WIDTH - 8 : CELLS == 2 ? -4.0f : 0.0f;
      for (int i = 0; DRAW && i < CELLS; i++) picture(static_cast<Sprite>(SIGN_FIRST + CELL - fepor_icons::FIRST_CODE + i), X + FROM + 24 * i, Y);
      WIDTH = FROM + 24.0f * CELLS;
    }
  }
  if (WIDTH > 0 || KEY == SDL_SCANCODE_UNKNOWN) return WIDTH;
  PhysicalInput INPUT;
  INPUT.control = PhysicalInput::Key{KEY};
  if (CODE && fepor_icons::kind() != fepor_icons::Kind::Keyboard && fepor_icons::pad_in_use()) INPUT.control = PhysicalInput::GamepadButton{BUTTON};
  const fepor_art::Icon FIXED = fepor_icons::input_icon(INPUT);
  return FIXED.KIND == fepor_art::Kind::None ? 0 : draw_prompt({{FIXED}}, cells_for(FIXED), X, Y, DRAW);
}

// the line of buttons, each of which can be clicked
void draw_hints(const std::vector<Row> &ROWS) {
  const float SIDE = margin();
  box(-SIDE, 390, 608 + SIDE, 420, with_alpha(BLACK, 0), BLACK);
  box(-SIDE, 420, 608 + SIDE, 450, BLACK, with_alpha(BLACK, 0));
  // the game's icon code of what a hint asks for, and the key and the button that do it whatever is bound
  struct Hint {
    int CODE;
    SDL_Scancode KEY;
    SDL_GamepadButton BUTTON;
    Word NAME;
    Act DOES;
  };
  std::vector<Hint> HINTS;
  const bool WAITING = fepor_controls::waiting();
  if (WAITING) {
    HINTS = {{0, SDL_SCANCODE_ESCAPE, SDL_GAMEPAD_BUTTON_INVALID, Word::Back, Act::Back}};
  } else {
    const Row::Kind KIND = ROWS[ROW_AT[PAGE]].KIND;
    const bool ACROSS = KIND == Row::Kind::Choice || KIND == Row::Kind::Slider;
    HINTS.push_back({KIND == Row::Kind::Input ? 0x38 : 0x35, SDL_SCANCODE_UNKNOWN, SDL_GAMEPAD_BUTTON_INVALID, Word::Select, Act::Count});
    HINTS.push_back({ACROSS ? 0x36 : 0x27, ACROSS ? SDL_SCANCODE_UNKNOWN : SDL_SCANCODE_RETURN, SDL_GAMEPAD_BUTTON_SOUTH, Word::Change, Act::Confirm});
    if (KIND == Row::Kind::Input) HINTS.push_back({0x2B, SDL_SCANCODE_DELETE, SDL_GAMEPAD_BUTTON_WEST, Word::Clear, Act::Clear});
    HINTS.push_back({0x2D, SDL_SCANCODE_TAB, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, Word::Page, Act::Next});
    HINTS.push_back({0x28, SDL_SCANCODE_ESCAPE, SDL_GAMEPAD_BUTTON_EAST, Word::Back, Act::Back});
  }
  constexpr float GAP = 16, TIGHT = 3;
  // draws the sign of a hint, or only measures it
  const auto sign = [&](const Hint &H, float X, float Y, bool DRAW) { return draw_sign(H.CODE, H.KEY, H.BUTTON, X, Y, DRAW); };
  float WIDTH = -GAP;
  for (const Hint &H : HINTS) WIDTH += sign(H, 0, 0, false) + TIGHT + text_width(say(H.NAME)) + GAP;
  const float SIZE = std::min(1.0f, 596 / WIDTH);
  float X = 304 - WIDTH * SIZE / 2;
  const float Y = FROM_MENU ? 405.0f : 402.0f;
  for (const Hint &H : HINTS) {
    const float START = X;
    X += sign(H, X, Y + 1, true) + TIGHT;
    X = text(say(H.NAME), X, Y, WHITE, SIZE);
    if (H.DOES != Act::Count) hit(START - 6, Y - 4, X + 6, Y + 26, [ACT = H.DOES] { act(ACT, rows()); });
    X += GAP * SIZE;
  }
  if (!FROM_MENU) {
    const std::string LINE = say(Word::Elsewhere);
    const float SIZE = std::min(0.75f, 580 / text_width(LINE));
    text(LINE, 304 - text_width(LINE, SIZE) / 2, 430, with_alpha(WHITE, 0.75f), SIZE);
  }
}

// --- what a press does ---

void act(Act ACT, const std::vector<Row> &ROWS) {
  // the wait takes every press itself. Escape and a click come here only as the hint's own click
  if (fepor_controls::waiting()) {
    if (ACT == Act::Back) fepor_controls::stop_waiting();
    return;
  }
  const int COUNT = static_cast<int>(ROWS.size());
  const Row &R = ROWS[std::min(ROW_AT[PAGE], COUNT - 1)];
  const Layout L = layout();
  if (ACT != Act::Back) LEAVING = false;
  switch (ACT) {
  case Act::Up:
  case Act::Down: {
    const int NEXT = std::clamp(ROW_AT[PAGE] + (ACT == Act::Down ? 1 : -1), 0, COUNT - 1);
    select(NEXT);
    // the list moves before the cursor reaches its first or last line, as in Options
    int &FIRST = TOP_AT[PAGE];
    if (NEXT <= FIRST) FIRST = std::max(0, NEXT - 1);
    if (NEXT >= FIRST + L.VISIBLE - 1) FIRST = std::clamp(NEXT - L.VISIBLE + 2, 0, std::max(0, COUNT - L.VISIBLE));
    break;
  }
  case Act::Left:
  case Act::Right: {
    const int WAY = ACT == Act::Right ? 1 : -1;
    if (R.KIND == Row::Kind::Input) COLUMN = WAY > 0 ? Column::Controller : Column::Keyboard;
    if (R.KIND == Row::Kind::Choice && R.ENABLED && R.NOW + WAY >= 0 && R.NOW + WAY < static_cast<int>(R.CHOICES.size())) R.CHOOSE(R.NOW + WAY);
    if (R.KIND == Row::Kind::Slider && R.ENABLED) R.SLIDE(R.PART + WAY * 0.02f);
    break;
  }
  case Act::Confirm:
    if (R.KIND == Row::Kind::Input) press_input(R);
    if (R.KIND == Row::Kind::Choice && R.ENABLED) R.CHOOSE((R.NOW + 1) % static_cast<int>(R.CHOICES.size()));
    if (R.KIND == Row::Kind::Press) press_twice(R, ROW_AT[PAGE]);
    break;
  case Act::Clear:
    if (R.KIND == Row::Kind::Input) fepor_controls::clear(R.SLOT, COLUMN);
    break;
  case Act::Previous: go_to_page(PAGE - 1); break;
  case Act::Next: go_to_page(PAGE + 1); break;
  case Act::Back:
    if (!LEAVING && !fepor_controls::can_confirm()) {
      // the row to fix, with the reason above it
      go_to_page(FEPOR_PAGE_CONTROLS);
      ROW_AT[PAGE] = CONFIRM_ROW;
      TOP_AT[PAGE] = 0;
      COLUMN = fepor_controls::controller_connected() ? Column::Controller : Column::Keyboard;
      LEAVING = true;
    } else {
      close_page();
    }
    break;
  default: break;
  }
}

void take_pointer() {
  const float X = (MOUSE.X - LEFT) / SCALE_X, Y = (MOUSE.Y - TOP) / SCALE_Y;
  const Hit *AT = nullptr;
  for (const Hit &H : HITS) {
    if (X >= H.X0 && X < H.X1 && Y >= H.Y0 && Y < H.Y1) AT = &H;
  }
  // the row under a value is what the pointer selects
  if (MOUSE.MOVED && !fepor_controls::waiting()) {
    for (const Hit &H : HITS) {
      if (H.HOVER && X >= H.X0 && X < H.X1 && Y >= H.Y0 && Y < H.Y1) H.HOVER();
    }
  }
  if (MOUSE.PRESSED && AT) {
    if (AT->DRAG) {
      DRAGGING = AT->DRAG;
      DRAG_X0 = AT->X0;
      DRAG_X1 = AT->X1;
    } else if (AT->PRESS) {
      // a press may change the page and the boxes with it
      const std::function<void()> PRESS = AT->PRESS;
      PRESS();
    }
  }
  if (!MOUSE.DOWN) DRAGGING = {};
  if (DRAGGING) DRAGGING((X - DRAG_X0) / (DRAG_X1 - DRAG_X0));
  // aurora counts a turn towards the player as positive. a touchpad sends parts of a line, which add up
  if (const int LINES = static_cast<int>(MOUSE.WHEEL); LINES != 0) {
    MOUSE.WHEEL -= static_cast<float>(LINES);
    const int COUNT = static_cast<int>(rows().size()), VISIBLE = layout().VISIBLE;
    if (COUNT > VISIBLE && !fepor_controls::waiting()) {
      TOP_AT[PAGE] = std::clamp(TOP_AT[PAGE] + LINES, 0, COUNT - VISIBLE);
      select(std::clamp(ROW_AT[PAGE], TOP_AT[PAGE], TOP_AT[PAGE] + VISIBLE - 1));
    }
  }
  MOUSE.MOVED = MOUSE.PRESSED = false;
}

void measure() {
  const ImGuiIO &IO = ImGui::GetIO();
  WINDOW_WIDTH = std::max(1.0f, IO.DisplaySize.x);
  WINDOW_HEIGHT = std::max(1.0f, IO.DisplaySize.y);
  // a 4:3 page in the middle, as large as the window has room for
  const float HIGH = std::min(WINDOW_HEIGHT, WINDOW_WIDTH * 0.75f);
  SCALE_Y = HIGH / 448;
  SCALE_X = HIGH * 4 / 3 / 608;
  LEFT = (WINDOW_WIDTH - 608 * SCALE_X) / 2;
  TOP = (WINDOW_HEIGHT - HIGH) / 2;
  DENSITY = SCALE_Y * IO.DisplayFramebufferScale.y;
}

std::string help_line(const Row &R) {
  if (fepor_controls::waiting()) {
    if (fepor_controls::notice() == Notice::Taken) return say(Word::Taken);
    return say(Word::WaitHelp);
  }
  if (fepor_controls::notice() == Notice::Refused) return say(Word::Refused);
  if (LEAVING) return say(Word::NoConfirm);
  return R.HELP;
}

// --- signs over the game ---

// EVEN gives every digit the room of the widest, so a number that changes keeps its place
int sign_advance(unsigned char CODE, bool EVEN) {
  if (!EVEN || CODE < '0' || CODE > '9') return FONT.GLYPHS[CODE].ADVANCE;
  int MOST = 0;
  for (int i = '0'; i <= '9'; i++) MOST = std::max(MOST, FONT.GLYPHS[i].ADVANCE);
  return MOST;
}

int sign_width(const std::string &TEXT, bool EVEN) {
  int SUM = 0;
  for (const unsigned char CODE : TEXT) SUM += sign_advance(CODE, EVEN);
  return SUM;
}

// white over a shadow DROP pixels down and right. TEXT is in the codes of the game's font, X and Y are pixels of the window
void sign_text(ImDrawList *DRAW, const std::string &TEXT, float LEFT, float Y, float SIZE, float DROP, bool EVEN) {
  const Sheet &SHEET = font_sheet(SIZE);
  for (int PASS = 0; PASS < 2; PASS++) {
    const float OFFSET = PASS == 0 ? DROP : 0.0f;
    const ImU32 INK = PASS == 0 ? IM_COL32(0, 0, 0, 210) : IM_COL32(255, 255, 255, 255);
    float X = LEFT;
    for (const unsigned char CODE : TEXT) {
      const fepor_page::Glyph &G = FONT.GLYPHS[CODE];
      const int ADVANCE = sign_advance(CODE, EVEN);
      if (G.WIDTH && G.HEIGHT) {
        const Atlas::Place &P = SHEET.PLACES[CODE];
        const float AT_X = X + (G.LEFT - 1 + (ADVANCE - G.ADVANCE) / 2.0f) * SIZE + OFFSET;
        const float AT_Y = Y + (FONT.ASCENT - G.TOP - 1) * SIZE + OFFSET;
        DRAW->AddImage(SHEET.TEXTURE, ImVec2(AT_X, AT_Y), ImVec2(AT_X + (G.WIDTH + 2) * SIZE, AT_Y + (G.HEIGHT + 2) * SIZE),
                       ImVec2(P.X / SHEET.WIDTH, P.Y / SHEET.HEIGHT),
                       ImVec2((P.X + P.WIDTH) / SHEET.WIDTH, (P.Y + P.HEIGHT) / SHEET.HEIGHT), INK);
      }
      X += ADVANCE * SIZE;
    }
  }
}

// --- the test driver ---

// FEPOR_TEST_PAGE=<n>:<what>[,...] is a player at the page. while it is closed n is a game tick, while it is open the page's
// frames since the step before, counted once the art is there. what is key=<name>, keydown=<name>, keyup=<name>, button=<name>,
// axis=<name>=<value>, move=<x>=<y> (the page's coordinates), click, release, wheel=<lines>, shot=<name>, or wait, which waits
// for the game to open the page. a key press is let go two frames later
// pad=<step of port_pad_bench.h>, rumble, which waits for a motor of a bench controller to run, stall=<ms>, pause=<ms> (the
// window loses its focus for so long), reset and quit
struct Step {
  unsigned long long AT;
  std::string WHAT;
};
std::vector<Step> STEPS;
size_t STEP_NEXT;
unsigned int STEP_FRAME;
std::vector<std::pair<unsigned int, std::function<void()>>> RELEASES;
std::vector<std::string> SHOTS;
unsigned int TEST_FRAME;

void read_steps() {
  const char *TEXT = std::getenv("FEPOR_TEST_PAGE");
  // the program a reset starts again must not reset too
  if (!TEXT || OSGetResetCode()) return;
  std::stringstream LINES(TEXT);
  std::string ITEM;
  while (std::getline(LINES, ITEM, ',')) {
    const size_t COLON = ITEM.find(':');
    if (COLON != std::string::npos) STEPS.push_back({std::strtoull(ITEM.c_str(), nullptr, 10), ITEM.substr(COLON + 1)});
  }
}

void push_key(const std::string &NAME, bool DOWN) {
  std::string WORDS = NAME;
  std::replace(WORDS.begin(), WORDS.end(), '_', ' ');
  SDL_Event EVENT;
  SDL_zero(EVENT);
  EVENT.type = DOWN ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
  EVENT.key.scancode = SDL_GetScancodeFromName(WORDS.c_str());
  EVENT.key.key = SDL_GetKeyFromScancode(EVENT.key.scancode, SDL_KMOD_NONE, false);
  EVENT.key.down = DOWN;
  if (EVENT.key.scancode == SDL_SCANCODE_UNKNOWN) std::fprintf(stderr, "fepor: test page has no key %s\n", NAME.c_str());
  SDL_PushEvent(&EVENT);
}

void push_mouse(Uint32 TYPE) {
  SDL_Event EVENT;
  SDL_zero(EVENT);
  EVENT.type = TYPE;
  if (TYPE == SDL_EVENT_MOUSE_MOTION) {
    EVENT.motion.x = MOUSE.X;
    EVENT.motion.y = MOUSE.Y;
  } else {
    EVENT.button.button = SDL_BUTTON_LEFT;
    EVENT.button.down = TYPE == SDL_EVENT_MOUSE_BUTTON_DOWN;
    EVENT.button.clicks = 1;
    EVENT.button.x = MOUSE.X;
    EVENT.button.y = MOUSE.Y;
  }
  SDL_PushEvent(&EVENT);
}

void run_step(const std::string &WHAT) {
  const size_t EQUALS = WHAT.find('=');
  const std::string KIND = WHAT.substr(0, EQUALS), VALUE = EQUALS == std::string::npos ? "" : WHAT.substr(EQUALS + 1);
  if (KIND == "key") {
    push_key(VALUE, true);
    RELEASES.push_back({TEST_FRAME + 2, [VALUE] { push_key(VALUE, false); }});
  } else if (KIND == "keydown" || KIND == "keyup") {
    push_key(VALUE, KIND == "keydown");
  } else if (KIND == "button") {
    fepor_controls_test_press(VALUE.c_str(), 1);
    RELEASES.push_back({TEST_FRAME + 2, [VALUE] { fepor_controls_test_press(VALUE.c_str(), 0); }});
  } else if (KIND == "axis") {
    const size_t SPLIT = VALUE.find('=');
    fepor_controls_test_axis(VALUE.substr(0, SPLIT).c_str(), std::atoi(VALUE.c_str() + SPLIT + 1));
  } else if (KIND == "move") {
    float X = 0, Y = 0;
    if (std::sscanf(VALUE.c_str(), "%f=%f", &X, &Y) == 2) {
      // the pointer's place is set by the event, this only turns the page's coordinates into the window's
      const Pointer KEEP = MOUSE;
      MOUSE.X = LEFT + X * SCALE_X;
      MOUSE.Y = TOP + Y * SCALE_Y;
      push_mouse(SDL_EVENT_MOUSE_MOTION);
      MOUSE = KEEP;
    }
  } else if (KIND == "click" || KIND == "release") {
    push_mouse(KIND == "click" ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP);
  } else if (KIND == "wheel") {
    SDL_Event EVENT;
    SDL_zero(EVENT);
    EVENT.type = SDL_EVENT_MOUSE_WHEEL;
    EVENT.wheel.y = static_cast<float>(std::atof(VALUE.c_str()));
    SDL_PushEvent(&EVENT);
  } else if (KIND == "pad") {
    // a step of the bench controllers (port_pad_bench.h)
    int OK = 0;
    if (!fepor_controls_fixture(VALUE.c_str(), &OK) || !OK) std::fprintf(stderr, "fepor: test page step %s failed\n", WHAT.c_str());
  } else if (KIND == "stall") {
    SDL_Delay(static_cast<Uint32>(std::atoi(VALUE.c_str())));
  } else if (KIND == "pause") {
    fepor_test_pause(static_cast<unsigned int>(std::atoi(VALUE.c_str())));
  } else if (KIND == "quit") {
    SDL_Event EVENT;
    SDL_zero(EVENT);
    EVENT.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&EVENT);
  } else if (KIND == "reset") {
    OSResetSystem(OS_RESET_HOTRESET, 0, FALSE);
  } else if (KIND == "shot") {
    SHOTS.push_back(VALUE);
  } else if (KIND != "wait" && KIND != "rumble") {
    std::fprintf(stderr, "fepor: unknown test page step %s\n", WHAT.c_str());
  }
  std::printf("fepor: test page %s\n", WHAT.c_str());
}

void run_test() {
  TEST_FRAME++;
  for (size_t i = 0; i < RELEASES.size();) {
    if (RELEASES[i].first > TEST_FRAME) {
      i++;
      continue;
    }
    RELEASES[i].second();
    RELEASES.erase(RELEASES.begin() + static_cast<std::ptrdiff_t>(i));
  }
  if (STEP_NEXT >= STEPS.size()) return;
  const Step &S = STEPS[STEP_NEXT];
  const bool HELD_OPEN = OPEN && !LIVE;
  if (HELD_OPEN && !LOAD_DONE) {
    STEP_FRAME = FRAME;
    return;
  }
  if (S.WHAT == "wait" && !OPEN) return;
  if (S.WHAT == "rumble") {
    FeporBenchRumble MOTORS;
    fepor_bench_rumble(&MOTORS);
    if (!MOTORS.RUNNING) return;
  }
  if (HELD_OPEN ? FRAME - STEP_FRAME < S.AT : fepor_tick_count() < S.AT) return;
  STEP_NEXT++;
  STEP_FRAME = FRAME;
  run_step(S.WHAT);
}

} // namespace

extern "C" {

void fepor_page_init(void) {
  LIVE = std::getenv("FEPOR_TEST_PAGE_LIVE") != nullptr;
  read_steps();
  input::LayerDescriptor DESC;
  DESC.label = "fepor.page";
  // over the game and everything of the port, under ImGui and a wait for a key
  DESC.priority = 150;
  DESC.onEvent = on_event;
  DESC.capturesSource = captures;
  DESC.pointerMode = pointer_mode;
  LAYER = input::register_layer(DESC);
}

void fepor_page_shutdown(void) {
  if (LOADING.valid()) LOADING.wait();
}

void fepor_page_open(FeporPageId WANTED, int MENU) {
  if (OPEN) return;
  OPEN = true;
  FROM_MENU = MENU != 0;
  PAGE = std::clamp(static_cast<int>(WANTED), 0, FEPOR_PAGE_COUNT - 1);
  ASKED = FINISHED = -1;
  LEAVING = false;
  FRAME = STEP_FRAME = 0;
  STATS.OPENED++;
  BOUND = binding::State(aurora::pad::binding_set(0));
  QUEUE.clear();
  FIXED_DOWN.fill(false);
  DOWN_FRAMES.fill(0);
  HITS.clear();
  MOUSE = Pointer();
  // F1 is a key, a menu was opened with what the player holds
  COLUMN = MENU && fepor_icons::pad_in_use() ? Column::Controller : Column::Keyboard;
  std::printf("fepor: page %d opened at tick %llu\n", PAGE, fepor_tick_count());
}

int fepor_page_holds(void) { return OPEN && !LIVE && DRAWABLE; }

void fepor_page_draw(void) {
  run_test();
  if (!OPEN) {
    DRAWABLE = false;
    return;
  }
  DRAWABLE = true;
  FRAME++;
  STATS.DRAWS++;
  take_art();
  measure();
  // the player may have bound a key on this very page
  if (const auto SET = aurora::pad::binding_set(0); SET != BOUND.bindings()) static_cast<void>(BOUND.set_bindings(SET));
  if (PAGE == FEPOR_PAGE_CONTROLS) fepor_controls::page_frame();
  if (!fepor_controls::waiting()) WAIT_SINCE = FRAME;
  if (FRAME - WAIT_SINCE > WAIT_FRAMES) fepor_controls::stop_waiting();
  if (!LIVE) {
    take_pointer();
    for (const Act ACT : take_presses()) {
      if (OPEN) act(ACT, rows());
    }
    if (!OPEN) return;
    if (SLIDING && !MOUSE.DOWN && !held(Act::Left) && !held(Act::Right)) {
      SLIDING = false;
      fepor_controls::save_settings();
    }
  }
  const std::vector<Row> ROWS = rows();
  // FEPOR_TEST_CONTROLS_SCROLL=1 shows the end of the list
  static const bool SCROLL_END = std::getenv("FEPOR_TEST_CONTROLS_SCROLL") != nullptr;
  if (SCROLL_END && LIVE) {
    ROW_AT[PAGE] = static_cast<int>(ROWS.size()) - 1;
    TOP_AT[PAGE] = std::max(0, static_cast<int>(ROWS.size()) - layout().VISIBLE);
  }
  ROW_AT[PAGE] = std::clamp(ROW_AT[PAGE], 0, static_cast<int>(ROWS.size()) - 1);
  LIST = ImGui::GetBackgroundDrawList();
  COVER = LIVE ? 1.0f : std::min(1.0f, static_cast<float>(FRAME) / FADE_FRAMES);
  NEW_HITS.clear();
  draw_ground();
  draw_title(help_line(ROWS[ROW_AT[PAGE]]));
  draw_panel();
  draw_rows(ROWS);
  draw_hints(ROWS);
  HITS.swap(NEW_HITS);
}

void fepor_page_skip(void) { DRAWABLE = false; }

void fepor_page_presented(void) {
  for (const std::string &NAME : SHOTS) fepor_capture_now(NAME.c_str());
  SHOTS.clear();
}

void fepor_page_draw_skip_sign(const char *WORD) {
  if (!WORD || !*WORD) return;
  const ImVec2 DISPLAY = ImGui::GetIO().DisplaySize;
  ImDrawList *DRAW = ImGui::GetForegroundDrawList();
  DRAW->AddRectFilled(ImVec2(0, 0), DISPLAY, IM_COL32(0, 0, 0, 120));
  if (!ensure_font()) {
    const float HEIGHT = DISPLAY.y / 16.0f;
    const ImVec2 TEXT = ImGui::GetFont()->CalcTextSizeA(HEIGHT, 1.0e6f, 0.0f, WORD);
    const ImVec2 AT((DISPLAY.x - TEXT.x) / 2, (DISPLAY.y - TEXT.y) / 2);
    const float EDGE = HEIGHT / 2;
    DRAW->AddRectFilled(ImVec2(AT.x - 2 * EDGE, AT.y - EDGE), ImVec2(AT.x + TEXT.x + 2 * EDGE, AT.y + TEXT.y + EDGE), IM_COL32(0, 0, 0, 170), EDGE);
    DRAW->AddText(ImGui::GetFont(), HEIGHT, AT, IM_COL32(255, 255, 255, 255), WORD);
    return;
  }
  const std::string ENCODED = fepor_pc::encode(WORD);
  const float UNIT = DISPLAY.y / 448.0f;
  const float SIZE = UNIT * 1.15f;
  const float TEXT_W = FONT.width(ENCODED) * SIZE;
  int MIN_Y = FONT.ASCENT, MAX_Y = 0;
  for (const unsigned char CODE : ENCODED) {
    const fepor_page::Glyph &G = FONT.GLYPHS[CODE];
    if (!G.WIDTH || !G.HEIGHT) continue;
    const int TOP = FONT.ASCENT - G.TOP;
    MIN_Y = std::min(MIN_Y, TOP);
    MAX_Y = std::max(MAX_Y, TOP + G.HEIGHT);
  }
  if (MAX_Y <= MIN_Y) {
    MIN_Y = 0;
    MAX_Y = std::max(FONT.ASCENT, 16);
  }
  const float INK_H = (MAX_Y - MIN_Y) * SIZE;
  const float BOX_X = (DISPLAY.x - TEXT_W) / 2.0f;
  const float BOX_Y = (DISPLAY.y - INK_H) / 2.0f;
  const float PAD_X = 28.0f * UNIT;
  const float PAD_Y = 12.0f * UNIT;
  DRAW->AddRectFilled(ImVec2(BOX_X - PAD_X, BOX_Y - PAD_Y), ImVec2(BOX_X + TEXT_W + PAD_X, BOX_Y + INK_H + PAD_Y),
                      IM_COL32(0, 0, 0, 170), 10.0f * UNIT);
  sign_text(DRAW, ENCODED, BOX_X, BOX_Y - MIN_Y * SIZE, SIZE, 1.25f * UNIT, false);
}

int fepor_page_draw_fps(float RATE) {
  if (!ensure_font()) return 0;
  char TEXT[32];
  std::snprintf(TEXT, sizeof(TEXT), "%.1f fps", static_cast<double>(RATE));
  const ImVec2 DISPLAY = ImGui::GetIO().DisplaySize;
  const float UNIT = DISPLAY.y / 448.0f;
  const float SIZE = UNIT * 0.8f;
  const float MARGIN = 8.0f * UNIT;
  // the top of the digits is at the margin
  const float Y = MARGIN - (FONT.ASCENT - FONT.GLYPHS['0'].TOP) * SIZE;
  sign_text(ImGui::GetForegroundDrawList(), TEXT, DISPLAY.x - MARGIN - sign_width(TEXT, true) * SIZE, Y, SIZE, UNIT, true);
  return 1;
}

void fepor_page_stats(FeporPageStats *OUT) {
  *OUT = STATS;
  OUT->OPEN = OPEN;
  OUT->PAGE = PAGE;
  OUT->ROW = ROW_AT[PAGE];
  OUT->TOP = TOP_AT[PAGE];
  OUT->ART = ART_READY;
}

void fepor_page_rows(void (*EMIT)(const char *KEY, const char *VALUE)) {
  for (int i = 0; i < fepor_controls::slot_count(); i++) {
    for (const Column COL : {Column::Keyboard, Column::Controller}) {
      std::string SHOWN;
      for (const fepor_controls::Label &L : fepor_controls::labels(i, COL, Lang::English)) {
        SHOWN += (SHOWN.empty() ? "" : " ") + (L.ICON.KIND == fepor_art::Kind::None ? "text:" + L.TEXT : fepor_icons::describe({{L.ICON}}));
      }
      const std::string KEY = std::string(COL == Column::Keyboard ? "fm1.icon.kb." : "fm1.icon.pad.") + fepor_controls::slot_key(i);
      EMIT(KEY.c_str(), SHOWN.empty() ? "none" : SHOWN.c_str());
    }
  }
}

void fepor_page_hold_done(const FeporPageStats *HOLD) {
  STATS.HOLDS++;
  STATS.HOLD_FRAMES += HOLD->HOLD_FRAMES;
  STATS.TICK_DELTA += HOLD->TICK_DELTA;
  STATS.RETRACE_DELTA += HOLD->RETRACE_DELTA;
  STATS.OS_US = std::max(STATS.OS_US, HOLD->OS_US);
  STATS.GAME_US = std::max(STATS.GAME_US, HOLD->GAME_US);
}

} // extern "C"
