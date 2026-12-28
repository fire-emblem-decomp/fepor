#include "port_options.hpp"
#include "port_options_json.hpp"

#include "game/gfx/fade_modes.h"
#include "game/port_window.h"

#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <dolphin/gx.h>
#include <dolphin/vi.h>

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// the option registry. every option has a name, a group, a description and a default that keeps the original
// behaviour. a value comes from one of three layers: the default, options.json (set in the settings window) and
// --set or FEPOR_SET (never saved). the design follows dusklight's config variables, reduced to what this port needs

namespace fepor_options {
namespace {

constexpr int COUNT = FEPOR_OPT_COUNT;

Value flag(bool ON) {
  Value V;
  V.I = ON ? 1 : 0;
  return V;
}

Value number(int N) {
  Value V;
  V.I = N;
  return V;
}

// the default, then by size. a new size goes to the end of the choices, because options.json holds their number
const int WINDOW_SIZES[] = {0, 4, 1, 5, 2, 6, 3, 7, 8};

const Def DEFS[COUNT] = {
  {FEPOR_OPT_WINDOW_FULLSCREEN, "window.fullscreen", "Window", "Run in a borderless fullscreen window.",
   Type::Bool, flag(false), 0, 1, nullptr, false},
  {FEPOR_OPT_WINDOW_SIZE, "window.size", "Window",
   "Size of the window when it is not fullscreen. Default is 1280x960. A size that does not fit the screen with its title "
   "bar is shown smaller in the same shape.", Type::Choice, number(0), 0, 8,
   "Default|1280x720|1600x900|1920x1080|1024x768|1280x960|1600x1200|2560x1440|3840x2160", false, false, WINDOW_SIZES},
  {FEPOR_OPT_WINDOW_VSYNC, "window.vsync", "Window",
   "Wait for the display's refresh before presenting a frame.", Type::Bool, flag(false),
   0, 1, nullptr, false},
  {FEPOR_OPT_WINDOW_PAUSE_ON_FOCUS_LOST, "window.pause_on_focus_lost", "Window",
   "Stop the game, its clock and its input while the window is not focused or is minimized.", Type::Bool,
   flag(false), 0, 1, nullptr, false},
  {FEPOR_OPT_GRAPHICS_LOCK_ASPECT, "graphics.lock_aspect", "Graphics",
   "Keep the game's own picture shape in a window of another shape, with bars at the sides. Off stretches the picture "
   "to fill the window.",
   Type::Bool, flag(false), 0, 1, nullptr, false},
  {FEPOR_OPT_GRAPHICS_RESOLUTION, "graphics.resolution", "Graphics",
   "Size of the game's internal picture. Auto follows the window, the others render at that multiple of the original "
   "size and scale the result.",
   Type::Choice, number(0), 0, 4, "Auto|1x|2x|3x|4x", false},
  {FEPOR_OPT_GRAPHICS_RESAMPLER, "graphics.resampler", "Graphics",
   "How the game's picture is scaled to the window when Resolution is not Auto. Sharp uses area averaging to keep "
   "upscaled pixels crisp and downscaling clean. Smooth uses standard bilinear filtering.",
   Type::Choice, number(1), 0, 1, "Smooth|Sharp", false},
  {FEPOR_OPT_GRAPHICS_MSAA, "graphics.msaa", "Graphics",
   "Multisample anti-aliasing of the 3D scenes. Costs graphics memory and speed.", Type::Choice, number(0), 0, 1,
   "Off|4x", false, true},
  {FEPOR_OPT_GRAPHICS_FRAME_INTERPOLATION, "graphics.frame_interpolation", "Graphics",
   "Show extra frames between the game's own 50 or 60 per second, so the camera moves smoothly on a faster display. The "
   "choice is the rate to aim for. The game itself, its input and its sound run as before, and the extra frames only "
   "move the 3D scene with the camera. Menus, text and the 2D layer keep the game's own rate.",
   Type::Choice, number(0), 0, 5, "Off|100 Hz|120 Hz|144 Hz|165 Hz|240 Hz", false},
  {FEPOR_OPT_GRAPHICS_WIDESCREEN, "graphics.widescreen", "Graphics",
   "Show the game in the shape of the window instead of a stretched 4:3 picture. The 3D scenes fill the whole "
   "window, menus, text and the HUD keep their proportions in the middle, and the map camera slides sideways near a "
   "map edge so the extra width shows map instead of the empty space past it.",
   Type::Bool, flag(false), 0, 1, nullptr, false},
  {FEPOR_OPT_GRAPHICS_WIDESCREEN_HUD, "graphics.widescreen_hud", "Graphics",
   "Where the on screen panels sit in a widescreen picture. Edges moves the map's terrain, objective and button hint "
   "panels and the battle HP plates out to the sides of the window, Centred keeps them in the middle where the "
   "original has them. Only acts while Widescreen is on.",
   Type::Choice, number(0), 0, 1, "Edges|Centred", false},
  {FEPOR_OPT_GRAPHICS_WIDESCREEN_BACKGROUNDS, "graphics.widescreen_backgrounds", "Graphics",
   "On zooms full screen pictures, such as conversations, rooms and event pictures, so that they fill a widescreen "
   "picture. Off keeps them in their original 4:3 shape in the middle with black bars at the sides. Menu backdrops, "
   "maps and battles are not affected. Only acts while Widescreen is on.",
   Type::Bool, flag(true), 0, 1, nullptr, false},
  {FEPOR_OPT_GRAPHICS_TEXTURE_PACK, "graphics.texture_pack", "Textures",
   "Draw the game's textures from the pictures in the textures folder beside options.json. Files are PNG or DDS named "
   "like the ones Texture dump writes, so a pack author dumps first and then paints over the files. An empty folder "
   "changes nothing. Applies at once.",
   Type::Bool, flag(false), 0, 1, nullptr, false},
  {FEPOR_OPT_GRAPHICS_TEXTURE_DUMP, "graphics.texture_dump", "Textures",
   "Write every texture the game draws as a DDS file named the way a texture pack needs. The files appear in the "
   "texture_dump folder beside options.json once the game closes. Textures a loaded pack already replaces are not "
   "written. Slows the game a little while it runs.",
   Type::Bool, flag(false), 0, 1, nullptr, false, true},
  {FEPOR_OPT_GAME_LANGUAGE, "game.language", "Game",
   "The console language the game reports at start up. A new save file records it.",
   Type::Choice, number(0), 0, 4, "English|German|French|Spanish|Italian", false, true},
  {FEPOR_OPT_GAME_SKIP_INTRO, "game.skip_intro", "Game",
   "Skip the wait on the first logo screen and the opening movie, as if you had pressed a button on each. The three timed logos still show.",
   Type::Bool, flag(false), 0, 1, nullptr, false},
  {FEPOR_OPT_GAME_INSTANT_TEXT, "game.instant_text", "Game",
   "Show every dialogue line at once, whatever text speed the save uses.", Type::Bool, flag(false), 0, 1, nullptr,
   false},
  {FEPOR_OPT_GAME_FAST_TRANSITIONS, "game.fast_transitions", "Game",
   "Shorten the screen fades, wipes, the chapter title card, the pauses between scenes, the walks and camera moves of event "
   "scenes and the waits in battle scenes before and after the fight. Fast cuts them to a third of their length, Instant to as "
   "little as a frame, but the title card stays for about a second and a half. Dialogue, menus, battle animations, your own and the enemy's moves and loading are not touched.",
   Type::Choice, number(0), 0, 2, "Off|Fast|Instant", false},
  {FEPOR_OPT_GAME_BATTLE_SPEED, "game.battle_speed", "Game",
   "How fast the battle scenes play: the motions, the camera, the effects, the HP and experience bars and the sounds that go "
   "with them. The result of a battle stays the same. Dialogue, the level up panel and the music keep their speed.",
   Type::Choice, number(0), 0, 3, "1x|1.5x|2x|3x", false},
  {FEPOR_OPT_GAME_HOLD_A_SPEED, "game.hold_a_speed", "Game",
   "Hold A: 2x speed. While the A button, or the key set for it, is held, battles and moves on the map run at twice their speed, the "
   "waits before, in and after a battle are cut, and a sign in the corner shows the speed. It all goes back to normal when you let go. A "
   "tap changes nothing, dialogue and panels still wait for a new press, and the music keeps its speed.",
   Type::Bool, flag(true), 0, 1, nullptr, false},
  {FEPOR_OPT_GAME_SKIP_ENEMY_PHASE, "game.skip_enemy_phase", "Game",
   "Skip with Start. In a battle it skips that battle, and on the map, while the enemy or an ally army moves, everything up to your own "
   "turn. The game plays every move and battle by its own rules, only unseen, and stops for a level up, dialogue, events and "
   "anything that needs an answer.",
   Type::Bool, flag(true), 0, 1, nullptr, false},
  {FEPOR_OPT_GAME_MAP_SPEED, "game.map_speed", "Game",
   "How fast units walk and fight on the map, yours and theirs, with the camera moves and pauses between. The cursor and the "
   "menus keep their speed.",
   Type::Choice, number(0), 0, 3, "1x|1.5x|2x|3x", false},
  {FEPOR_OPT_AUDIO_MASTER_VOLUME, "audio.master_volume", "Audio",
   "Volume of everything the game plays, the movies included. 100 is the original level and 0 is silence. It stacks "
   "on the game's own BGM and SE settings, which stay as they are in the save.",
   Type::Int, number(100), 0, 100, nullptr, false},
  {FEPOR_OPT_AUDIO_MUSIC_VOLUME, "audio.music_volume", "Audio",
   "Volume of the music, both the songs the game plays itself and the streamed themes, before the master volume. "
   "The sound of the movies is not part of it and follows the master volume only.",
   Type::Int, number(100), 0, 100, nullptr, false},
  {FEPOR_OPT_AUDIO_SFX_VOLUME, "audio.sfx_volume", "Audio",
   "Volume of the sound effects, before the master volume.", Type::Int, number(100), 0, 100, nullptr, false},
  {FEPOR_OPT_UI_FPS_OVERLAY, "ui.fps_overlay", "Interface",
   "Show the rate of presented frames in the top right corner.", Type::Bool, flag(false), 0, 1, nullptr, false},
  {FEPOR_OPT_UI_BUTTON_ICONS, "ui.button_icons", "Interface",
   "The button pictures in the game's texts, menus, tutorials, the map's corner and on the title screen. Auto shows the buttons of the "
   "controller or keyboard you used last, with the bindings you set, and the others always show that set. GameCube is the original.",
   Type::Choice, number(0), 0, 5, "Auto|GameCube|Xbox|PlayStation|Switch|Keyboard", false},
  {FEPOR_OPT_UI_SHOW_SETTINGS, "ui.show_settings", "Interface",
   "Open the page F1 opens at start.", Type::Bool, flag(false), 0, 1, nullptr,
   true},
  {FEPOR_OPT_UI_SETTINGS_TAB, "ui.settings_tab", "Interface",
   "The page to open with, Controls or Textures. The others are groups of the list FEPOR_TOOLS=1 gives F1.", Type::Choice, number(0), 0, 6,
   "Window|Graphics|Game|Interface|Audio|Controls|Textures", true},
};

struct State {
  bool HAS_SAVED = false;
  bool HAS_OVERRIDE = false;
  Value SAVED;
  Value OVERRIDE;
};

State STATES[COUNT];
// a staged change waits for fepor_options_commit to reach aurora. STAGED_FROM is the value aurora has meanwhile
bool STAGED[COUNT];
Value STAGED_FROM[COUNT];
// a staged change is not in options.json yet
bool UNSAVED;
// frames until a write that failed is tried again, 0 for none
constexpr int RETRY_FRAMES = 50;
int RETRY_IN;
// what the player has changed in this run, and what the file is to hold
bool CHANGED[COUNT];
State FILED[COUNT];
// set once aurora is up, so a change made before that is left to the start configuration
bool AURORA_UP;
std::string FILE_PATH;
// entries of options.json this build does not know, or whose value was unusable, written back unchanged
JsonEntries EXTRAS;
int APPLIED_VSYNC;
int APPLIED_PAUSE;
int APPLIED_RESAMPLER;
// the value each option had when the game started, for the options that are read only then
Value START_VALUES[COUNT];
// the text speed that shows a line at once
constexpr unsigned char TEXT_SPEED_INSTANT = 3;
unsigned int TEXT_READS;
unsigned int TEXT_OVERRIDES;
FeporFadeStats FADE_STATS;

// a change a test makes at a game tick, <tick>:<option>=<value> in the environment
struct TestChange {
  unsigned long long TICK;
  int ID;
  Value VALUE;
};
// FEPOR_TEST_AUDIO_VOLUME, the volumes alone, in tick order
std::vector<TestChange> TEST_VOLUMES;
size_t TEST_VOLUME_NEXT;
// FEPOR_TEST_OPTION_AT, any option, in tick order
std::vector<TestChange> TEST_SWITCHES;
size_t TEST_SWITCH_NEXT;

std::string lower(std::string TEXT) {
  std::transform(TEXT.begin(), TEXT.end(), TEXT.begin(), [](unsigned char C) { return (char)std::tolower(C); });
  return TEXT;
}

int find(const std::string &NAME) {
  for (int i = 0; i < COUNT; i++) {
    if (NAME == DEFS[i].NAME) return i;
  }
  return -1;
}

// a value with the default's type, from user text. choices take a label or an index
bool parse_text(const Def &DEF, const std::string &TEXT, Value &OUT, std::string &ERROR) {
  const std::string T = lower(TEXT);
  char *END = nullptr;
  switch (DEF.TYPE) {
  case Type::Bool:
    if (T == "1" || T == "true" || T == "on" || T == "yes") {
      OUT = flag(true);
      return true;
    }
    if (T == "0" || T == "false" || T == "off" || T == "no") {
      OUT = flag(false);
      return true;
    }
    ERROR = "expected 0, 1, true, false, on or off";
    return false;
  case Type::Int:
  case Type::Choice: {
    if (DEF.TYPE == Type::Choice) {
      for (int i = 0; i < choice_count(DEF); i++) {
        if (T == lower(choice_label(DEF, i))) {
          OUT = number(i);
          return true;
        }
      }
      if (DEF.ID == FEPOR_OPT_GRAPHICS_RESAMPLER) {
        if (T == "bilinear") {
          OUT = number(0);
          return true;
        }
        if (T == "area") {
          OUT = number(1);
          return true;
        }
      }
    }
    errno = 0;
    const long N = std::strtol(TEXT.c_str(), &END, 10);
    if (TEXT.empty() || *END || errno || N < DEF.MIN || N > DEF.MAX) {
      ERROR = DEF.TYPE == Type::Choice ? "expected one of " + std::string(DEF.CHOICES) + " or an index from 0 to " +
                                             std::to_string((int)DEF.MAX)
                                       : "expected an integer from " + std::to_string((int)DEF.MIN) + " to " +
                                             std::to_string((int)DEF.MAX);
      return false;
    }
    OUT = number((int)N);
    return true;
  }
  case Type::Float: {
    errno = 0;
    const float F = std::strtof(TEXT.c_str(), &END);
    if (TEXT.empty() || *END || errno || !std::isfinite(F) || F < DEF.MIN || F > DEF.MAX) {
      ERROR = "expected a number from " + std::to_string(DEF.MIN) + " to " + std::to_string(DEF.MAX);
      return false;
    }
    OUT.F = F;
    return true;
  }
  }
  return false;
}

std::string format(const Def &DEF, const Value &VALUE) {
  char BUFFER[64];
  switch (DEF.TYPE) {
  case Type::Bool:
    return VALUE.I ? "1" : "0";
  case Type::Int:
    return std::to_string(VALUE.I);
  case Type::Choice:
    return choice_label(DEF, VALUE.I);
  case Type::Float:
    std::snprintf(BUFFER, sizeof(BUFFER), "%g", (double)VALUE.F);
    return BUFFER;
  }
  return "";
}

// the value as a json scalar
std::string json_scalar(const Def &DEF, const Value &VALUE) {
  switch (DEF.TYPE) {
  case Type::Bool:
    return VALUE.I ? "true" : "false";
  case Type::Choice:
  case Type::Int:
    return std::to_string(VALUE.I);
  case Type::Float:
    return format(DEF, VALUE);
  }
  return "null";
}

// false without a file, or with one that is no use (ERROR says why)
bool read_file(JsonEntries &ENTRIES, std::string &ERROR) {
  std::ifstream IN(std::filesystem::u8path(FILE_PATH), std::ios::binary);
  if (!IN) return false;
  const std::string SRC((std::istreambuf_iterator<char>(IN)), std::istreambuf_iterator<char>());
  return json_read(SRC, ENTRIES, ERROR);
}

void load_file() {
  JsonEntries ENTRIES;
  std::string PROBLEM;
  if (!read_file(ENTRIES, PROBLEM)) {
    if (PROBLEM.empty()) return;
    std::fprintf(stderr, "fepor: options file %s is not usable (%s), keeping it as options.json.bad\n",
                 FILE_PATH.c_str(), PROBLEM.c_str());
    std::error_code CODE;
    std::filesystem::rename(std::filesystem::u8path(FILE_PATH), std::filesystem::u8path(FILE_PATH + ".bad"), CODE);
    return;
  }
  for (const auto &ENTRY : ENTRIES) {
    const int ID = find(ENTRY.first);
    Value VALUE;
    std::string ERROR;
    if (ID < 0 || DEFS[ID].SESSION) {
      std::fprintf(stderr, "fepor: options file has the unknown option %s, keeping it\n", ENTRY.first.c_str());
      EXTRAS.push_back(ENTRY);
    } else if (!parse_text(DEFS[ID], scalar_text(ENTRY.second), VALUE, ERROR)) {
      std::fprintf(stderr, "fepor: options file value for %s is unusable (%s), using the default\n",
                   ENTRY.first.c_str(), ERROR.c_str());
      EXTRAS.push_back(ENTRY);
    } else {
      STATES[ID].HAS_SAVED = true;
      STATES[ID].SAVED = VALUE;
    }
  }
}

// a virus scanner or a sync tool can hold the file for a moment. the next try is a second later, and one when the game ends
void try_again() {
  UNSAVED = true;
  RETRY_IN = RETRY_FRAMES;
}

// takes over what another running game, or an editor, has put into the file since. only what this run changed is written over it
void merge_file() {
  JsonEntries ENTRIES;
  std::string PROBLEM;
  if (!read_file(ENTRIES, PROBLEM)) return;
  State FOUND[COUNT];
  EXTRAS.clear();
  for (const auto &ENTRY : ENTRIES) {
    const int ID = find(ENTRY.first);
    if (ID < 0 || DEFS[ID].SESSION || !parse_text(DEFS[ID], scalar_text(ENTRY.second), FOUND[ID].SAVED, PROBLEM)) EXTRAS.push_back(ENTRY);
    else FOUND[ID].HAS_SAVED = true;
  }
  for (int i = 0; i < COUNT; i++) {
    FILED[i] = STATES[i];
    if (!CHANGED[i] && !DEFS[i].SESSION) FILED[i] = FOUND[i];
  }
}

void save_file() {
  UNSAVED = false;
  RETRY_IN = 0;
  if (FILE_PATH.empty()) return;
  std::copy(std::begin(STATES), std::end(STATES), std::begin(FILED));
  merge_file();
  std::ostringstream OUT;
  OUT << "{\n";
  bool FIRST = true;
  const auto line = [&](const std::string &KEY, const std::string &VALUE) {
    OUT << (FIRST ? "" : ",\n") << "  " << json_string(KEY) << ": " << VALUE;
    FIRST = false;
  };
  for (int i = 0; i < COUNT; i++) {
    if (FILED[i].HAS_SAVED && !DEFS[i].SESSION) line(DEFS[i].NAME, json_scalar(DEFS[i], FILED[i].SAVED));
  }
  for (const auto &EXTRA : EXTRAS) {
    // an unusable value goes once the player picks another
    const int ID = find(EXTRA.first);
    if (ID < 0 || (!CHANGED[ID] && !FILED[ID].HAS_SAVED)) line(EXTRA.first, EXTRA.second);
  }
  OUT << "\n}\n";
  const std::filesystem::path PATH = std::filesystem::u8path(FILE_PATH);
  const std::filesystem::path TEMP = std::filesystem::u8path(FILE_PATH + ".tmp");
  {
    std::ofstream FILE(TEMP, std::ios::binary | std::ios::trunc);
    FILE << OUT.str() << std::flush;
    if (!FILE) {
      std::fprintf(stderr, "fepor: cannot write %s\n", TEMP.string().c_str());
      try_again();
      return;
    }
  }
  std::error_code CODE;
  std::filesystem::rename(TEMP, PATH, CODE);
  if (CODE) {
    std::fprintf(stderr, "fepor: cannot replace %s: %s\n", FILE_PATH.c_str(), CODE.message().c_str());
    try_again();
  }
}

// every option with its values, its default and what it does. the player's file has a head and wrapped lines
std::string guide(bool FILE) {
  std::ostringstream OUT;
  if (FILE) {
    OUT << "What every option does. The game's PC Settings page changes them and options.json beside this file holds what you\n"
           "changed. The names below are the ones in options.json, and --set name=value starts the game with a value once.\n"
           "The game writes this file again at every start.\n";
  }
  std::string GROUP;
  for (const Def &DEF : DEFS) {
    if (FILE && DEF.SESSION) continue;
    if (GROUP != DEF.GROUP) {
      GROUP = DEF.GROUP;
      OUT << (FILE ? "\n" : "") << DEF.GROUP << "\n";
    }
    std::string KIND;
    switch (DEF.TYPE) {
    case Type::Bool: KIND = "0 or 1"; break;
    case Type::Int: KIND = std::to_string((int)DEF.MIN) + " to " + std::to_string((int)DEF.MAX); break;
    case Type::Float: KIND = std::to_string(DEF.MIN) + " to " + std::to_string(DEF.MAX); break;
    case Type::Choice: KIND = DEF.CHOICES; break;
    }
    if (!FILE) {
      char LINE[128];
      std::snprintf(LINE, sizeof(LINE), "  %-22s default %-6s ", DEF.NAME, format(DEF, DEF.DEFAULT).c_str());
      OUT << LINE << DEF.DESC << " [" << KIND << "]\n";
      continue;
    }
    if (DEF.TYPE == Type::Choice) {
      // options.json holds the number of a choice
      KIND.clear();
      for (int i = 0; i < choice_count(DEF); i++) {
        const int CHOICE = listed_choice(DEF, i);
        KIND += (i ? ", " : "") + std::to_string(CHOICE) + " " + choice_label(DEF, CHOICE);
      }
    } else if (DEF.TYPE == Type::Bool) {
      KIND = "true or false";
    }
    const std::string DEFAULT = DEF.TYPE == Type::Bool ? (DEF.DEFAULT.I ? "true" : "false") : format(DEF, DEF.DEFAULT);
    OUT << "\n  " << DEF.NAME << "\n    values: " << KIND << "\n    default: " << DEFAULT
        << (DEF.RESTART ? ", a change counts from the next start" : "") << "\n";
    std::istringstream WORDS(DEF.DESC);
    std::string WORD, LINE;
    while (WORDS >> WORD) {
      if (LINE.size() + WORD.size() > 110) {
        OUT << "    " << LINE << "\n";
        LINE.clear();
      }
      LINE += (LINE.empty() ? "" : " ") + WORD;
    }
    OUT << "    " << LINE << "\n";
  }
  return OUT.str();
}

// puts an option's effective value into effect in aurora. an option is applied when it changes, so a run that leaves
// every option at its default never calls these
void apply(int ID) {
  if (!AURORA_UP) return;
  const Value V = value(ID);
  switch (ID) {
  case FEPOR_OPT_WINDOW_FULLSCREEN:
    VISetWindowFullscreen(V.I != 0);
    break;
  case FEPOR_OPT_WINDOW_VSYNC:
    aurora_enable_vsync(V.I != 0);
    APPLIED_VSYNC = V.I != 0;
    break;
  case FEPOR_OPT_WINDOW_PAUSE_ON_FOCUS_LOST:
    aurora_set_pause_on_focus_lost(V.I != 0);
    APPLIED_PAUSE = V.I != 0;
    break;
  case FEPOR_OPT_GRAPHICS_RESAMPLER:
    aurora_set_resampler(V.I ? SAMPLER_AREA : SAMPLER_BILINEAR);
    APPLIED_RESAMPLER = V.I != 0;
    break;
  case FEPOR_OPT_GRAPHICS_LOCK_ASPECT:
    AuroraSetViewportPolicy(V.I ? AURORA_VIEWPORT_FIT : AURORA_VIEWPORT_STRETCH);
    break;
  case FEPOR_OPT_GRAPHICS_RESOLUTION:
    VISetFrameBufferScale((float)V.I);
    break;
  case FEPOR_OPT_WINDOW_SIZE: {
    unsigned int WIDTH;
    unsigned int HEIGHT;
    fepor_option_window_size(&WIDTH, &HEIGHT);
    fepor_window_set_size(WIDTH, HEIGHT);
    break;
  }
  default:
    break;
  }
}

void set_override(int ID, const Value &VALUE) {
  STATES[ID].HAS_OVERRIDE = true;
  STATES[ID].OVERRIDE = VALUE;
}

std::vector<std::string> split_list(const char *TEXT) {
  std::vector<std::string> OUT;
  std::stringstream LIST(TEXT ? TEXT : "");
  std::string ITEM;
  while (std::getline(LIST, ITEM, ',')) OUT.push_back(ITEM);
  return OUT;
}

// the name=value texts of a start: --set, then FEPOR_SET, so the later one wins
std::vector<std::string> command_line(const char *const *SETS, int SET_COUNT) {
  std::vector<std::string> ARGS(SETS, SETS + SET_COUNT);
  for (const std::string &ITEM : split_list(std::getenv("FEPOR_SET"))) {
    if (!ITEM.empty()) ARGS.push_back(ITEM);
  }
  // FEPOR_LANGUAGE is the older switch for game.language. it counts as an override that --set and FEPOR_SET can replace
  const char *LANGUAGE_ENV = std::getenv("FEPOR_LANGUAGE");
  if (LANGUAGE_ENV && *LANGUAGE_ENV) {
    Value UNUSED;
    std::string ERROR;
    if (parse_text(DEFS[FEPOR_OPT_GAME_LANGUAGE], LANGUAGE_ENV, UNUSED, ERROR)) {
      ARGS.insert(ARGS.begin(), std::string("game.language=") + LANGUAGE_ENV);
    } else {
      std::fprintf(stderr, "fepor: ignoring FEPOR_LANGUAGE=%s (%s)\n", LANGUAGE_ENV, ERROR.c_str());
    }
  }
  return ARGS;
}

// one name=value as an override. false, with a message, when it is no use
bool take_argument(const std::string &ARG) {
  const size_t EQUALS = ARG.find('=');
  const std::string NAME = ARG.substr(0, EQUALS);
  const int ID = find(NAME);
  if (ID < 0) {
    std::fprintf(stderr, "fepor: unknown option %s, run fepor --list-options for the names\n", NAME.c_str());
    return false;
  }
  if (EQUALS == std::string::npos) {
    std::fprintf(stderr, "fepor: option %s needs a value, write %s=<value>\n", NAME.c_str(), NAME.c_str());
    return false;
  }
  Value VALUE;
  std::string ERROR;
  if (!parse_text(DEFS[ID], ARG.substr(EQUALS + 1), VALUE, ERROR)) {
    std::fprintf(stderr, "fepor: bad value for option %s: %s\n", NAME.c_str(), ERROR.c_str());
    return false;
  }
  set_override(ID, VALUE);
  return true;
}

// the changes an environment variable lists, for the options whose name begins with PREFIX
std::vector<TestChange> test_changes(const char *VARIABLE, const std::string &PREFIX) {
  std::vector<TestChange> OUT;
  for (const std::string &ITEM : split_list(std::getenv(VARIABLE))) {
    const size_t COLON = ITEM.find(':');
    const size_t EQUALS = ITEM.find('=');
    const int ID = COLON == std::string::npos || EQUALS == std::string::npos || EQUALS < COLON
                       ? -1
                       : find(ITEM.substr(COLON + 1, EQUALS - COLON - 1));
    Value VALUE;
    std::string ERROR;
    if (ID < 0 || std::string(DEFS[ID].NAME).rfind(PREFIX, 0) != 0 ||
        !parse_text(DEFS[ID], ITEM.substr(EQUALS + 1), VALUE, ERROR)) {
      std::fprintf(stderr, "fepor: ignoring %s entry %s\n", VARIABLE, ITEM.c_str());
      continue;
    }
    OUT.push_back({std::strtoull(ITEM.c_str(), nullptr, 10), ID, VALUE});
  }
  std::stable_sort(OUT.begin(), OUT.end(), [](const TestChange &A, const TestChange &B) { return A.TICK < B.TICK; });
  return OUT;
}

} // namespace

int choice_count(const Def &DEF) {
  if (!DEF.CHOICES) return 0;
  int N = 1;
  for (const char *P = DEF.CHOICES; *P; P++) {
    if (*P == '|') N++;
  }
  return N;
}

std::string choice_label(const Def &DEF, int INDEX) {
  if (!DEF.CHOICES) return std::to_string(INDEX);
  const char *P = DEF.CHOICES;
  for (int i = 0; i < INDEX; i++) {
    P = std::strchr(P, '|');
    if (!P) return std::to_string(INDEX);
    P++;
  }
  const char *END = std::strchr(P, '|');
  return END ? std::string(P, END) : std::string(P);
}

int listed_choice(const Def &DEF, int PLACE) { return DEF.LISTED ? DEF.LISTED[PLACE] : PLACE; }

int listed_place(const Def &DEF, int CHOICE) {
  if (!DEF.LISTED) return CHOICE;
  return static_cast<int>(std::find(DEF.LISTED, DEF.LISTED + choice_count(DEF), CHOICE) - DEF.LISTED);
}

const Def &def(int ID) { return DEFS[ID]; }

Layer layer(int ID) {
  if (STATES[ID].HAS_OVERRIDE) return Layer::Override;
  return STATES[ID].HAS_SAVED ? Layer::Saved : Layer::Default;
}

Value start_value(int ID) { return START_VALUES[ID]; }

Value value(int ID) {
  if (STATES[ID].HAS_OVERRIDE) return STATES[ID].OVERRIDE;
  return STATES[ID].HAS_SAVED ? STATES[ID].SAVED : DEFS[ID].DEFAULT;
}

std::string text(int ID) { return format(DEFS[ID], value(ID)); }

bool set_saved(int ID, const Value &NEW) {
  if (STATES[ID].HAS_OVERRIDE) return false;
  if (DEFS[ID].SESSION) {
    STATES[ID].HAS_SAVED = !(NEW == DEFS[ID].DEFAULT);
    STATES[ID].SAVED = NEW;
    return true;
  }
  const Value OLD = value(ID);
  CHANGED[ID] = true;
  // a value equal to the default is dropped from the file so the file lists only what the player changed
  STATES[ID].HAS_SAVED = !(NEW == DEFS[ID].DEFAULT);
  STATES[ID].SAVED = NEW;
  if (!(OLD == value(ID))) apply(ID);
  save_file();
  return true;
}

bool stage(int ID, const Value &NEW) {
  if (STATES[ID].HAS_OVERRIDE || DEFS[ID].SESSION) return false;
  const Value OLD = value(ID);
  if (OLD == NEW) return true;
  if (!STAGED[ID]) {
    STAGED[ID] = true;
    STAGED_FROM[ID] = OLD;
  }
  CHANGED[ID] = true;
  STATES[ID].HAS_SAVED = !(NEW == DEFS[ID].DEFAULT);
  STATES[ID].SAVED = NEW;
  UNSAVED = true;
  return true;
}

void save_staged() {
  if (UNSAVED) save_file();
}

std::string options_file_path() { return FILE_PATH; }

void reset_saved(int ID) { set_saved(ID, DEFS[ID].DEFAULT); }

} // namespace fepor_options

using namespace fepor_options;

extern "C" {

int fepor_options_init(const char *USER_PATH, const char *const *SETS, int SET_COUNT) {
  FADE_STATS = FeporFadeStats();
  for (int i = 0; i < COUNT; i++) {
    if (DEFS[i].ID != i) {
      std::fprintf(stderr, "fepor: option table out of order at %d (%s)\n", i, DEFS[i].NAME);
      return 0;
    }
  }
  for (State &STATE : STATES) STATE = State();
  std::fill(std::begin(STAGED), std::end(STAGED), false);
  std::fill(std::begin(CHANGED), std::end(CHANGED), false);
  UNSAVED = false;
  RETRY_IN = 0;
  EXTRAS.clear();
  FILE_PATH = USER_PATH && *USER_PATH ? std::string(USER_PATH) + "/options.json" : std::string();
  if (!FILE_PATH.empty()) load_file();

  bool OK = true;
  for (const std::string &ARG : command_line(SETS, SET_COUNT)) OK = take_argument(ARG) && OK;
  for (int i = 0; i < COUNT; i++) START_VALUES[i] = value(i);
  TEST_VOLUMES = test_changes("FEPOR_TEST_AUDIO_VOLUME", "audio.");
  TEST_VOLUME_NEXT = 0;
  TEST_SWITCHES = test_changes("FEPOR_TEST_OPTION_AT", "");
  TEST_SWITCH_NEXT = 0;
  return OK;
}

unsigned int fepor_options_test_audio_tick(unsigned long long TICK) {
  while (TEST_VOLUME_NEXT < TEST_VOLUMES.size() && TICK >= TEST_VOLUMES[TEST_VOLUME_NEXT].TICK) {
    const TestChange &ENTRY = TEST_VOLUMES[TEST_VOLUME_NEXT++];
    set_override(ENTRY.ID, ENTRY.VALUE);
  }
  return static_cast<unsigned int>(TEST_VOLUME_NEXT);
}

unsigned int fepor_options_test_switch_tick(unsigned long long TICK) {
  while (TEST_SWITCH_NEXT < TEST_SWITCHES.size() && TICK >= TEST_SWITCHES[TEST_SWITCH_NEXT].TICK) {
    const TestChange &ENTRY = TEST_SWITCHES[TEST_SWITCH_NEXT++];
    set_override(ENTRY.ID, ENTRY.VALUE);
    apply(ENTRY.ID);
  }
  return static_cast<unsigned int>(TEST_SWITCH_NEXT);
}

// the same override as one FEPOR_TEST_OPTION_AT entry, now. TEXT is <option>=<value>, 0 when it does not parse
int fepor_options_test_set(const char *TEXT) {
  const std::string ITEM = TEXT;
  const size_t EQUALS = ITEM.find('=');
  const int ID = EQUALS == std::string::npos ? -1 : find(ITEM.substr(0, EQUALS));
  Value VALUE;
  std::string ERROR;
  if (ID < 0 || !parse_text(DEFS[ID], ITEM.substr(EQUALS + 1), VALUE, ERROR)) return 0;
  set_override(ID, VALUE);
  apply(ID);
  return 1;
}

void fepor_options_close(void) { save_staged(); }

void fepor_options_commit(void) {
  if (RETRY_IN > 0 && --RETRY_IN == 0) save_staged();
  for (int i = 0; i < COUNT; i++) {
    if (!STAGED[i]) continue;
    STAGED[i] = false;
    if (!(STAGED_FROM[i] == value(i))) apply(i);
  }
}

unsigned int fepor_options_test_audio_applied(void) { return static_cast<unsigned int>(TEST_VOLUME_NEXT); }

void fepor_options_print(void) { std::fputs(guide(false).c_str(), stdout); }

const char *fepor_options_guide_path(void) {
  static std::string PATH;
  PATH = FILE_PATH.empty() ? std::string() : FILE_PATH.substr(0, FILE_PATH.size() - 4) + "txt";
  return PATH.c_str();
}

void fepor_options_write_guide(void) {
  const std::string PATH = fepor_options_guide_path();
  if (PATH.empty()) return;
  const std::filesystem::path FILE = std::filesystem::u8path(PATH);
  const std::string TEXT = guide(true);
  {
    std::ifstream OLD(FILE, std::ios::binary);
    if (OLD && std::string(std::istreambuf_iterator<char>(OLD), {}) == TEXT) return;
  }
  std::ofstream OUT(FILE, std::ios::binary | std::ios::trunc);
  OUT << TEXT;
  if (!OUT) std::fprintf(stderr, "fepor: cannot write %s\n", PATH.c_str());
}

void fepor_option_window_size(unsigned int *WIDTH, unsigned int *HEIGHT) {
  *WIDTH = 0;
  *HEIGHT = 0;
  const std::string LABEL = choice_label(DEFS[FEPOR_OPT_WINDOW_SIZE], value(FEPOR_OPT_WINDOW_SIZE).I);
  unsigned int W = 0;
  unsigned int H = 0;
  if (std::sscanf(LABEL.c_str(), "%ux%u", &W, &H) == 2) {
    *WIDTH = W;
    *HEIGHT = H;
  }
}

// the picture aurora presents is the window's shape unless lock_aspect keeps the game's own, so the factor is that
// shape against the one the original's 4:3 projection was made for. only the en1.wide.factor_milli state row reads it
static float wide_factor(void) {
  if (!AURORA_UP || !value(FEPOR_OPT_GRAPHICS_WIDESCREEN).I) return 1.0f;
  u32 WIDTH = 0;
  u32 HEIGHT = 0;
  AuroraGetRenderSize(&WIDTH, &HEIGHT);
  if (!WIDTH || !HEIGHT) return 1.0f;
  const float REFERENCE = value(FEPOR_OPT_GRAPHICS_LOCK_ASPECT).I ? 608.0f / 448.0f : 4.0f / 3.0f;
  const float FACTOR = ((float)WIDTH / (float)HEIGHT) / REFERENCE;
  return std::fabs(FACTOR - 1.0f) < 0.005f ? 1.0f : FACTOR;
}

float fepor_wide_aspect(float ASPECT) { return ASPECT * wide_factor(); }

void fepor_options_apply_initial(void) {
  AURORA_UP = true;
  APPLIED_VSYNC = value(FEPOR_OPT_WINDOW_VSYNC).I != 0;
  // pause on focus lost is also in the start configuration
  APPLIED_PAUSE = value(FEPOR_OPT_WINDOW_PAUSE_ON_FOCUS_LOST).I != 0;
  APPLIED_RESAMPLER = value(FEPOR_OPT_GRAPHICS_RESAMPLER).I != 0;
  // fullscreen, vsync and the window size are already in aurora's start configuration. lock_aspect and resolution
  // match aurora's defaults when left untouched, while resampler defaults to sharp (area) instead of bilinear
  for (const FeporOption ID : {FEPOR_OPT_GRAPHICS_LOCK_ASPECT, FEPOR_OPT_GRAPHICS_RESOLUTION}) {
    if (layer(ID) != Layer::Default) apply(ID);
  }
  apply(FEPOR_OPT_GRAPHICS_RESAMPLER);
}

int fepor_option_language(void) { return START_VALUES[FEPOR_OPT_GAME_LANGUAGE].I; }

unsigned int fepor_option_msaa_samples(void) { return START_VALUES[FEPOR_OPT_GRAPHICS_MSAA].I ? 4 : 0; }

int fepor_option_int(FeporOption OPTION) { return value(OPTION).I; }

float fepor_option_float(FeporOption OPTION) { return value(OPTION).F; }

unsigned char fepor_option_text_speed(unsigned char SAVED) {
  TEXT_READS++;
  if (value(FEPOR_OPT_GAME_INSTANT_TEXT).I) {
    if (SAVED != TEXT_SPEED_INSTANT) TEXT_OVERRIDES++;
    return TEXT_SPEED_INSTANT;
  }
  return SAVED;
}

// a held A cuts the fades of a battle scene as Instant does
static int (*FADES_CUT)(void);
void fepor_option_cut_fades(int (*TEST)(void)) { FADES_CUT = TEST; }

static int fade_mode() { return FADES_CUT && FADES_CUT() ? FEPOR_TRANSITIONS_INSTANT : fepor_option_transitions(); }

float fepor_option_fade_ticks(float TICKS) {
  const int MODE = fade_mode();
  if (MODE == FEPOR_TRANSITIONS_OFF || TICKS < 2.0f) return TICKS;
  const float GIVEN = MODE == FEPOR_TRANSITIONS_INSTANT ? 1.0f : std::max(1.0f, std::floor(TICKS / 3.0f));
  FADE_STATS.CALLS++;
  FADE_STATS.ASKED += static_cast<unsigned long long>(TICKS);
  FADE_STATS.GIVEN += static_cast<unsigned long long>(GIVEN);
  return GIVEN;
}

void fepor_fade_stats(FeporFadeStats *STATS) { *STATS = FADE_STATS; }

float fepor_option_card_ticks(float TICKS) {
  const int MODE = value(FEPOR_OPT_GAME_FAST_TRANSITIONS).I;
  if (MODE == FEPOR_TRANSITIONS_OFF) return TICKS;
  const float GIVEN = MODE == FEPOR_TRANSITIONS_INSTANT ? 0.0f : TICKS / 3.0f;
  FADE_STATS.CARD_CALLS++;
  FADE_STATS.CARD_ASKED += static_cast<unsigned long long>(TICKS);
  FADE_STATS.CARD_GIVEN += static_cast<unsigned long long>(GIVEN);
  return GIVEN;
}

float fepor_option_fade_step(float STEP, float TICKS) {
  return fade_mode() == FEPOR_TRANSITIONS_OFF ? STEP : std::min(STEP, fepor_option_fade_ticks(TICKS));
}

unsigned char fepor_option_fade_alpha(unsigned char MODE, short ELAPSED, short DURATION, unsigned char ALPHA) {
  // a 1-tick fade-in clears before the new scene's first update, exposing uninitialized fog and lighting for one frame
  if ((MODE == FADE_FROM_BLACK || MODE == FADE_FROM_WHITE) && DURATION == 1 && ELAPSED == 1 && fade_mode() != FEPOR_TRANSITIONS_OFF) {
    return 0xFF;
  }
  return ALPHA;
}

void fepor_options_window_info(FeporWindowInfo *INFO) {
  const AuroraWindowSize SIZE = aurora_get_window_size();
  INFO->FULLSCREEN = VIGetWindowFullscreen() ? 1 : 0;
  INFO->VSYNC = APPLIED_VSYNC;
  INFO->WIDTH = SIZE.width;
  INFO->HEIGHT = SIZE.height;
  INFO->FB_WIDTH = SIZE.fb_width;
  INFO->FB_HEIGHT = SIZE.fb_height;
  INFO->NATIVE_WIDTH = SIZE.native_fb_width;
  INFO->NATIVE_HEIGHT = SIZE.native_fb_height;
  INFO->PAUSE_ON_FOCUS_LOST = APPLIED_PAUSE;
  INFO->RESAMPLER = APPLIED_RESAMPLER;
  INFO->MSAA = fepor_option_msaa_samples();
}

int fepor_option_count(void) { return COUNT; }

const char *fepor_option_name(int ID) { return DEFS[ID].NAME; }

const char *fepor_option_text(int ID, char *BUFFER, unsigned long SIZE) {
  std::snprintf(BUFFER, SIZE, "%s", text(ID).c_str());
  return BUFFER;
}

unsigned int fepor_option_text_reads(void) { return TEXT_READS; }

unsigned int fepor_option_text_overrides(void) { return TEXT_OVERRIDES; }

} // extern "C"
