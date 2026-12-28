// what msvc and its crt give the game that gcc and glibc don't
#ifndef _MSC_VER
#include <cctype>
#include <cstdint>

#include <dolphin/types.h>
#include "game/menu/vobj28.h"

// these windows embed an object whose table pointer the game stores itself (see game/menu/vobj28.h). msvc calls slot 2 through
// that pointer, where gcc knows the member's type and calls the method by name. the table is not named here, since
// tools/view_scan.py takes any word of a port source as something the host reaches
void VObj28::v2() {
  void (**TABLE)(VObj28 *) = *reinterpret_cast<void (***)(VObj28 *)>(this);
  TABLE[2](this);
}

// the msvc crt's forms. radix 10 is signed and every other radix unsigned
extern "C" char *itoa(int VALUE, char *TEXT, int RADIX) {
  unsigned int REST = static_cast<unsigned int>(VALUE);
  char *AT = TEXT;
  if (RADIX == 10 && VALUE < 0) {
    *AT++ = '-';
    REST = 0u - REST;
  }
  char *FIRST = AT;
  do {
    *AT++ = "0123456789abcdefghijklmnopqrstuvwxyz"[REST % RADIX];
    REST /= RADIX;
  } while (REST);
  *AT = '\0';
  for (char *LAST = AT - 1; FIRST < LAST; ++FIRST, --LAST) {
    const char SWAP = *FIRST;
    *FIRST = *LAST;
    *LAST = SWAP;
  }
  return TEXT;
}

extern "C" char *strlwr(char *TEXT) {
  for (char *AT = TEXT; *AT; ++AT) {
    *AT = static_cast<char>(std::tolower(static_cast<unsigned char>(*AT)));
  }
  return TEXT;
}
#endif
