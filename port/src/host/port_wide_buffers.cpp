// copies of the picture into game buffers, and the fixtures that test them (see game/port_wide.h)
#include "m2c/m2c_prelude.h"
#include "game/gfx/fade_work.h"
#include "game/gfx/capture_copy_work.h"
#include "game/system/arena_heaps.h"
#include "game/port_options.h"
#include "game/port_wide.h"
#include "game/proto/proc.h"
#include "game/proto/fade.h"

#include <dolphin/gx.h>
#include <dolphin/vi.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>

extern "C" s32 vm_SetSepia(u8 arg0);
extern "C" ProcWord lbl_802939A0[];
extern "C" ProcWord lbl_802939E8[];

namespace {

struct Entry {
  FeporCopySite DATA;
  int SITE;
  unsigned long long SEQ;
};

// an A8 copy (GX_CTF_R8 layout, one byte a pixel) of the widest picture, 448 lines in 4 line tiles
constexpr unsigned int MASK_BYTES = PORT_SCREEN_W_MAX(608u) * 448u;
alignas(32) unsigned char MASK_MEMORY[MASK_BYTES];

std::mutex LOCK;
std::map<const void *, Entry> BUFFERS;
unsigned long long SEQUENCE;

bool unguarded() {
  static const bool ON = [] {
    const char *VALUE = std::getenv("FEPOR_TEST_COPY_UNGUARDED");
    return VALUE != nullptr && VALUE[0] == '1';
  }();
  return ON;
}

unsigned int bytes_beyond(unsigned int NEED, unsigned int CAPACITY) { return NEED > CAPACITY ? NEED - CAPACITY : 0; }

// the widest width, a multiple of 8, whose texture fits in CAPACITY bytes
int widest_fit(int WIDTH, int HEIGHT, int FORMAT, unsigned int CAPACITY) {
  for (int W = WIDTH & ~7; W >= 8; W -= 8) {
    if (fepor_wide_texture_bytes(W, HEIGHT, FORMAT) <= CAPACITY) return W;
  }
  return 0;
}

} // namespace

extern "C" {

void *fepor_wide_mask_buffer(void) { return MASK_MEMORY; }

unsigned int fepor_wide_buffer_capacity(const void *BUFFER) {
  if (BUFFER == MASK_MEMORY) return MASK_BYTES;
  const std::uintptr_t LOW = reinterpret_cast<std::uintptr_t>(ARENA_BEGIN);
  const std::uintptr_t HIGH = reinterpret_cast<std::uintptr_t>(ARENA_END);
  const std::uintptr_t AT = reinterpret_cast<std::uintptr_t>(BUFFER);
  if (BUFFER == nullptr || AT < LOW + BLK8032AB88_HEADER || AT >= HIGH) return 0;
  const Blk8032AB88 *BLOCK = reinterpret_cast<const Blk8032AB88 *>(AT - BLK8032AB88_HEADER);
  // a block taken from the end of its heap (a negative request, which most texture buffers use) keeps its size negated
  const u32 SIZE = static_cast<s32>(BLOCK->size) < 0 ? 0u - BLOCK->size : BLOCK->size;
  if (BLOCK->owner == nullptr || SIZE <= BLK8032AB88_HEADER || SIZE > HIGH - LOW) return 0;
  return SIZE - BLK8032AB88_HEADER;
}

unsigned int fepor_wide_texture_bytes(int WIDTH, int HEIGHT, int FORMAT) {
  return GXGetTexBufferSize(static_cast<u16>(WIDTH), static_cast<u16>(HEIGHT), static_cast<u32>(FORMAT), GX_FALSE, 0);
}

int fepor_wide_copy_fit(const void *BUFFER, int WIDTH, int HEIGHT, int FORMAT) {
  const unsigned int CAPACITY = fepor_wide_buffer_capacity(BUFFER);
  if (CAPACITY == 0 || fepor_wide_texture_bytes(WIDTH, HEIGHT, FORMAT) <= CAPACITY) return WIDTH;
  return widest_fit(WIDTH, HEIGHT, FORMAT, CAPACITY);
}

int fepor_wide_copy_width(int SITE, const void *BUFFER, int WIDTH, int HEIGHT, int FORMAT) {
  const unsigned int CAPACITY = fepor_wide_buffer_capacity(BUFFER);
  const unsigned int NEED = fepor_wide_texture_bytes(WIDTH, HEIGHT, FORMAT);
  int ISSUED = WIDTH;
  if (CAPACITY != 0 && NEED > CAPACITY && !unguarded()) ISSUED = widest_fit(WIDTH, HEIGHT, FORMAT, CAPACITY);
  if (CAPACITY != 0) {
    std::lock_guard<std::mutex> GUARD(LOCK);
    Entry &E = BUFFERS[BUFFER];
    E.SITE = SITE;
    E.SEQ = ++SEQUENCE;
    FeporCopySite &D = E.DATA;
    ++D.COPIES;
    if (ISSUED != WIDTH) ++D.CLAMPED;
    D.OVER = std::max(D.OVER, bytes_beyond(NEED, CAPACITY));
    D.WRITTEN_OVER = std::max(D.WRITTEN_OVER, bytes_beyond(fepor_wide_texture_bytes(ISSUED, HEIGHT, FORMAT), CAPACITY));
    D.CAPACITY = CAPACITY;
    D.ASKED = WIDTH;
    D.WIDTH = ISSUED;
    D.BUFFER = BUFFER;
  }
  return ISSUED;
}

void fepor_wide_copy_stats(int SITE, const void *BUFFER, FeporCopySite *STATS) {
  std::memset(STATS, 0, sizeof(*STATS));
  std::lock_guard<std::mutex> GUARD(LOCK);
  unsigned long long LAST = 0;
  for (const auto &PAIR : BUFFERS) {
    const Entry &E = PAIR.second;
    if (BUFFER ? PAIR.first != BUFFER : E.SITE != SITE) continue;
    const FeporCopySite &D = E.DATA;
    STATS->COPIES += D.COPIES;
    STATS->CLAMPED += D.CLAMPED;
    STATS->OVER = std::max(STATS->OVER, D.OVER);
    STATS->WRITTEN_OVER = std::max(STATS->WRITTEN_OVER, D.WRITTEN_OVER);
    if (E.SEQ > LAST) {
      LAST = E.SEQ;
      STATS->CAPACITY = D.CAPACITY;
      STATS->ASKED = D.ASKED;
      STATS->WIDTH = D.WIDTH;
      STATS->BUFFER = D.BUFFER;
    }
  }
}

void fepor_wide_copy_reset(void) {
  std::lock_guard<std::mutex> GUARD(LOCK);
  for (auto &PAIR : BUFFERS) {
    PAIR.second.DATA.COPIES = 0;
    PAIR.second.DATA.CLAMPED = 0;
    PAIR.second.DATA.OVER = 0;
    PAIR.second.DATA.WRITTEN_OVER = 0;
  }
}

// mr1_fixture ws5_*: start a buffer owner, or change the window while one lives. false when the owner is not there
int fepor_ws5_fixture(const char *NAME) {
  const std::string FIXTURE = NAME;
  if (FIXTURE == "ws5_mark") {
    fepor_wide_copy_reset();
    return 1;
  }
  if (FIXTURE.rfind("ws5_widen_", 0) == 0) {
    // the pad grows, so every buffer made before this has to take a wider copy
    fepor_wide_copy_reset();
    const std::string SIZE = FIXTURE.substr(10);
    if (fepor_options_test_set(("window.size=" + SIZE).c_str())) return 1;
    // a shape the size option does not list, like the 32:9 one that reaches the widest pad
    unsigned int W = 0;
    unsigned int H = 0;
    if (std::sscanf(SIZE.c_str(), "%ux%u", &W, &H) != 2 || W == 0 || H == 0) return 0;
    VISetWindowSize(W, H);
    return 1;
  }
  if (FIXTURE == "ws5_widescreen_on") {
    fepor_wide_copy_reset();
    return fepor_options_test_set("graphics.widescreen=1");
  }
  if (FIXTURE == "ws5_sepia_on") return vm_SetSepia(1) != 0;
  if (FIXTURE == "ws5_sepia_off") return vm_SetSepia(0) != 0;
  if (FIXTURE == "ws5_fade_open") {
    // the screen fade in its snapshot mode makes its buffer now and copies the picture into it
    FadeStart(7, 3000);
    return ProcFind(lbl_802939A0) != nullptr;
  }
  if (FIXTURE == "ws5_fade_copy") {
    // the snapshot copy of the same fade once more, the way the fade's own capture process makes it
    Proc802B0BB8 *FADE = ProcFind(lbl_802939A0);
    if (FADE == nullptr || view_of<ScreenFadeProc>(FADE)->W.IMAGE == nullptr) return 0;
    Proc802B0BB8 *CAPTURE = ProcStart(lbl_802939E8, reinterpret_cast<Proc802B0BB8 *>(6));
    view_of<CaptureCopyProc>(CAPTURE)->W.SOURCE = FADE;
    return 1;
  }
  return 0;
}

} // extern "C"
