// the game's string class as a c++ class, over the c functions that hold its code
#include "m2c/m2c_prelude.h"
#include "game/proto/tex_db.h"
#include "game/str.h"
#include "game/str_lifecycle.h"

StrRaw *port_str_init(StrRaw *STRING, const char *TEXT) {
  return __ct__3StrFPCcRC5Alloc(STRING, TEXT, nullptr);
}

StrRaw *port_str_destroy(StrRaw *STRING, s16 FLAGS) {
  return __dt__3StrFv(STRING, FLAGS);
}

Str::Str(const char *TEXT, const Alloc &ALLOCATOR) {
  StrRaw VALUE;
  __ct__3StrFPCcRC5Alloc(&VALUE, TEXT, &ALLOCATOR);
  a = VALUE.size;
  b = VALUE.cap;
  p = VALUE.data;
}

Str::Str(const Str &SOURCE) {
  StrBytes VALUE = {};
  if (SOURCE.a != 0) {
    StrInitRange(&VALUE, SOURCE.p, SOURCE.p + SOURCE.a, nullptr, nullptr);
  }
  a = VALUE.size;
  b = VALUE.cap;
  p = reinterpret_cast<char *>(VALUE.data);
}

Str &Str::operator=(const Str &SOURCE) {
  if (this != &SOURCE) {
    const StrBytes INPUT = {SOURCE.a, SOURCE.b, reinterpret_cast<u8 *>(SOURCE.p)};
    StrBytes OUTPUT = {a, b, reinterpret_cast<u8 *>(p)};
    StrAssign(&OUTPUT, &INPUT, 0, static_cast<u32>(-1));
    a = OUTPUT.size;
    b = OUTPUT.cap;
    p = reinterpret_cast<char *>(OUTPUT.data);
  }
  return *this;
}

Str::~Str() {
  StrRaw VALUE = {a, b, p};
  __dt__3StrFv(&VALUE, -1);
}
