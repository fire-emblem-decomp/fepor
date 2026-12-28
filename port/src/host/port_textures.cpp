#include "game/port_textures.h"

#include "port_options.hpp"

#include <dolphin/gx.h>

#include <aurora/texture.hpp>

#include <atomic>
#include <cstdio>
#include <filesystem>
#include <string>
#include <system_error>

// the texture pack folder and the dump folder. aurora hashes every texture the game binds and looks the key up in its
// replacement registry, so the port only registers the files of <user>/textures with it and turns the dump flag on in the
// start configuration. a file is named tex1_{w}x{h}[_{texhash}[_{tluthash}]]_{fmt}.png or .dds, the dump writes names in
// that form. aurora writes the dump into <cache>/texture_dumps, so the shutdown moves the files to <user>/texture_dump

namespace {

namespace fs = std::filesystem;

aurora::texture::ReplacementGroup GROUP;
std::atomic<bool> PACK_ON{false};
std::atomic<unsigned int> PACK_FILES{0};
std::atomic<unsigned int> PACK_LOADS{0};
std::atomic<unsigned int> DUMP_MOVED{0};
std::string CACHE_PATH;
std::string PACK_DIR_TEXT;
std::string DUMP_DIR_TEXT;
std::string LIVE_DIR_TEXT;

// paths cross the C interface as utf-8 text
fs::path from_utf8(const std::string &TEXT) { return fs::path(std::u8string(TEXT.begin(), TEXT.end())); }

std::string to_utf8(const fs::path &PATH) {
  const std::u8string TEXT = PATH.u8string();
  return std::string(TEXT.begin(), TEXT.end());
}

fs::path user_dir() {
  const std::string FILE = fepor_options::options_file_path();
  if (FILE.empty()) return fs::path();
  return from_utf8(FILE).parent_path();
}

fs::path live_dump_dir() { return CACHE_PATH.empty() ? fs::path() : from_utf8(CACHE_PATH) / "texture_dumps"; }

void load_pack() {
  const fs::path ROOT = user_dir() / "textures";
  GROUP = aurora::texture::load_replacement_directory(ROOT);
  unsigned int FILES = 0;
  for (const auto &REGISTRATION : GROUP.registrations) {
    if (REGISTRATION.id != 0) FILES++;
  }
  PACK_FILES = FILES;
  PACK_LOADS++;
  std::printf("fepor: texture pack %u files from %s\n", FILES, to_utf8(ROOT).c_str());
}

unsigned int count_files(const fs::path &DIR) {
  std::error_code CODE;
  unsigned int COUNT = 0;
  if (DIR.empty() || !fs::is_directory(DIR, CODE)) return 0;
  for (fs::recursive_directory_iterator IT(DIR, CODE), END; !CODE && IT != END; IT.increment(CODE)) {
    if (IT->is_regular_file(CODE)) COUNT++;
  }
  return COUNT;
}

const char *text_of(std::string &TARGET, const fs::path &PATH) {
  TARGET = to_utf8(PATH);
  return TARGET.c_str();
}

} // namespace

extern "C" {

void fepor_textures_start(const char *CACHE) { CACHE_PATH = CACHE ? CACHE : ""; }

void fepor_textures_frame(void) {
  const bool ON = fepor_options::value(FEPOR_OPT_GRAPHICS_TEXTURE_PACK).I != 0;
  if (ON == PACK_ON.load()) return;
  if (ON) {
    static bool WARNED;
    if (user_dir().empty()) {
      if (!WARNED) std::fprintf(stderr, "fepor: texture pack needs a user directory, nothing loaded\n");
      WARNED = true;
      return;
    }
    load_pack();
    PACK_ON = true;
  } else {
    aurora::texture::unregister_replacements(GROUP);
    GROUP = aurora::texture::ReplacementGroup();
    PACK_FILES = 0;
    PACK_ON = false;
    std::printf("fepor: texture pack removed\n");
  }
}

void fepor_textures_reload(void) {
  if (!PACK_ON.load()) return;
  aurora::texture::unregister_replacements(GROUP);
  load_pack();
}

void fepor_textures_shutdown(void) {
  if (fepor_options::start_value(FEPOR_OPT_GRAPHICS_TEXTURE_DUMP).I == 0) return;
  const fs::path FROM = live_dump_dir();
  const fs::path TO = user_dir() / "texture_dump";
  std::error_code CODE;
  if (user_dir().empty() || FROM.empty() || !fs::is_directory(FROM, CODE)) return;
  fs::create_directories(TO, CODE);
  unsigned int MOVED = 0;
  for (fs::directory_iterator IT(FROM, CODE), END; !CODE && IT != END; IT.increment(CODE)) {
    if (!IT->is_regular_file(CODE)) continue;
    const fs::path DEST = TO / IT->path().filename();
    fs::rename(IT->path(), DEST, CODE);
    if (CODE) {
      CODE.clear();
      fs::copy_file(IT->path(), DEST, fs::copy_options::overwrite_existing, CODE);
      if (!CODE) fs::remove(IT->path(), CODE);
    }
    if (!CODE) MOVED++;
    CODE.clear();
  }
  DUMP_MOVED = MOVED;
  std::printf("fepor: texture dump moved %u files to %s\n", MOVED, to_utf8(TO).c_str());
}

void fepor_textures_stats(FeporTextureStats *STATS) {
  STATS->PACK_ON = PACK_ON.load() ? 1 : 0;
  STATS->PACK_FILES = PACK_FILES.load();
  STATS->PACK_LOADS = PACK_LOADS.load();
  STATS->DUMP_MOVED = DUMP_MOVED.load();
}

unsigned int fepor_textures_live_dump_files(void) { return count_files(live_dump_dir()); }

const char *fepor_textures_pack_dir(void) {
  const fs::path USER = user_dir();
  return text_of(PACK_DIR_TEXT, USER.empty() ? fs::path() : USER / "textures");
}

const char *fepor_textures_dump_dir(void) {
  const fs::path USER = user_dir();
  return text_of(DUMP_DIR_TEXT, USER.empty() ? fs::path() : USER / "texture_dump");
}

const char *fepor_textures_live_dump_dir(void) { return text_of(LIVE_DIR_TEXT, live_dump_dir()); }

} // extern "C"
