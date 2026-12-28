// the string class of the 800E52C4 TU (TagVectorInsert defines it, the other files in the unit only use its ctor and dtor)
#ifndef GAME_ACTOR_WIDGET_STR_H
#define GAME_ACTOR_WIDGET_STR_H
#ifndef __MWERKS__
#include "game/str.h"
#ifndef PORT_AURORA
#include <cstdio>
#include <cstdlib>
#endif
#define STDERR_FILE stderr
#else
#include "game/alloc.h"
// this class stands in for game/str.h in the TU (texdb.h includes that one after it)
#define GAME_STR_H
struct Str;
#include "game/widget/iterator_category.h"

#ifdef __MWERKS__
#include <ansi_files.h>
// stderr, the third of the four stream records
#define STDERR_FILE (&__files._stderr)
#else
#ifndef PORT_AURORA
// the aurora prelude already has the c library, and this header can sit inside extern "C"
#include <cstdio>
#include <cstdlib>
#endif
#define STDERR_FILE stderr
#endif
#ifndef __MWERKS__
#include "game/strraw.h"
#endif
extern "C" {
#ifdef __MWERKS__
#ifdef PORT_GAME_SDK
int fprintf(FILE *, const char *, ...);
void abort(void);
#endif
#endif
#ifdef PORT_GAME_SDK
void *memcpy(void *, const void *, u32);
#endif
#ifdef __MWERKS__
void StrInitRange(Str *, const char *, const char *, const Alloc *, const Category &);
Str *StrReplace(Str *, u32, u32, u32, char);
void StrResize(Str *, u32, u8);
#else
// the same functions as game/proto/tex_db.h declares them, the Str class and the raw views are one 12 byte object
StrRaw *StrReplace(StrRaw *S, u32 POS, u32 N1, u32 N2, char C);
void StrInitRange(StrBytes *S, const char *B, const char *E, void *ARG3, void *ARG4);
void StrResize(StrBytes *s, u32 n, u8 keep);
#endif
}

PORT_CPP_BEGIN
template <class T> static inline const T &min_(const T &A, const T &B) {
  return B < A ? B : A;
}
PORT_CPP_END

struct Str {
  u32 len;
  u32 cap;
  char *p;
  Str() : len(0), cap(0), p(0) { cap = 0; }
  Str(const char *s, const Alloc &al = Alloc());
  ~Str();
  void init_tag(const char *BEGIN, const char *END, const Alloc &A, Category TAG) {
#ifdef __MWERKS__
    StrInitRange(this, BEGIN, END, &A, TAG);
#else
    StrInitRange((StrBytes *)this, BEGIN, END, (void *)&A, (void *)&TAG);
#endif
  }
  void init_range(const char *BEGIN, const char *END, const Alloc &A) {
    init_tag(BEGIN, END, A, category(BEGIN));
  }
  Alloc allocator() const { return Alloc(); }
  const char *begin() const { return p; }
  const char *end() const { return p + len; }
  Str(const Str &SRC) : cap(SRC.cap) {
    init_range(SRC.begin(), SRC.end(), SRC.allocator());
  }
  Str &assign(const Str &SRC, u32 POS, u32 COUNT) {
    if (POS > SRC.len) {
      fprintf(STDERR_FILE, "basic_string::assign pos out of range");
      abort();
    }
    u32 REMAINING = SRC.len - POS;
    u32 LENGTH = min_(COUNT, REMAINING);
    if (this == &SRC) {
      StrReplace(PORT_CAST(StrRaw *, this), 0, 0, 0, 0);
      StrResize(PORT_CAST(StrBytes *, this), LENGTH, 1);
    } else {
      StrResize(PORT_CAST(StrBytes *, this), LENGTH, 0);
      memcpy(p, SRC.p + POS, LENGTH);
    }
    return *this;
  }
  Str &operator=(const Str &SRC) { return assign(SRC, 0, (u32)-1); }
};

#endif
#endif
