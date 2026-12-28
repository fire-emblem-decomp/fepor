#ifndef FEPOR_PORT_TEXTURES_H
#define FEPOR_PORT_TEXTURES_H

// graphics.texture_pack and graphics.texture_dump. both go through aurora's texture replacement registry
// (aurora/texture.hpp), the port only picks the folders. the code is in port/src/host/port_textures.cpp

#ifdef __cplusplus
extern "C" {
#endif

// what the replay state dump and the settings window read
typedef struct {
  // the pack is registered with aurora now
  int PACK_ON;
  // files of the pack folder aurora registered, and how many times the folder was loaded
  unsigned int PACK_FILES;
  unsigned int PACK_LOADS;
  // the files the shutdown moved from aurora's dump folder into the user directory
  unsigned int DUMP_MOVED;
} FeporTextureStats;

// after aurora is up. CACHE_PATH is the cache directory aurora was started with, which holds the dump folder
void fepor_textures_start(const char *CACHE_PATH);
// follows graphics.texture_pack: loads the pack folder into aurora's registry when the option is on and removes it again when it
// goes off. called once per presented frame and once at start, a no-op while the state does not change
void fepor_textures_frame(void);
// scans the pack folder again, for a texture the player added or changed. a no-op while the pack is off
void fepor_textures_reload(void);
// after aurora has shut down: moves what the dump wrote from aurora's cache directory into the user directory
void fepor_textures_shutdown(void);
void fepor_textures_stats(FeporTextureStats *STATS);
// textures aurora has written to its dump folder in this run so far. scans the folder, so don't call it every frame
unsigned int fepor_textures_live_dump_files(void);

// the folders as text, empty when the run has no user directory
const char *fepor_textures_pack_dir(void);
const char *fepor_textures_dump_dir(void);
const char *fepor_textures_live_dump_dir(void);

#ifdef __cplusplus
}
#endif

#endif
