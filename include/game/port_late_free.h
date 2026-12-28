#ifndef GAME_PORT_LATE_FREE_H
#define GAME_PORT_LATE_FREE_H

// memory the game frees while something still reads it once more. free leaves the bytes alone, so that works as long as nobody
// takes the memory in between. the cache worker takes memory for a file it unpacks whenever the window thread waits, which on a
// host with a fast disc is often. so these frees wait until the frame that reads the memory has been presented
//   the windows of a closed screen, whose queued 2D draws are drawn at the start of the next frame
//   everything the update frees while frame interpolation records the frame, because then all of it is drawn after the update
#if defined(FEPOR_RUNTIME) && !defined(__MWERKS__)
struct CardMgr;
PORT_C_BEGIN
// frees between the two calls belong to a closed screen
void fepor_late_free_begin(void);
void fepor_late_free_end(void);
// 1 when the free of this payload waits
int fepor_late_free(void *PAYLOAD);
// the 2D queue is drawn, called between the draw and the update
void fepor_late_free_drawn(void);
// the frame is over, main.c
void fepor_late_free_presented(void);
// makes waiting frees for an allocator that needs the memory, first those nothing but this frame reads, then the closed screens.
// returns 0 when there were none
int fepor_late_free_need(void);
// only the first of the two, so a question for the largest free block gets the answer it had
void fepor_late_free_size_asked(void);
// waits for the draws of this frame, which read vertex arrays from cached files
void fepor_gx_settle(void);
// the save context points into the card buffer, which is freed long before a trial map starts from it. moves it to a copy
void fepor_keep_save_slot(struct CardMgr *MANAGER);
PORT_C_END
#define PORT_LATE_FREE_BEGIN() fepor_late_free_begin()
#define PORT_LATE_FREE_END() fepor_late_free_end()
#define PORT_GX_SETTLE() fepor_gx_settle()
#define PORT_KEEP_SAVE_SLOT(MANAGER) fepor_keep_save_slot(MANAGER)
#else
#define PORT_LATE_FREE_BEGIN() ((void)0)
#define PORT_LATE_FREE_END() ((void)0)
#define PORT_GX_SETTLE() ((void)0)
#define PORT_KEEP_SAVE_SLOT(MANAGER) ((void)0)
#endif

#endif
