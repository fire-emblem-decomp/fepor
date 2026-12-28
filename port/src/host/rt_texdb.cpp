// the game's text databases: a file has sections in braces, and a row of one is a name with up to eight values
#include "m2c/m2c_prelude.h"
#include "game/game_new.h"
#include "game/battle/battle_params.h"
#include "game/str.h"
#include "game/widget/texdb.h"
#include "game/proto/file_cache.h"
#include "game/proto/arena.h"

#include <cstdlib>
#include <cstring>
#include <string_view>

namespace {

using Text = std::string_view;

bool next_line(Text &INPUT, Text &LINE) {
  if (INPUT.empty() || INPUT.front() == '\\') {
    return false;
  }
  const auto END = INPUT.find_first_of("\r\n");
  if (END == Text::npos) {
    return false;
  }
  LINE = INPUT.substr(0, END);
  INPUT.remove_prefix(END + 1);
  if (INPUT.size() && INPUT.front() == '\n' && INPUT.data()[-1] == '\r') {
    INPUT.remove_prefix(1);
  }
  return true;
}

Text next_token(Text &LINE) {
  const auto BEGIN = LINE.find_first_not_of(" \t,");
  if (BEGIN == Text::npos) {
    return {};
  }
  LINE.remove_prefix(BEGIN);
  const auto END = LINE.find_first_of(" \t,");
  const auto TOKEN = LINE.substr(0, END);
  LINE.remove_prefix(TOKEN.size());
  return TOKEN;
}

int value_kind(Text TOKEN) {
  int KIND = -1;
  for (char BYTE : TOKEN) {
    if (BYTE >= '0' && BYTE <= '9') {
      KIND = 1;
    } else if (BYTE == '.') {
      return 2;
    } else if (BYTE != '-') {
      return 0;
    }
  }
  return KIND;
}

void set_value(CfgVal &VALUE, Text TOKEN, int INDEX) {
  char WORD[0x20]{};
  std::memcpy(WORD, TOKEN.data(), TOKEN.size());
  switch (value_kind(TOKEN)) {
    case 0:
      std::memcpy(VALUE.s, WORD, sizeof(WORD));
      break;
    case 1:
      if (INDEX == 4) {
        s32 INTS[4];
        std::memcpy(INTS, VALUE.w, sizeof(INTS));
        for (int i = 0; i < 4; ++i) {
          VALUE.h[i] = static_cast<s16>(INTS[i]);
        }
      }
      if (INDEX >= 4) {
        VALUE.h[INDEX] = static_cast<s16>(std::strtol(WORD, nullptr, 10));
      } else {
        VALUE.w[INDEX] = static_cast<s32>(std::strtol(WORD, nullptr, 10));
      }
      break;
    case 2:
      VALUE.fs[INDEX] = static_cast<f32>(std::strtod(WORD, nullptr));
      break;
  }
}

// a line with no token is a row with an empty name, the native reader counts it
bool ignored(Text TOKEN) {
  return !TOKEN.empty() && (TOKEN.front() == '#' || TOKEN.front() == '{' || TOKEN.front() == '}');
}

bool read_row(Text LINE, Rec800C9A50Row &ROW) {
  const Text KEY = next_token(LINE);
  if (KEY.size() > sizeof(ROW.NAME)) {
    return false;
  }
  ROW = {};
  if (!KEY.empty()) {
    std::memcpy(ROW.NAME, KEY.data(), KEY.size());
  }
  for (int i = 0; ; ++i) {
    const Text TOKEN = next_token(LINE);
    if (TOKEN.empty() || TOKEN.front() == '#') {
      return true;
    }
    if (i == 8 || TOKEN.size() >= sizeof(ROW.INFO.s)) {
      return false;
    }
    set_value(ROW.INFO, TOKEN, i);
  }
}

void release_sections(Rec800C9A50 *DB) {
  for (s32 i = 0; i < DB->SECS.COUNT; ++i) {
    Rec800C9A50Sec *SECTION = DB->SECS.DATA[i];
    if (SECTION->ROWS != nullptr) {
      ArenaFreeTagged(SECTION->ROWS);
    }
    __dl__FPv(SECTION);
  }
  if (DB->SECS.DATA != nullptr) {
    __dl__FPv(DB->SECS.DATA);
  }
  DB->SECS = {};
  DB->CUR = nullptr;
  DB->IDX = -1;
  DB->SUB = 0;
}

bool read_section(Rec800C9A50 *DB, Text &INPUT) {
  Text ROWS = INPUT;
  Text LINE;
  s32 COUNT = 0;
  while (next_line(INPUT, LINE) && LINE != "}") {
    Text VALUE = LINE;
    if (LINE == "{") {
      return false;
    }
    if (!ignored(next_token(VALUE))) {
      ++COUNT;
    }
  }
  if (LINE != "}" || COUNT > 0x7FFFFFFF / static_cast<s32>(sizeof(Rec800C9A50Row))) {
    return false;
  }
  auto *SECTION = static_cast<Rec800C9A50Sec *>(__nw__FUl(sizeof(Rec800C9A50Sec)));
  if (SECTION == nullptr) {
    return false;
  }
  DB->SECS.DATA[DB->SECS.COUNT++] = SECTION;
  SECTION->COUNT = COUNT;
  SECTION->ROWS = nullptr;
  if (COUNT == 0) {
    return true;
  }
  SECTION->ROWS = static_cast<Rec800C9A50Row *>(ArenaAllocPlain(COUNT * sizeof(Rec800C9A50Row)));
  if (SECTION->ROWS == nullptr) {
    return false;
  }

  s32 INDEX = 0;
  while (INDEX < COUNT && next_line(ROWS, LINE)) {
    Text VALUE = LINE;
    if (!ignored(next_token(VALUE)) && !read_row(LINE, SECTION->ROWS[INDEX++])) {
      return false;
    }
  }
  return INDEX == COUNT;
}

CfgVal lookup(Rec800C9A50 *DB, Rec800C9A50Sec *SECTION, const char *KEY) {
  if (SECTION != nullptr && KEY != nullptr) {
    for (s32 i = 0; i < SECTION->COUNT; ++i) {
      Rec800C9A50Row &ROW = SECTION->ROWS[i];
      // a name of exactly 0x18 bytes has no terminator, the next byte belongs to the value
      if (Text(ROW.NAME, strnlen(ROW.NAME, sizeof(ROW.NAME))) == Text(KEY)) {
        DB->SUB = i;
        return ROW.INFO;
      }
    }
  }
  return {};
}

}

u8 port_texdb_parse(Rec800C9A50 *DB, const char *DATA, PORT_SIZE_T SIZE) {
  release_sections(DB);
  if (DATA == nullptr || SIZE == 0) {
    return 0;
  }
  Text TEXT(DATA, SIZE);
  Text INPUT = TEXT;
  Text LINE;
  s32 SECTIONS = 0;
  while (next_line(INPUT, LINE)) {
    SECTIONS += LINE == "{";
  }
  if (INPUT.empty() || INPUT.front() != '\\') {
    return 0;
  }
  if (SECTIONS != 0) {
    DB->SECS.DATA = static_cast<Rec800C9A50Sec **>(__nw__FUl(SECTIONS * sizeof(Rec800C9A50Sec *)));
    if (DB->SECS.DATA == nullptr) {
      return 0;
    }
  }
  INPUT = TEXT;
  while (next_line(INPUT, LINE)) {
    if (LINE == "{" && !read_section(DB, INPUT)) {
      release_sections(DB);
      return 0;
    }
  }
  DB->CUR = DB->SECS.COUNT == 0 ? nullptr : DB->SECS.DATA[0];
  DB->IDX = 0;
  return 1;
}

void port_texdb_init(Rec800C9A50 *DB, const char *PATH) {
  *DB = {};
  DB->IDX = -1;
  if (PATH == nullptr || *PATH == 0) {
    return;
  }
  const auto LENGTH = std::strlen(PATH);
  if (LENGTH > 0xFFFFFFFEu) {
    return;
  }
  auto *NAME = static_cast<char *>(__nw__FUl(LENGTH + 1));
  if (NAME == nullptr) {
    return;
  }
  std::memcpy(NAME, PATH, LENGTH + 1);
  DB->PATH = {static_cast<u32>(LENGTH), static_cast<u32>(LENGTH), NAME};
  auto *DATA = static_cast<char *>(CacheLoadText(NAME));
  if (DATA != nullptr) {
    const s32 SIZE = CacheGetSize(NAME);
    if (SIZE > 0) {
      port_texdb_parse(DB, DATA, SIZE);
    }
    CacheRelease(DATA);
  }
}

void port_texdb_release(Rec800C9A50 *DB) {
  release_sections(DB);
  if (DB->PATH.data != nullptr) {
    __dl__FPv(DB->PATH.data);
    DB->PATH = {};
  }
}

CfgVal port_texdb_value(Rec800C9A50 *DB, const char *KEY) {
  return lookup(DB, DB->CUR, KEY);
}

s32 port_texdb_select(Rec800C9A50 *DB, s32 INDEX) {
  for (s32 i = INDEX; i >= 0 && i < DB->SECS.COUNT; ++i) {
    Rec800C9A50Sec *SECTION = DB->SECS.DATA[i];
    if (DB->NAME[0] == 0) {
      DB->CUR = SECTION;
      DB->IDX = i;
      return 1;
    }
    const CfgVal VALUE = lookup(DB, SECTION, DB->NAME);
    if (std::memcmp(&VALUE, &DB->KEY, sizeof(VALUE)) == 0) {
      DB->CUR = SECTION;
      DB->IDX = i;
      return 1;
    }
  }
  DB->CUR = nullptr;
  DB->IDX = -1;
  return 0;
}

void *TTexDb::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void TTexDb::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

TTexDb::TTexDb(const Str &PATH, const Str &) {
  port_texdb_init(this, PATH.p);
}

void port_cfg_destroy(Cfg80376528 *CFG) {
  if (CFG != nullptr) {
    __dl__FPv(CFG->FLASH_EFFECT2.data);
    __dl__FPv(CFG->FLASH_EFFECT.data);
    __dl__FPv(CFG->FOLDER.data);
    __dl__FPv(CFG);
  }
}
