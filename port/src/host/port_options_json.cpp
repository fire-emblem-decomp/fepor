#include "port_options_json.hpp"

#include <cctype>
#include <cstdio>
#include <cstdlib>

namespace fepor_options {

std::string json_string(const std::string &TEXT) {
  std::string OUT = "\"";
  for (const char C : TEXT) {
    if (C == '"' || C == '\\') {
      OUT += '\\';
      OUT += C;
    } else if ((unsigned char)C < 0x20) {
      char BUFFER[8];
      std::snprintf(BUFFER, sizeof(BUFFER), "\\u%04x", (unsigned)(unsigned char)C);
      OUT += BUFFER;
    } else {
      OUT += C;
    }
  }
  return OUT + "\"";
}

namespace {

struct Parser {
  const std::string &SRC;
  size_t POS = 0;
  std::string ERROR;

  void skip() {
    while (POS < SRC.size() && std::isspace((unsigned char)SRC[POS])) POS++;
  }
  bool fail(const char *WHAT) {
    if (ERROR.empty()) ERROR = std::string(WHAT) + " at offset " + std::to_string(POS);
    return false;
  }
  bool string(std::string &OUT) {
    if (POS >= SRC.size() || SRC[POS] != '"') return fail("expected a string");
    POS++;
    OUT.clear();
    while (POS < SRC.size() && SRC[POS] != '"') {
      char C = SRC[POS++];
      if (C == '\\') {
        if (POS >= SRC.size()) return fail("bad escape");
        const char E = SRC[POS++];
        switch (E) {
        case 'n': C = '\n'; break;
        case 't': C = '\t'; break;
        case 'r': C = '\r'; break;
        case 'b': C = '\b'; break;
        case 'f': C = '\f'; break;
        case '"': case '\\': case '/': C = E; break;
        case 'u': {
          if (POS + 4 > SRC.size()) return fail("bad escape");
          const long CODE = std::strtol(SRC.substr(POS, 4).c_str(), nullptr, 16);
          POS += 4;
          C = CODE > 0 && CODE < 0x80 ? (char)CODE : '?';
          break;
        }
        default: return fail("bad escape");
        }
      }
      OUT += C;
    }
    if (POS >= SRC.size()) return fail("unterminated string");
    POS++;
    return true;
  }
  // key and the scalar's text as written, with strings re-quoted
  bool object(JsonEntries &OUT) {
    skip();
    if (POS >= SRC.size() || SRC[POS] != '{') return fail("expected {");
    POS++;
    skip();
    if (POS < SRC.size() && SRC[POS] == '}') return true;
    for (;;) {
      std::string KEY;
      skip();
      if (!string(KEY)) return false;
      skip();
      if (POS >= SRC.size() || SRC[POS] != ':') return fail("expected :");
      POS++;
      skip();
      std::string VALUE;
      if (POS < SRC.size() && SRC[POS] == '"') {
        if (!string(VALUE)) return false;
        VALUE = json_string(VALUE);
      } else {
        const size_t START = POS;
        while (POS < SRC.size() && SRC[POS] != ',' && SRC[POS] != '}' && !std::isspace((unsigned char)SRC[POS])) {
          if (SRC[POS] == '{' || SRC[POS] == '[') return fail("nested values are not supported");
          POS++;
        }
        VALUE = SRC.substr(START, POS - START);
        if (VALUE.empty()) return fail("expected a value");
      }
      OUT.emplace_back(KEY, VALUE);
      skip();
      if (POS < SRC.size() && SRC[POS] == ',') {
        POS++;
        continue;
      }
      if (POS < SRC.size() && SRC[POS] == '}') return true;
      return fail("expected , or }");
    }
  }
};

}  // namespace

bool json_read(const std::string &SOURCE, JsonEntries &ENTRIES, std::string &ERROR) {
  Parser PARSER{SOURCE};
  const bool GOOD = PARSER.object(ENTRIES);
  ERROR = PARSER.ERROR;
  return GOOD;
}

std::string scalar_text(const std::string &JSON) {
  if (JSON.size() >= 2 && JSON[0] == '"') {
    std::string OUT;
    for (size_t i = 1; i + 1 < JSON.size(); i++) {
      if (JSON[i] == '\\' && i + 2 < JSON.size()) i++;
      OUT += JSON[i];
    }
    return OUT;
  }
  return JSON;
}

}  // namespace fepor_options
