#ifndef FEPOR_PORT_INTERP_H
#define FEPOR_PORT_INTERP_H

// graphics.frame_interpolation: extra frames between two game ticks, drawn without running any game code.
// the host records the GX byte stream of each game frame in a display list and replays it. the extra frames replay a patched copy
// in which every matrix of a perspective pass is moved by the camera's step between the last two ticks, and by its object's own step,
// and the texture matrices and the 2d layer by theirs. particles, weather, weapon trails and colours
// follow as well

#ifdef __cplusplus
extern "C" {
#endif

// main.c, after aurora_begin_frame of a game frame: starts recording when the option is on and nothing forbids it
void fepor_interp_frame_open(void);
// main.c, in fepor_present_frame before the settings window draw and aurora_end_frame. ends the recording and submits the
// frame. with extra frames due it presents them first (each a complete aurora frame) and leaves the real frame open.
// returns 0 when the run ended while it waited and no frame is open
int fepor_interp_before_present(void);
// main.c: opens the next aurora frame of a tick that presents extra frames, 0 when the run is ending
int fepor_interp_open_frame(void);
// main.c, after aurora_end_frame of the real frame
void fepor_interp_after_present(void);
// main.c, before the last aurora_end_frame of a run: closes a recording that a quitting game left open
void fepor_interp_abort(void);

// the game's own display list builder (MapGridMake) runs inside a game frame. aurora allows one list at a time, so the
// recording ends there and the rest of that frame is submitted as it comes
void fepor_interp_game_dl_begin(void *LIST, unsigned int SIZE);

// 1 while the draws of this frame are only recorded. they are drawn at the present, after the game's update
int fepor_interp_recording(void);
// ends the recording and hands over what it holds, for memory that must go before the present. this tick gets no extra frames
void fepor_interp_submit_now(void);

// the camera of a perspective pass, called by the game where it has built the view and projection matrices (CameraSetPerspective)
void fepor_interp_camera(const void *ID, const float *VIEW, const float *POS, const float *AT, const float *UP,
                         const float *PROJ);

// the draws the game names itself, so that the next tick can tell them from each other: a system (a particle node, the weather, a weapon
// trail) and then each draw with its number and age, right before the draw. fepor_interp_naming is only set while a frame is recorded whose
// draws are paired. OWN_MATRIX says that each draw has a matrix of its own, TIME is a clock that starts over when the numbers do
extern int fepor_interp_naming;
void fepor_interp_group(const void *OWNER, const void *SOURCE, unsigned int PART, float TIME, int OWN_MATRIX);
void fepor_interp_member(unsigned long long ID, float AGE);
// a trail through COUNT stored places of a blade, HEAD is the oldest one in a ring of CAPACITY, SUBDIV samples are drawn for each
void fepor_interp_trail(const void *OWNER, int SAMPLES, int SUBDIV, int HEAD, int COUNT, int CAPACITY);

typedef struct {
  unsigned int TARGET_HZ;
  unsigned int FACTOR;
  unsigned int FRAMES_RECORDED;
  unsigned int FRAMES_EXTRA;
  unsigned int FRAMES_REAL;
  unsigned int PASSES;
  unsigned int PASSES_SNAPPED;
  unsigned int PATCHED_POS;
  unsigned int PATCHED_NRM;
  unsigned int SKIP_NO_PASS;
  unsigned int SKIP_NO_PREV;
  unsigned int SKIP_MISMATCH;
  unsigned int SKIP_PARSE;
  unsigned int SKIP_GAME_LIST;
  unsigned int SKIP_OVERFLOW;
  unsigned int SKIP_LATE;
  // ticks whose list draws with a register it sets later, while the value from before the list isn't known
  unsigned int SKIP_STATE;
  unsigned int INDEXED_LOADS;
  // matrices paired with the last tick's (MOVED of them changed place), drawn for the first time, and too far from their last place
  unsigned int OBJECTS_PAIRED;
  unsigned int OBJECTS_MOVED;
  unsigned int OBJECTS_NEW;
  unsigned int OBJECTS_SNAPPED;
  unsigned int DL_MAX_BYTES;
  unsigned int PRESENTS;
  unsigned long long INTERVAL_SUM_US;
  unsigned long long INTERVAL_SQ_SUM_US;
  unsigned int INTERVAL_MAX_US;
  unsigned int INTERVAL_COUNT;
  // the real frames alone, the ticks that got extra frames and the frames planned for them in all
  unsigned long long REAL_SUM_US;
  unsigned int REAL_COUNT;
  unsigned int EXTRA_TICKS;
  unsigned int FRAMES_PLANNED;
  // texture matrices of the 3d passes and draws of the 2d layer, paired with the last tick's, drawn between the two ticks, and gone too
  // far for that. FLAT_MODELS are moved models in the 2d layer, FLAT_TICKS ticks without a camera that got extra frames
  unsigned int TEXTURES_PAIRED;
  unsigned int TEXTURES_MOVED;
  unsigned int TEXTURES_SNAPPED;
  unsigned int FLAT_PAIRED;
  unsigned int FLAT_MOVED;
  unsigned int FLAT_SNAPPED;
  unsigned int FLAT_MODELS;
  unsigned int FLAT_TICKS;
  // draws the game named, paired with the last tick's, drawn between the two ticks, and new. TRAILS weapon trails (SNAPPED with their blade), FADES draws of the 2d
  // layer whose colour goes along, SCROLLS those whose picture does, and the material and tev colours of models
  unsigned int ITEMS_PAIRED;
  unsigned int ITEMS_MOVED;
  unsigned int ITEMS_NEW;
  unsigned int TRAILS;
  unsigned int TRAILS_SNAPPED;
  unsigned int FLAT_FADES;
  unsigned int FLAT_FADES_SNAPPED;
  unsigned int FLAT_SCROLLS;
  unsigned int COLORS_PAIRED;
  unsigned int COLORS_MOVED;
  unsigned int COLORS_SNAPPED;
  // time spent reading and pairing the lists (once a tick) and patching the copies (once an extra frame)
  unsigned long long ANALYSIS_NS;
  unsigned long long PATCH_NS;
  unsigned int ANALYSIS_COUNT;
  unsigned int PATCH_COUNT;
} FeporInterpStats;
void fepor_interp_stats(FeporInterpStats *STATS);
// starts a new window of interval statistics, for the rate rows of a replay case
void fepor_interp_interval_reset(void);

// the replay state dump cannot see these two: the test switches. FEPOR_TEST_INTERP_NOPATCH=1 replays the recorded list unchanged in
// the extra frames, which proves the record and replay on their own
int fepor_interp_nopatch(void);
int fepor_interp_show(void);

#ifdef FEPOR_RUNTIME
// the hook in the game's camera setup. the arguments are the fields the game just built
#define PORT_INTERP_CAMERA(CAMERA, VIEW, PROJ) \
  fepor_interp_camera((CAMERA), &(VIEW)[0][0], &(CAMERA)->pos.x, &(CAMERA)->at.x, &(CAMERA)->up.x, &(PROJ)[0][0])
#define PORT_INTERP_GROUP(OWNER, SOURCE, PART, TIME, OWN_MATRIX) \
  (fepor_interp_naming ? fepor_interp_group((OWNER), (SOURCE), (PART), (TIME), (OWN_MATRIX)) : (void)0)
#define PORT_INTERP_MEMBER(ID, AGE) (fepor_interp_naming ? fepor_interp_member((ID), (AGE)) : (void)0)
#define PORT_INTERP_TRAIL(T) \
  (fepor_interp_naming ? fepor_interp_trail((T), (T)->W.SAMPLES, (T)->W.SUBDIV, (T)->W.HEAD, (T)->W.COUNT, (T)->W.CAPACITY) : (void)0)
#else
#define PORT_INTERP_CAMERA(CAMERA, VIEW, PROJ) ((void)0)
#define PORT_INTERP_GROUP(OWNER, SOURCE, PART, TIME, OWN_MATRIX) ((void)0)
#define PORT_INTERP_MEMBER(ID, AGE) ((void)0)
#define PORT_INTERP_TRAIL(T) ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif
