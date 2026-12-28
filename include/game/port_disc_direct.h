#ifndef FEPOR_PORT_DISC_DIRECT_H
#define FEPOR_PORT_DISC_DIRECT_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// aurora's disc library reads 2 MB at a time and keeps the last 64 of those, 128 MB in a long game. when the image holds the disc as it
// is, the game's files are read from it directly instead, with a small cache of our own. call it once after aurora_dvd_open
void fepor_disc_direct_open(const char *IMAGE);
void fepor_disc_direct_close(void);

// reads the end of the file that lies last on the disc. 0 with its name when that fails, as in an image that was cut off
int fepor_disc_complete(char *NAME, size_t SIZE);
// while the game runs, a failed read ends the program with a message, in a box too if BOX is set. the game would wait for the file for ever.
// fepor_disc_read_result (port_runtime.h) gets every read
void fepor_disc_watch(int ON, int BOX);

typedef struct {
  // files served, 0 when the image is packed or FEPOR_TEST_DISC_NOD=1 asks for the old way
  unsigned int FILES;
  unsigned long long READS;
  // what the game asked for and what was read from the image for it
  unsigned long long BYTES;
  unsigned long long FROM_IMAGE;
  unsigned int CACHE_BYTES;
} FeporDiscDirectStats;
void fepor_disc_direct_stats(FeporDiscDirectStats *STATS);

#ifdef __cplusplus
}
#endif

#endif
