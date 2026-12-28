#ifndef FEPOR_PORT_RUNTIME_H
#define FEPOR_PORT_RUNTIME_H

#include <dolphin/dvd.h>
#include <dolphin/card.h>

#ifdef __cplusplus
extern "C" {
#endif

int fepor_runtime_init(const char *CAPTURE_DIR, unsigned int CAPTURE_EVERY, const char *INPUT_SCRIPT);
void fepor_runtime_shutdown(void);
void fepor_runtime_frame(unsigned int FRAME);
void fepor_cache_probe(unsigned int FRAME);
void fepor_cache_dump(void);
void fepor_poll_input(void);
void fepor_input_anchor_next_poll(const char *MESSAGE);
void fepor_log_process(const void *PROC, const void *SCRIPT, int STARTED);
BOOL fepor_dvd_open(const char *PATH, DVDFileInfo *INFO);
BOOL fepor_dvd_read_async_prio(DVDFileInfo *INFO, void *ADDR, s32 LENGTH, s32 OFFSET, DVDCallback FINISHED, s32 PRIO);
// how a read ended, see fepor_disc_watch in port_disc_direct.h
void fepor_disc_read_result(const DVDFileInfo *INFO, s32 RESULT);
s32 fepor_dvd_read_prio(DVDFileInfo *INFO, void *ADDR, s32 LENGTH, s32 OFFSET, s32 PRIO);
void fepor_card_init(const char *GAME, const char *MAKER);
s32 fepor_card_get_serial_no(s32 CHANNEL, u64 *SERIAL);
s32 fepor_card_mark_no_copy(CARDFileInfo *FILE);
s32 fepor_card_format_async(s32 CHANNEL, CARDCallback CALLBACK);
struct OSThread;
BOOL fepor_thread_cancelled(void);
// wakes the threads that sleep in OSYieldThread, for state they poll that changes outside sdk_thread.cpp
void fepor_poll_kick(void);
void fepor_window_sleep(BOOL SLEEPING);
// SDL_DelayPrecise with fewer wake-ups, see main.c
void fepor_delay(unsigned long long NS);
// 0 with FEPOR_SCHED=parallel
int fepor_sched_baton(void);
// OSDisableInterrupts for a thread outside the game that must not wait, FALSE when it would have to
BOOL fepor_try_interrupts_off(void);
// under the baton scheduler (the default) a game thread that waits for the host lets the others run, see sdk_thread.cpp
void fepor_blocking_begin(void);
void fepor_blocking_end(void);
void fepor_sched_dump(void);
void fepor_symbol_name(const void *ADDRESS, char *TEXT, unsigned long LENGTH);
void fepor_lock_owner(unsigned long *TID, void **PC);
void fepor_join_cancelled_thread(struct OSThread *THREAD);
void fepor_capture_milestone(const char *NAME, unsigned int DELAY_MS);
// writes the presented frame to the capture folder now
void fepor_capture_now(const char *NAME);
void fepor_title_started(void);
void fepor_new_game_started(void);
void fepor_chapter_ended(unsigned int CHAPTER);
void fepor_chapter_save_selection(int CONFIRM);
void fepor_chapter_save_written(void);
void fepor_map_loaded(const char *NAME);
void fepor_player_phase(unsigned int TURN);
struct Proc802B0BB8;
void fepor_battle_started(const struct Proc802B0BB8 *PROC, int ON_MAP);
struct Blk8032AB88;
struct Heap8032AB88;
// the sanitizer build poisons a heap's free memory and block headers (port_asan.cpp)
void fepor_heap_created(const struct Heap8032AB88 *HEAP);
void fepor_heap_destroyed(const struct Heap8032AB88 *HEAP);
void fepor_heap_allocated(const struct Blk8032AB88 *BLOCK);
void fepor_heap_freeing(const struct Blk8032AB88 *BLOCK);

#ifdef __cplusplus
}
#endif

#endif
