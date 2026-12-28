#include "game/port_disc_select.h"

#include <SDL3/SDL_dialog.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_messagebox.h>
#include <SDL3/SDL_timer.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <system_error>
#include <vector>

namespace {

namespace fs = std::filesystem;

fs::path from_utf8(const std::string &TEXT) { return fs::u8path(TEXT); }

std::string to_utf8(const fs::path &PATH) {
  const auto TEXT = PATH.u8string();
  return std::string(TEXT.begin(), TEXT.end());
}

std::string lower(std::string TEXT) {
  std::transform(TEXT.begin(), TEXT.end(), TEXT.begin(), [](unsigned char C) { return (char)std::tolower(C); });
  return TEXT;
}

bool is_disc_file(const fs::path &PATH) {
  const std::string EXT = lower(to_utf8(PATH.extension()));
  return EXT == ".iso" || EXT == ".rvz" || EXT == ".gcm";
}

bool copy_out(const std::string &TEXT, char *OUT, size_t OUT_SIZE) {
  if (!OUT || OUT_SIZE == 0 || TEXT.empty() || TEXT.size() >= OUT_SIZE) return false;
  std::memcpy(OUT, TEXT.c_str(), TEXT.size() + 1);
  return true;
}

fs::path saved_file_path(const char *USER_DIR) {
  if (!USER_DIR || !*USER_DIR) return fs::path();
  return from_utf8(USER_DIR) / "iso.txt";
}

std::string read_saved(const char *USER_DIR) {
  const fs::path PATH = saved_file_path(USER_DIR);
  if (PATH.empty()) return std::string();
  std::ifstream IN(PATH, std::ios::binary);
  if (!IN) return std::string();
  std::string LINE;
  if (!std::getline(IN, LINE)) return std::string();
  while (!LINE.empty() && (LINE.back() == '\r' || LINE.back() == '\n' || LINE.back() == ' ' || LINE.back() == '\t')) {
    LINE.pop_back();
  }
  return LINE;
}

fs::path find_in_dir(const fs::path &DIR) {
  std::error_code CODE;
  if (DIR.empty() || !fs::is_directory(DIR, CODE)) return fs::path();
  std::vector<fs::path> MATCHES;
  for (fs::directory_iterator IT(DIR, CODE), END; !CODE && IT != END; IT.increment(CODE)) {
    if (!IT->is_regular_file(CODE)) continue;
    if (is_disc_file(IT->path())) MATCHES.push_back(IT->path());
  }
  if (MATCHES.empty()) return fs::path();
  if (MATCHES.size() == 1) return MATCHES[0];
  std::vector<fs::path> GFEP;
  for (const fs::path &ITEM : MATCHES) {
    if (lower(to_utf8(ITEM.filename())).find("gfep01") != std::string::npos) GFEP.push_back(ITEM);
  }
  return GFEP.size() == 1 ? GFEP[0] : fs::path();
}

bool headless_env() {
  const char *BACKEND = std::getenv("FEPOR_TEST_BACKEND");
  if (BACKEND && std::strcmp(BACKEND, "null") == 0) return true;
  const char *WINDOW = std::getenv("FEPOR_WINDOW");
  if (WINDOW && std::strcmp(WINDOW, "background") == 0) return true;
#ifndef _WIN32
  const char *DISPLAY = std::getenv("DISPLAY");
  const char *WAYLAND = std::getenv("WAYLAND_DISPLAY");
  if ((!DISPLAY || !*DISPLAY) && (!WAYLAND || !*WAYLAND)) return true;
#endif
  return false;
}

struct PickerState {
  std::mutex LOCK;
  std::atomic<bool> DONE{false};
  bool HAD_ERROR = false;
  // sdl keeps its error text per thread
  std::string ERROR;
  std::string CHOSEN;
};

void SDLCALL on_dialog_done(void *USERDATA, const char *const *FILELIST, int FILTER) {
  (void)FILTER;
  PickerState *STATE = static_cast<PickerState *>(USERDATA);
  {
    std::lock_guard<std::mutex> GUARD(STATE->LOCK);
    if (!FILELIST) {
      STATE->HAD_ERROR = true;
      STATE->ERROR = SDL_GetError();
    } else if (FILELIST[0] && FILELIST[0][0]) {
      STATE->CHOSEN = FILELIST[0];
    }
  }
  STATE->DONE.store(true, std::memory_order_release);
}

int pick_with_dialog(const char *DEFAULT_DIR, char *OUT, size_t OUT_SIZE) {
  if (headless_env()) return -1;
  const bool OWNED_VIDEO = (SDL_WasInit(SDL_INIT_VIDEO) & SDL_INIT_VIDEO) == 0;
  if (OWNED_VIDEO && !SDL_InitSubSystem(SDL_INIT_VIDEO)) {
    std::fprintf(stderr, "fepor: cannot open file dialog (%s)\n", SDL_GetError());
    return -1;
  }
  const SDL_DialogFileFilter FILTERS[] = {
    {"GameCube Disc Images", "iso;rvz;gcm"},
    {"All Files", "*"},
  };
  PickerState STATE;
  SDL_ShowOpenFileDialog(on_dialog_done, &STATE, nullptr, FILTERS, 2,
                         DEFAULT_DIR && *DEFAULT_DIR ? DEFAULT_DIR : nullptr, false);
  while (!STATE.DONE.load(std::memory_order_acquire)) {
    SDL_PumpEvents();
    SDL_Delay(10);
  }
  if (OWNED_VIDEO) SDL_QuitSubSystem(SDL_INIT_VIDEO);
  if (STATE.HAD_ERROR) {
    std::fprintf(stderr, "fepor: file dialog failed (%s)\n", STATE.ERROR.c_str());
    return -1;
  }
  if (STATE.CHOSEN.empty()) return 0;
  return copy_out(STATE.CHOSEN, OUT, OUT_SIZE) ? 1 : -1;
}

} // namespace

extern "C" {

int fepor_disc_select(const char *BASE_DIR, const char *USER_DIR, int MAY_ASK, char *OUT, size_t OUT_SIZE,
                      FeporDiscSource *SOURCE) {
  if (SOURCE) *SOURCE = FEPOR_DISC_NONE;
  std::error_code CODE;
  const std::string SAVED = read_saved(USER_DIR);
  if (!SAVED.empty() && fs::is_regular_file(from_utf8(SAVED), CODE)) {
    if (copy_out(SAVED, OUT, OUT_SIZE)) {
      if (SOURCE) *SOURCE = FEPOR_DISC_SAVED;
      return 1;
    }
  }
  if (!SAVED.empty()) std::fprintf(stderr, "fepor: the disc image of the last start is gone: %s\n", SAVED.c_str());
  const fs::path BASE = BASE_DIR && *BASE_DIR ? from_utf8(BASE_DIR) : fs::path();
  const fs::path CANDIDATES[] = {
    BASE,
    BASE.empty() ? fs::path() : BASE / ".." / ".." / "orig" / "GFEP01",
    USER_DIR && *USER_DIR ? from_utf8(USER_DIR) : fs::path(),
  };
  for (const fs::path &DIR : CANDIDATES) {
    const fs::path FOUND = find_in_dir(DIR);
    if (!FOUND.empty()) {
      const fs::path CLEAN = fs::weakly_canonical(FOUND, CODE);
      const std::string TEXT = to_utf8(CODE ? FOUND : CLEAN);
      if (copy_out(TEXT, OUT, OUT_SIZE)) {
        if (SOURCE) *SOURCE = FEPOR_DISC_FOUND;
        return 1;
      }
    }
  }
  const int PICK = !MAY_ASK ? -1 : pick_with_dialog(BASE_DIR, OUT, OUT_SIZE);
  if (PICK == 1 && SOURCE) *SOURCE = FEPOR_DISC_PICKED;
  return PICK;
}

void fepor_disc_save(const char *USER_DIR, const char *PATH) {
  if (!PATH || !*PATH) return;
  const fs::path FILE = saved_file_path(USER_DIR);
  if (FILE.empty()) return;
  std::error_code CODE;
  fs::create_directories(FILE.parent_path(), CODE);
  std::ofstream OUT(FILE, std::ios::binary | std::ios::trunc);
  if (!OUT) return;
  // the next start may have another working directory
  const fs::path FULL = fs::absolute(from_utf8(PATH), CODE);
  OUT << (CODE ? std::string(PATH) : to_utf8(FULL)) << "\n";
}

void fepor_disc_clear_saved(const char *USER_DIR) {
  const fs::path FILE = saved_file_path(USER_DIR);
  if (FILE.empty()) return;
  std::error_code CODE;
  fs::remove(FILE, CODE);
}

void fepor_disc_error_box(const char *MESSAGE) {
  if (!MESSAGE || !*MESSAGE) return;
  if (!headless_env()) {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Fire Emblem: Path of Radiance", MESSAGE, nullptr);
  }
}

} // extern "C"
