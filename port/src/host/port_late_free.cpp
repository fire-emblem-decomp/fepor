// see include/game/port_late_free.h
#include "m2c/m2c_prelude.h"
#include "game/system/arena_heaps.h"
#include "game/save/card_manager.h"
#include "game/port_interp.h"
#include "game/port_late_free.h"
#include "game/proto/arena.h"

#include <cstdint>
#include <cstring>
#include <mutex>
#include <vector>

// SDL_init.h, declared here so the host scans can read this file without sdl's headers
extern "C" bool SDL_IsMainThread(void);

namespace aurora::gx::fifo {
void drain();
}

namespace {
std::mutex WAITING_MUTEX;
// frees of closed screens before and after their queue is drawn, and frees while the frame is only recorded
std::vector<void *> CLOSED;
std::vector<void *> DRAWN;
std::vector<void *> RECORDED;
// only the window thread draws and closes screens
thread_local int DEPTH;
thread_local bool FLUSHING;

int make_frees(std::vector<void *> &FIRST, std::vector<void *> *SECOND) {
  std::vector<void *> READY;
  {
    const std::lock_guard<std::mutex> LOCK(WAITING_MUTEX);
    READY.swap(FIRST);
    if (SECOND) {
      READY.insert(READY.end(), SECOND->begin(), SECOND->end());
      SECOND->clear();
    }
  }
  FLUSHING = true;
  for (void *PAYLOAD : READY) ArenaFree(static_cast<u8 *>(PAYLOAD));
  FLUSHING = false;
  return !READY.empty();
}

bool any(const std::vector<void *> &A, const std::vector<void *> &B) {
  const std::lock_guard<std::mutex> LOCK(WAITING_MUTEX);
  return !A.empty() || !B.empty();
}
}

void fepor_late_free_begin(void) { ++DEPTH; }
void fepor_late_free_end(void) { --DEPTH; }

int fepor_late_free(void *PAYLOAD) {
  // the card buffer is never drawn from. the file menu closes it, opens it again and goes on with a pointer into it, which holds
  // because the heap gives the same memory back
  if (PAYLOAD == MEMORY_CARD.BASE) return 0;
  if (FLUSHING || !SDL_IsMainThread() || (DEPTH == 0 && !fepor_interp_recording())) return 0;
  const std::lock_guard<std::mutex> LOCK(WAITING_MUTEX);
  (DEPTH != 0 ? CLOSED : RECORDED).push_back(PAYLOAD);
  return 1;
}

void fepor_late_free_drawn(void) {
  const std::lock_guard<std::mutex> LOCK(WAITING_MUTEX);
  DRAWN.insert(DRAWN.end(), CLOSED.begin(), CLOSED.end());
  CLOSED.clear();
}

void fepor_late_free_presented(void) { make_frees(DRAWN, &RECORDED); }

void fepor_late_free_size_asked(void) {
  if (!any(DRAWN, RECORDED)) return;
  fepor_gx_settle();
  make_frees(DRAWN, &RECORDED);
}

int fepor_late_free_need(void) {
  if (any(DRAWN, RECORDED)) {
    fepor_gx_settle();
    return make_frees(DRAWN, &RECORDED);
  }
  return make_frees(CLOSED, nullptr);
}

void fepor_gx_settle(void) {
  if (!SDL_IsMainThread()) return;
  fepor_interp_submit_now();
  aurora::gx::fifo::drain();
}

void fepor_keep_save_slot(CardMgr *MANAGER) {
  // the largest slot, a suspend
  static SaveBlock801E4640 KEPT;
  const u8 *SLOT = reinterpret_cast<const u8 *>(MANAGER->SAVE);
  if (!MANAGER->BASE || !SLOT || SLOT < MANAGER->BASE) return;
  const auto *BLOCK = reinterpret_cast<const Blk8032AB88 *>(MANAGER->BASE - BLK8032AB88_HEADER);
  const u32 SIZE = (static_cast<s32>(BLOCK->size) < 0 ? 0u - BLOCK->size : BLOCK->size) - BLK8032AB88_HEADER;
  const size_t AT = static_cast<size_t>(SLOT - MANAGER->BASE);
  if (AT >= SIZE) return;
  const size_t LEFT = SIZE - AT;
  std::memcpy(&KEPT, SLOT, LEFT < sizeof(KEPT) ? LEFT : sizeof(KEPT));
  MANAGER->SAVE = &KEPT.SLOT;
}
