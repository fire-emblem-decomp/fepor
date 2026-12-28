#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "game/port_clock.h"
#include "game/port_runtime.h"
#include "m2c/port.h"
#include "game/system/cache_entry.h"

extern "C" void *CacheLoadImpl(char *PATH, u16 FLAGS);

// FEPOR_CACHE_PROBE=<frame>[:stale] makes the game thread ask the cache for a file the disc lacks at that frame,
// the request the chapter 2 battle load makes for yme/EID_CLOUDOFDUST3.gs. with :stale the first free slot gets the
// file info length a finished load leaves behind, which is what a reused slot holds in a long run
extern "C" void fepor_cache_probe(unsigned int FRAME) {
  static const char *CONFIG = std::getenv("FEPOR_CACHE_PROBE");
  static bool DONE = false;
  if (CONFIG == nullptr || DONE || FRAME < std::strtoul(CONFIG, nullptr, 10)) {
    return;
  }
  DONE = true;
  CacheEntry *SLOT = nullptr;
  for (int I = 0; I < 0x400; I++) {
    if (lbl_802FA9C0[I].NAME[0] == 0) {
      SLOT = &lbl_802FA9C0[I];
      break;
    }
  }
  if (SLOT == nullptr) {
    std::printf("fepor: cache probe found no free slot\n");
    return;
  }
  std::printf("fepor: cache probe frame %u slot %d length %u\n", FRAME, static_cast<int>(SLOT - lbl_802FA9C0),
              static_cast<unsigned int>(SLOT->FI.length));
  if (std::strstr(CONFIG, ":stale") != nullptr) {
    SLOT->FI.length = 0x40;
  }
  char PATH[] = "yme/EID_PROBE_MISSING.gs";
  CacheLoadImpl(PATH, 0);
  std::printf("fepor: cache probe done frame %u\n", FRAME);
}

// the stall dump lists the cache entries a game thread can wait on: named, not ready, with their flags
extern "C" void fepor_cache_dump(void) {
  int COUNT = 0;
  for (int I = 0; I < 0x400; I++) {
    const CacheEntry &E = lbl_802FA9C0[I];
    if (E.NAME[0] == 0 || (E.FLAGS & 0x2000) != 0) {
      continue;
    }
    COUNT++;
    std::printf("fepor: stall cache slot %d %s flags 0x%04x count %u size %u data %p fi length %u\n", I, E.NAME,
                static_cast<unsigned int>(E.FLAGS), static_cast<unsigned int>(E.COUNT),
                static_cast<unsigned int>(E.SIZE), E.DATA, static_cast<unsigned int>(E.FI.length));
  }
  std::printf("fepor: stall cache entries not ready %d, disc reads pending %d\n", COUNT, fepor_disc_pending());
}
