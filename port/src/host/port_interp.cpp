// graphics.frame_interpolation. extra frames between two game ticks, drawn without running game code.
// every game frame is recorded as a GX display list (aurora's public GXBeginDisplayList and GXEndDisplayList) and played
// back with GXCallDisplayList. the recorded bytes are the hardware command stream, so a walker below finds the matrices
// in it. an extra frame plays a copy in which the matrices of each perspective pass are moved by the step the camera
// takes between the last two ticks, and by the step the object they belong to takes. the texture matrices of those
// passes and the draws of the 2d layer take their own steps (port_interp_flat.cpp), and so do the draws the game names
// itself, such as particles and weapon trails (port_interp_items.cpp), and the colours of fading models. the last frame of the tick plays
// the unchanged list, so the game's own picture is exactly what it was. the extra frames run no game code and touch no
// game state, the tick, frame and input counts stay with the real frame
#include <dolphin/dolphin.h>

#include "game/port_interp.h"

#include "port_interp_bytes.h"
#include "port_interp_flat.h"
#include "port_interp_items.h"

#include "game/port_clock.h"
#include "game/port_gx_record.h"
#include "game/port_battle_pace.h"
#include "game/port_map_pace.h"
#include "game/port_options.h"
#include "game/port_perf.h"
#include "game/port_runtime.h"
#include "game/port_video_mode.h"
#include "game/port_window.h"

#include <aurora/aurora.h>
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/gx/GXCommandList.h>
#include <dolphin/mtx.h>
#include <SDL3/SDL_timer.h>

#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace {

// the list buffer. a full list drops writes without an error, so the size is generous and a list that comes near it counts as lost
// the longest list seen is 1.6 MB. a list that fills half of its room gets twice as much from the next frame on
constexpr uint32_t LIST_CAPACITY = 8u << 20;
constexpr uint32_t LIST_MOST = 48u << 20;
constexpr uint32_t LIST_SPARE = 1u << 20;
constexpr int ATTR_COUNT = 21;
constexpr int MAX_FACTOR = 5;
// a pass whose camera moved more than this fraction of its distance to the target between two ticks is a cut
constexpr float CUT_FRACTION = 0.5f;
// an object that moved more than this fraction of the camera's distance to its target between two ticks was placed, not moved
constexpr float JUMP_FRACTION = 0.08f;
// and one whose axes turned past this cosine or changed length by more than this ratio was replaced
constexpr float TURN_COS = 0.8f;
constexpr float SCALE_RATIO = 1.5f;
// the same limit for the matrix of a draw the game named, which needs no guess
constexpr float NAMED_JUMP_FRACTION = 0.5f;
// a texture matrix whose picture moved by more than TEX_LIMIT of its size in a tick, or whose axes changed by more than TEX_SHAPE,
// was replaced. a step above TEX_FREE must go on the last tick's, or it is the next cell of an animated sheet
constexpr float TEX_LIMIT = 0.06f;
constexpr float TEX_FREE = 0.01f;
constexpr float TEX_SHAPE = 0.35f;
// a menu keeps its extra frames for this many ticks after the last element moved, so the pace doesn't change with every still tick
constexpr int FLAT_HOLD_TICKS = 50;
// elements with more corners than this are left alone
constexpr uint32_t FLAT_CORNERS = 64;

struct Camera {
  const void *ID;
  float VIEW[12];
  float POS[3];
  float AT[3];
  float UP[3];
  float PROJ[16];
};

// one perspective projection load in the list, and the camera event whose projection it is (-1 when none matches)
struct Pass {
  uint32_t OFFSET;
  int EVENT;
};

enum PatchKind : uint8_t { PATCH_POS, PATCH_NRM };

// SLOT is the matrix's place in the matrix memory (a position matrix and its normal matrix share the number). KEY names what it draws: the
// slot and the bytes of the first draw after it. BEFORE is its entry in the last tick's objects, -1 when it has none, and OBJECT its own
// entry. FLAT marks a model of an orthographic pass, PASS then counts those. DROPPED is the matrix of a 2d element, which is left alone.
// GROUP and MEMBER say which draw the game named uses the matrix, and SLIDES that it turned too far, so only its place moves. STEPS is a
// matrix that found no partner
struct Patch {
  uint32_t OFFSET;
  uint8_t KIND;
  uint8_t SLOT;
  uint16_t PASS;
  uint64_t KEY;
  int BEFORE;
  int OBJECT;
  bool FLAT;
  bool DROPPED;
  int GROUP;
  int MEMBER;
  bool SLIDES;
  bool STEPS;
};

// a colour the draws after it share, a material or ambient colour (XF) or half of a tev colour (BP). KEY names the first of those draws,
// MATE the patch of its position matrix. DRAWS and MIX sum up all of them, so a colour is only taken for the last tick's when it is put on
// the same things
struct ColorLoad {
  uint32_t OFFSET;
  uint8_t REGISTER;
  uint16_t PASS;
  bool FLAT;
  uint64_t KEY;
  int MATE;
  uint32_t DRAWS;
  uint64_t MIX;
  int BEFORE;
};

// the four XF colour registers, the eight tev colour registers and the same eight as konstant colours
constexpr size_t COLOR_REGISTERS = 20;

// the registers whose value lasts from one list to the next: BP, the konstant colours that share the numbers of the tev colours, CP and XF
constexpr size_t STATE_KONST = 0x100;
constexpr size_t STATE_CP = 0x108;
constexpr size_t STATE_XF = 0x1A8;
constexpr size_t STATE_REGISTERS = 0x200;
using RegisterSet = std::bitset<STATE_REGISTERS>;

struct RegisterState {
  std::array<uint32_t, STATE_REGISTERS> VALUES{};
  RegisterSet KNOWN;
};

struct ColorObject {
  uint64_t KEY;
  uint32_t VALUE;
  int OBJECT;
  uint32_t DRAWS;
  uint64_t MIX;
  int16_t TINT;
  bool TAKEN;
};

// a texture matrix of a perspective pass. MATE is the patch of the position matrix the draw after it uses, -1 without one. VERTEX is
// the first corner of that draw when the stream holds it. SHIFT is what whole periods of a scroll add to the last tick's matrix
struct TexturePatch {
  uint32_t OFFSET;
  uint8_t WORDS;
  uint16_t PASS;
  uint64_t KEY;
  int MATE;
  bool HAS_VERTEX;
  float VERTEX[3];
  int BEFORE;
  float SHIFT[2];
};

// a texture matrix of a tick. OBJECT is the entry of its position matrix, STEP how far its picture went since the tick before
struct TextureObject {
  uint64_t KEY;
  std::array<float, 12> M;
  int OBJECT;
  float STEP[2];
  bool TAKEN;
};

// an orthographic projection load, by its values and the width it shows
struct FlatPass {
  uint64_t PROJECTION;
  float WIDTH;
};

// a matrix of a tick with that tick's camera taken out of it. a normal matrix fills the first nine values, and MATE is the entry of the
// position matrix it goes with. TAKER is the entry of the next tick that was paired with it, -1 without one
struct Object {
  uint64_t KEY;
  std::array<float, 12> WORLD;
  int MATE;
  int TAKER;
};

// what the command processor knows about vertex layouts, the part a walker needs
struct VertexState {
  uint8_t DESC[ATTR_COUNT];
  uint8_t CNT[8][ATTR_COUNT];
  uint8_t TYPE[8][ATTR_COUNT];
};

struct Analysis {
  std::vector<Pass> PASSES;
  std::vector<Patch> PATCHES;
  std::vector<TexturePatch> TEXTURES;
  std::vector<ColorLoad> COLORS;
  // what the list leaves in the registers, and those it sets only after a draw that may have used the value from before the list
  RegisterState LAST;
  RegisterSet LATE;
  std::vector<FlatPass> FLAT_PASSES;
  uint32_t INDEXED = 0;
  bool OK = false;
};

// the text of a marker in the list, with the number of the group in letters from A to P after it
constexpr char MARKER[] = "fi4:";
constexpr uint32_t MARKER_LENGTH = 8;
// how much of a draw names the colours loaded before it
constexpr uint32_t COLOR_NAME_BYTES = 64;

// this tick's list, the last tick's and the copy an extra frame plays
uint8_t *LIST;
uint8_t *OLD_LIST;
uint8_t *COPY;
// their sizes, and the one the next list to be recorded has to have
uint32_t LIST_ROOM;
uint32_t OLD_ROOM;
uint32_t COPY_ROOM;
uint32_t LIST_WANTED = LIST_CAPACITY;
bool RECORDING;
bool PREVIOUS_VALID;
std::vector<Camera> EVENTS;
std::vector<Camera> PREVIOUS_EVENTS;
std::vector<Object> PREVIOUS_OBJECTS;
std::vector<TextureObject> PREVIOUS_TEXTURES;
std::vector<ColorObject> PREVIOUS_COLORS;
// the registers as the game's last list left them. a draw before the first load of this one still uses them
RegisterState KEPT;
// the draws the game named in this tick and the last one
ItemTick ITEMS;
ItemTick PREVIOUS_ITEMS;
// the 2d elements of this tick and the last one
FlatTick FLAT;
FlatTick PREVIOUS_FLAT;
// whether they are drawn between the two ticks, and for how many more ticks a picture without a camera gets extra frames
bool FLAT_MOVES;
int FLAT_HOLD;
VertexState SEED;
unsigned int PRESENT_COUNT;
uint64_t OPEN_NS;
uint64_t LAST_PRESENT_NS;
FeporInterpStats STATS;
unsigned int INTERVAL_CAP_US = 500000;
uint64_t LAST_REAL_NS;
// a second guard on the frames of a tick: a real frame that came later than a tick after the last one takes a frame off the limit,
// and 300 ticks in time bring it back one at a time. the cost averages above are the first guard
uint32_t FRAME_LIMIT = MAX_FACTOR;
uint32_t INTIME_TICKS;
uint32_t SLIP_SCORE;
bool EXTRA_THIS_TICK;
// what one aurora frame of this run costs the window thread, as moving averages: opening it (begin_frame) and the rest (the
// list, the settings window, end_frame). a tick presents only as many frames as fit before the next retrace
uint64_t COST_OPEN_NS = 1500000;
uint64_t COST_WORK_NS = 1500000;
// the share of the tick the frames of one tick may use
constexpr float BUDGET_FRACTION = 0.93f;

bool env_flag(const char *NAME) {
  const char *VALUE = std::getenv(NAME);
  return VALUE != nullptr && VALUE[0] == '1';
}

uint32_t target_hz() {
  static const uint32_t HZ[] = {0, 100, 120, 144, 165, 240};
  const int CHOICE = fepor_option_int(FEPOR_OPT_GRAPHICS_FRAME_INTERPOLATION);
  return CHOICE > 0 && CHOICE < int(sizeof(HZ) / sizeof(HZ[0])) ? HZ[CHOICE] : 0;
}

uint32_t tick_hz() { return fepor_tv_format() == VI_PAL ? 50 : 60; }

// frames per tick the option asks for, 1 when it is off
uint32_t factor() {
  const uint32_t HZ = target_hz();
  if (HZ == 0) return 1;
  const uint32_t TICK = tick_hz();
  return std::clamp<uint32_t>((HZ + TICK / 2) / TICK, 2, MAX_FACTOR);
}

// the game's frames are recorded from the second one on, the first holds the game's own GX set up
bool usable_now() {
  return factor() > 1 && PRESENT_COUNT >= 2 &&
    !fepor_pace_hidden_now() && !fepor_battle_cut_picture() && !fepor_window_minimized();
}

// vertex layouts ---------------------------------------------------------------------------------------------------

// the GXAttr numbering: matrix indices 0 to 8, position 9, normal 10, colours 11 and 12, texture coordinates 13 to 20
void seed_vertex_state() {
  std::memset(&SEED, 0, sizeof(SEED));
  for (int A = 0; A < ATTR_COUNT; ++A) {
    GXAttrType TYPE = GX_NONE;
    GXGetVtxDesc(static_cast<GXAttr>(A), &TYPE);
    if (A == GX_VA_NRM && TYPE == GX_NONE) GXGetVtxDesc(GX_VA_NBT, &TYPE);
    SEED.DESC[A] = static_cast<uint8_t>(TYPE);
  }
  for (int F = 0; F < 8; ++F) {
    for (int A = GX_VA_POS; A < ATTR_COUNT; ++A) {
      GXCompCnt CNT = GX_POS_XY;
      GXCompType TYPE = GX_U8;
      uint8_t SHIFT = 0;
      GXGetVtxAttrFmt(static_cast<GXVtxFmt>(F), static_cast<GXAttr>(A), &CNT, &TYPE, &SHIFT);
      SEED.CNT[F][A] = static_cast<uint8_t>(CNT);
      SEED.TYPE[F][A] = static_cast<uint8_t>(TYPE);
    }
  }
}

uint32_t field(uint32_t VALUE, int BITS, int SHIFT) { return (VALUE >> SHIFT) & ((1u << BITS) - 1); }

// the command processor's own decode of the vertex descriptor and attribute format registers (CP 0x50 to 0x97)
void cp_register(VertexState &S, uint8_t REG, uint32_t V) {
  if (REG == 0x50) {
    for (int A = 0; A < 9; ++A) S.DESC[A] = uint8_t(field(V, 1, A));
    S.DESC[GX_VA_POS] = uint8_t(field(V, 2, 9));
    S.DESC[GX_VA_NRM] = uint8_t(field(V, 2, 11));
    S.DESC[GX_VA_CLR0] = uint8_t(field(V, 2, 13));
    S.DESC[GX_VA_CLR1] = uint8_t(field(V, 2, 15));
  } else if (REG == 0x60) {
    for (int T = 0; T < 8; ++T) S.DESC[GX_VA_TEX0 + T] = uint8_t(field(V, 2, T * 2));
  } else if (REG >= 0x70 && REG < 0x78) {
    const int F = REG - 0x70;
    S.CNT[F][GX_VA_POS] = uint8_t(field(V, 1, 0));
    S.TYPE[F][GX_VA_POS] = uint8_t(field(V, 3, 1));
    S.CNT[F][GX_VA_NRM] = field(V, 1, 31) ? 2 : uint8_t(field(V, 1, 9));
    S.TYPE[F][GX_VA_NRM] = uint8_t(field(V, 3, 10));
    S.CNT[F][GX_VA_CLR0] = uint8_t(field(V, 1, 13));
    S.TYPE[F][GX_VA_CLR0] = uint8_t(field(V, 3, 14));
    S.CNT[F][GX_VA_CLR1] = uint8_t(field(V, 1, 17));
    S.TYPE[F][GX_VA_CLR1] = uint8_t(field(V, 3, 18));
    S.CNT[F][GX_VA_TEX0] = uint8_t(field(V, 1, 21));
    S.TYPE[F][GX_VA_TEX0] = uint8_t(field(V, 3, 22));
  } else if (REG >= 0x80 && REG < 0x88) {
    const int F = REG - 0x80;
    S.CNT[F][GX_VA_TEX1] = uint8_t(field(V, 1, 0));
    S.TYPE[F][GX_VA_TEX1] = uint8_t(field(V, 3, 1));
    S.CNT[F][GX_VA_TEX2] = uint8_t(field(V, 1, 9));
    S.TYPE[F][GX_VA_TEX2] = uint8_t(field(V, 3, 10));
    S.CNT[F][GX_VA_TEX3] = uint8_t(field(V, 1, 18));
    S.TYPE[F][GX_VA_TEX3] = uint8_t(field(V, 3, 19));
    S.CNT[F][GX_VA_TEX4] = uint8_t(field(V, 1, 27));
    S.TYPE[F][GX_VA_TEX4] = uint8_t(field(V, 3, 28));
  } else if (REG >= 0x90 && REG < 0x98) {
    const int F = REG - 0x90;
    S.CNT[F][GX_VA_TEX5] = uint8_t(field(V, 1, 5));
    S.TYPE[F][GX_VA_TEX5] = uint8_t(field(V, 3, 6));
    S.CNT[F][GX_VA_TEX6] = uint8_t(field(V, 1, 14));
    S.TYPE[F][GX_VA_TEX6] = uint8_t(field(V, 3, 15));
    S.CNT[F][GX_VA_TEX7] = uint8_t(field(V, 1, 23));
    S.TYPE[F][GX_VA_TEX7] = uint8_t(field(V, 3, 24));
  }
}

uint32_t component_bytes(int ATTR, int TYPE) {
  if (ATTR == GX_VA_CLR0 || ATTR == GX_VA_CLR1) {
    switch (TYPE) {
    case GX_RGB565:
    case GX_RGBA4: return 2;
    case GX_RGB8:
    case GX_RGBA6: return 3;
    default: return 4;
    }
  }
  switch (TYPE) {
  case GX_U8:
  case GX_S8: return 1;
  case GX_U16:
  case GX_S16: return 2;
  default: return 4;
  }
}

uint32_t component_count(int ATTR, int CNT) {
  if (ATTR == GX_VA_POS) return CNT == GX_POS_XY ? 2 : 3;
  if (ATTR == GX_VA_NRM) return CNT == GX_NRM_XYZ ? 3 : 9;
  if (ATTR == GX_VA_CLR0 || ATTR == GX_VA_CLR1) return 1;
  return CNT == GX_TEX_S ? 1 : 2;
}

uint32_t attribute_bytes(const VertexState &S, int FMT, int A) {
  const uint32_t D = S.DESC[A];
  if (D == GX_NONE) return 0;
  const bool NBT3 = A == GX_VA_NRM && S.CNT[FMT][A] == GX_NRM_NBT3;
  if (D == GX_DIRECT) return A < GX_VA_POS ? 1 : component_bytes(A, S.TYPE[FMT][A]) * component_count(A, S.CNT[FMT][A]);
  if (D == GX_INDEX8) return NBT3 ? 3 : 1;
  return NBT3 ? 6 : 2;
}

uint32_t vertex_bytes(const VertexState &S, int FMT) {
  uint32_t SIZE = 0;
  for (int A = 0; A < ATTR_COUNT; ++A) SIZE += attribute_bytes(S, FMT, A);
  return SIZE;
}

// the byte size of an aurora command after its three byte header, or -1 when it is not one the walker knows
int64_t aurora_payload(const uint8_t *P, uint32_t LEFT, uint16_t SUB, const VertexState &S) {
  auto need = [&](uint32_t N) { return LEFT >= N; };
  if (SUB == GX_AURORA_LOAD_VIEWPORT_RENDER) return 24;
  if (SUB == GX_AURORA_LOAD_SCISSOR_RENDER || SUB == GX_AURORA_LOAD_COPY_SRC || SUB == GX_AURORA_LOAD_DISP_COPY_SRC) return 16;
  if (SUB == GX_AURORA_LOAD_PROJECTION_FULL) return 64;
  if (SUB >= GX_AURORA_LOAD_ARRAYBASE && SUB <= (GX_AURORA_LOAD_ARRAYBASE | 0x0F)) return 13;
  if (SUB == GX_AURORA_DEBUG_GROUP_PUSH || SUB == GX_AURORA_DEBUG_MARKER_INSERT) return need(2) ? 2 + int64_t(rd16(P)) : -1;
  if (SUB == GX_AURORA_DEBUG_GROUP_POP || SUB == GX_AURORA_END_OFFSCREEN) return 0;
  if (SUB == GX_AURORA_LOAD_TEXOBJ) return 34;
  if (SUB == GX_AURORA_LOAD_TLUT) return 23;
  if (SUB == GX_AURORA_DESTROY_TEXOBJ || SUB == GX_AURORA_DESTROY_TLUT) return 4;
  if (SUB == GX_AURORA_DESTROY_COPY_TEX || SUB == GX_AURORA_LOAD_COPY_DEST) return 8;
  if (SUB == GX_AURORA_LOAD_COPY_DST) return 13;
  if (SUB == GX_AURORA_SET_TEX_IMG_PTR) return 9;
  if (SUB == GX_AURORA_BEGIN_OFFSCREEN) return 8;
  if (SUB == GX_AURORA_SET_DRAWS_BLOCKING) return 1;
  if (SUB == GX_AURORA_DRAW_SIZED) {
    if (!need(5)) return -1;
    return 5 + int64_t(rd32(P + 1));
  }
  if (SUB == GX_AURORA_DRAW_INDEXED) {
    if (!need(7)) return -1;
    const int FMT = P[0] & GX_VAT_MASK;
    return 7 + int64_t(rd32(P + 3)) * 2 + int64_t(rd16(P + 1)) * vertex_bytes(S, FMT);
  }
  if (SUB == GX_AURORA_READBACK_CAPTURE_PEEKS) return need(21) ? 21 + int64_t(rd32(P + 16)) * 13 : -1;
  if (SUB == GX_AURORA_READBACK_CAPTURE_COPIES) return need(20) ? 20 + int64_t(rd32(P + 16)) * 16 : -1;
  if (SUB == GX_AURORA_CLEAR) return 25;
  if (SUB == GX2_SET_POLYGON_OFFSET) return 20;
  return -1;
}

bool is_identity(const uint8_t *P) {
  for (int I = 0; I < 12; ++I) {
    const float WANT = (I % 5 == 0) ? 1.0f : 0.0f;
    if (std::fabs(rdf(P + I * 4) - WANT) > 1e-6f) return false;
  }
  return true;
}

// where a vertex of one format holds what the walker reads: -1 when it is not in the stream as floats
struct Layout {
  uint32_t SIZE;
  int POSITION;
  int DEPTH;
  int COLOR;
  uint32_t COLOR_SIZE;
  int TEXCOORD;
  bool DIRECT;
  bool SKINNED;
  // the place in the stream as whole pixels, for the full screen fades
  int SHORTS;
};

// the texture of one map: its data, size and format, and the palette slot when it has one
struct BoundTexture {
  uint64_t NAME;
  int PALETTE;
  uint16_t WIDTH;
  uint16_t HEIGHT;
};

// textures and stage 0 stay as the last frame left them, so a list that doesn't set them again is still read right
struct DrawState {
  std::array<BoundTexture, 8> TEXTURES;
  std::array<uint64_t, 32> PALETTES;
  uint32_t STAGE0;
};
DrawState DRAW_STATE;

Layout read_layout(const VertexState &S, int FMT) {
  Layout L{0, -1, -1, -1, 0, -1, S.DESC[GX_VA_POS] == GX_DIRECT, S.DESC[GX_VA_PNMTXIDX] != GX_NONE, -1};
  for (int A = 0; A < ATTR_COUNT; ++A) {
    const uint32_t SIZE = attribute_bytes(S, FMT, A);
    if (S.DESC[A] == GX_DIRECT) {
      const bool REAL = S.TYPE[FMT][A] == GX_F32;
      if (A == GX_VA_POS && REAL) {
        L.POSITION = int(L.SIZE);
        if (S.CNT[FMT][A] != GX_POS_XY) L.DEPTH = int(L.SIZE) + 8;
      } else if (A == GX_VA_POS && S.TYPE[FMT][A] == GX_S16) {
        L.SHORTS = int(L.SIZE);
      } else if (A == GX_VA_CLR0) {
        L.COLOR = int(L.SIZE);
        L.COLOR_SIZE = SIZE;
      } else if (A == GX_VA_TEX0 && REAL && S.CNT[FMT][A] == GX_TEX_ST) {
        L.TEXCOORD = int(L.SIZE);
      }
    }
    L.SIZE += SIZE;
  }
  return L;
}

// walks the list command by command. the matrices a camera step must move are the position and normal matrix loads that follow a
// perspective projection, up to the next projection load. an identity position matrix is never moved, the game loads one before every
// switch of projection. the texture matrices of those passes, and the elements and models of the orthographic ones
class Walker {
public:
  Walker(const uint8_t *P, uint32_t LEN, Analysis &OUT, FlatTick &FLAT) : P(P), LEN(LEN), OUT(OUT), FLAT(FLAT), S(SEED) {
    PATCH_OF.fill(-1);
    OPEN_COLORS.fill(-1);
  }

  bool walk() {
    uint32_t I = 0;
    while (I < LEN) {
      const uint8_t C = P[I];
      const uint8_t OP = C & 0xF8;
      const uint32_t LEFT = LEN - I;
      if (OP == 0x00) {
        I += 1;
      } else if (OP == GX_LOAD_CP_REG) {
        if (LEFT < 6) return false;
        load_cp(P[I + 1], rd32(P + I + 2));
        I += 6;
      } else if (OP == GX_LOAD_XF_REG) {
        if (LEFT < 5) return false;
        const uint32_t HEADER = rd32(P + I + 1);
        const uint32_t COUNT = (HEADER >> 16) + 1;
        if (LEFT < 5 + COUNT * 4) return false;
        load_xf(HEADER & 0xFFFF, COUNT, I + 5);
        I += 5 + COUNT * 4;
      } else if (OP == GX_LOAD_INDX_A || OP == GX_LOAD_INDX_B || OP == GX_LOAD_INDX_C || OP == GX_LOAD_INDX_D) {
        if (LEFT < 5) return false;
        const uint32_t DST = rd16(P + I + 3) & 0x0FFF;
        if (PERSPECTIVE && (DST < 0x78 || (DST >= 0x400 && DST < 0x45A))) ++OUT.INDEXED;
        I += 5;
      } else if (OP == GX_CMD_CALL_DL) {
        I += 9;
      } else if (OP == GX_CMD_INVL_VC) {
        I += 1;
      } else if (OP == GX_AURORA) {
        if (LEFT < 3) return false;
        const uint16_t SUB = rd16(P + I + 1);
        const int64_t SIZE = aurora_payload(P + I + 3, LEFT - 3, SUB, S);
        if (SIZE < 0 || LEFT < 3 + SIZE) return false;
        if (SUB == GX_AURORA_DRAW_INDEXED) {
          name(I, 3 + uint32_t(SIZE), nullptr);
          count_draw(uint32_t(SIZE));
        }
        if (SUB == GX_AURORA_DEBUG_MARKER_INSERT) begin_group(I, 3 + uint32_t(SIZE));
        if (SUB == GX_AURORA_LOAD_TEXOBJ || SUB == GX_AURORA_LOAD_TLUT) load_texture(SUB, P + I + 3);
        I += 3 + uint32_t(SIZE);
      } else if (OP == (GX_LOAD_BP_REG & GX_OPCODE_MASK)) {
        if (LEFT < 5) return false;
        if (P[I + 1] == BP_STAGES_01) DRAW_STATE.STAGE0 = rd32(P + I + 1);
        note_bp(P[I + 1], rd32(P + I + 1));
        if ((P[I + 1] & 0xF8) == BP_TEV_COLORS) {
          load_color(I + 1, uint8_t(CHANNEL_COLORS + (P[I + 1] & 7) + ((P[I + 2] & 0x80) ? 8 : 0)));
        }
        I += 5;
      } else if (C >= 0x80) {
        if (LEFT < 3) return false;
        const Layout &L = layout(C & GX_VAT_MASK);
        const uint32_t COUNT = rd16(P + I + 1);
        const uint32_t SIZE = 3 + COUNT * L.SIZE;
        if (LEFT < SIZE) return false;
        if (GROUP >= 0) {
          add_member(I, COUNT, L);
        } else {
          name(I, SIZE, &L);
          if (!PERSPECTIVE) add_element(I, COUNT, L);
        }
        count_draw(SIZE);
        I += SIZE;
      } else {
        return false;
      }
      if (I > LEN) return false;
    }
    for (const int OPEN : OPEN_COLORS) close_color(OPEN);
    OUT.OK = true;
    return true;
  }

private:
  static constexpr uint8_t BP_STAGES_01 = 0x28;
  static constexpr uint8_t BP_TEV_COLORS = 0xE0;
  static constexpr uint8_t CHANNEL_COLORS = 4;
  static constexpr uint8_t BP_COPY = 0x52;
  static constexpr uint8_t BP_NEXT_MASK = 0xFE;
  static constexpr uint32_t BP_VALUE = 0xFFFFFF;

  const uint8_t *P;
  uint32_t LEN;
  Analysis &OUT;
  FlatTick &FLAT;
  VertexState S;
  std::array<Layout, 8> LAYOUTS{};
  uint8_t LAYOUTS_READ = 0;
  bool PERSPECTIVE = false;
  // the first row of the position matrix in use, -1 before the list sets it
  int CURRENT = -1;
  // where the list last loaded each row of the matrix memory, and the patch of the position matrix that starts there
  std::array<uint32_t, 64> ROWS{};
  std::array<int, 64> PATCH_OF;
  // the matrices loaded since the last draw. the next draw names them
  size_t UNNAMED = 0;
  size_t UNNAMED_TEXTURES = 0;
  size_t UNNAMED_COLORS = 0;
  // the colour load in use for each register, and the draws so far
  std::array<int, COLOR_REGISTERS> OPEN_COLORS;
  uint32_t DRAWS = 0;
  uint64_t DRAW_MIX = 0;
  // whether the list has used the registers yet, in a draw or a copy, and the bits the next BP load changes
  bool USED = false;
  uint32_t BP_MASK = BP_VALUE;
  // the group whose draws come next, -1 when the next draw has no name
  int GROUP = -1;

  const Layout &layout(int FMT) {
    if (!(LAYOUTS_READ & (1 << FMT))) {
      LAYOUTS[size_t(FMT)] = read_layout(S, FMT);
      LAYOUTS_READ |= uint8_t(1 << FMT);
    }
    return LAYOUTS[size_t(FMT)];
  }

  void note(size_t REGISTER, uint32_t V) {
    if (USED && !OUT.LAST.KNOWN[REGISTER]) OUT.LATE.set(REGISTER);
    OUT.LAST.KNOWN.set(REGISTER);
    OUT.LAST.VALUES[REGISTER] = V;
  }

  // the BP registers that hold a state. the others start something, are loaded with each texture, or are the scissor, which every pass sets
  void note_bp(uint8_t REG, uint32_t V) {
    if (REG == BP_NEXT_MASK) {
      BP_MASK = V & BP_VALUE;
      return;
    }
    const uint32_t MASK = BP_MASK;
    BP_MASK = BP_VALUE;
    if (REG == BP_COPY) USED = true;
    if (!(REG < 0x20 || (REG >= 0x22 && REG <= 0x43) || (REG >= 0x4F && REG <= 0x51) || (REG >= 0xC0 && REG <= 0xFD))) return;
    const bool KONST = (REG & 0xF8) == BP_TEV_COLORS && (V & 0x800000) != 0;
    const size_t REGISTER = KONST ? STATE_KONST + (REG & 7) : REG;
    if (MASK != BP_VALUE) {
      const RegisterState &OLD = OUT.LAST.KNOWN[REGISTER] ? OUT.LAST : KEPT;
      if (!OLD.KNOWN[REGISTER]) {
        if (USED) OUT.LATE.set(REGISTER);
        return;
      }
      V = (V & (MASK | ~BP_VALUE)) | (OLD.VALUES[REGISTER] & BP_VALUE & ~MASK);
    }
    note(REGISTER, V);
  }

  // the matrix numbers, vertex layouts and formats
  void note_cp(uint8_t REG, uint32_t V) {
    if (REG >= 0x30 && REG < 0x98) note(STATE_CP + REG, V);
  }

  // the channels, matrix numbers and texture coordinates. every pass sets the viewport and the projection
  void note_xf(uint32_t ADDR, uint32_t COUNT, uint32_t AT) {
    for (uint32_t i = 0; i < COUNT; ++i) {
      const uint32_t REG = ADDR + i - 0x1000;
      if (REG < STATE_REGISTERS - STATE_XF && (REG < 0x1A || REG > 0x26)) note(STATE_XF + REG, rd32(P + AT + i * 4));
    }
  }

  void load_cp(uint8_t REG, uint32_t V) {
    note_cp(REG, V);
    if (REG == 0x30) {
      CURRENT = int(V & 63);
    } else if (REG >= 0x50) {
      cp_register(S, REG, V);
      LAYOUTS_READ = 0;
    }
  }

  void load_xf(uint32_t ADDR, uint32_t COUNT, uint32_t AT) {
    if (ADDR >= 0x1000) note_xf(ADDR, COUNT, AT);
    if (ADDR < 0x100 && ADDR % 4 == 0) {
      for (uint32_t i = 0; i + 4 <= COUNT && ADDR + i < 0x100; i += 4) ROWS[(ADDR + i) / 4] = AT + i * 4;
    }
    if (ADDR == 0x1018) {
      CURRENT = int(rd32(P + AT) & 63);
    } else if (ADDR == 0x1020 && COUNT == 7) {
      PERSPECTIVE = rd32(P + AT + 24) == 0;
      if (PERSPECTIVE) {
        OUT.PASSES.push_back({AT, -1});
      } else {
        const float SCALE = std::fabs(rdf(P + AT));
        OUT.FLAT_PASSES.push_back({hash_bytes(0, P + AT, 24), SCALE > 0.0f ? 2.0f / SCALE : 0.0f});
      }
    } else if (ADDR < 0x78 && COUNT == 12 && ADDR % 12 == 0) {
      const bool PATCHED = !is_identity(P + AT) && any_pass();
      PATCH_OF[ADDR / 4] = PATCHED ? int(OUT.PATCHES.size()) : -1;
      if (PATCHED) add_patch(AT, PATCH_POS, uint8_t(ADDR / 4), ADDR);
    } else if (ADDR >= 0x400 && ADDR < 0x45A && COUNT == 9) {
      if (any_pass()) add_patch(AT, PATCH_NRM, uint8_t((ADDR - 0x400) / 3), ADDR);
    } else if (PERSPECTIVE && ADDR >= 0x78 && ADDR < 0xF0 && (COUNT == 8 || COUNT == 12)) {
      OUT.TEXTURES.push_back({AT, uint8_t(COUNT), uint16_t(OUT.PASSES.size() - 1), ADDR, -1, false, {}, -1, {}});
    } else if (ADDR >= 0x100A && ADDR <= 0x100D && COUNT == 1) {
      load_color(AT, uint8_t(ADDR - 0x100A));
    }
  }

  bool any_pass() const { return PERSPECTIVE || !OUT.FLAT_PASSES.empty(); }

  void add_patch(uint32_t AT, PatchKind KIND, uint8_t SLOT, uint32_t ADDR) {
    const size_t PASS = (PERSPECTIVE ? OUT.PASSES.size() : OUT.FLAT_PASSES.size()) - 1;
    OUT.PATCHES.push_back({AT, KIND, SLOT, uint16_t(PASS), ADDR, -1, -1, !PERSPECTIVE, false, -1, -1, false, false});
  }

  // sums up the draws, so two colour loads can be compared by what they colour
  void count_draw(uint32_t SIZE) {
    USED = true;
    ++DRAWS;
    DRAW_MIX += mix(0, SIZE);
  }

  void close_color(int I) {
    if (I < 0) return;
    ColorLoad &C = OUT.COLORS[size_t(I)];
    C.DRAWS = DRAWS - C.DRAWS;
    C.MIX = DRAW_MIX - C.MIX;
  }

  void load_color(uint32_t AT, uint8_t REGISTER) {
    if (!any_pass()) return;
    int &OPEN = OPEN_COLORS[REGISTER];
    if (OPEN >= 0 && OUT.COLORS[size_t(OPEN)].DRAWS == DRAWS) {
      // nothing was drawn with the last one
      OUT.COLORS[size_t(OPEN)].OFFSET = AT;
      return;
    }
    close_color(OPEN);
    OPEN = int(OUT.COLORS.size());
    const size_t PASS = (PERSPECTIVE ? OUT.PASSES.size() : OUT.FLAT_PASSES.size()) - 1;
    OUT.COLORS.push_back({AT, REGISTER, uint16_t(PASS), !PERSPECTIVE, REGISTER, -1, DRAWS, DRAW_MIX, -1});
  }

  // a marker of fepor_interp_group. aurora never sees it, its bytes become nops
  void begin_group(uint32_t AT, uint32_t SIZE) {
    if (SIZE != 5 + MARKER_LENGTH || std::memcmp(P + AT + 5, MARKER, sizeof(MARKER) - 1) != 0) return;
    uint32_t INDEX = 0;
    for (uint32_t i = sizeof(MARKER) - 1; i < MARKER_LENGTH; ++i) INDEX = INDEX * 16 + uint32_t(P[AT + 5 + i] - 'A');
    std::memset(LIST + AT, GX_NOP, SIZE);
    GROUP = INDEX < ITEMS.GROUPS.size() && ITEMS.GROUPS[INDEX].MEMBERS > 0 ? int(INDEX) : -1;
    if (GROUP < 0) return;
    ITEMS.GROUPS[INDEX].FLAT = !PERSPECTIVE;
    ITEMS.GROUPS[INDEX].PASS = int(PERSPECTIVE ? OUT.PASSES.size() : OUT.FLAT_PASSES.size()) - 1;
  }

  // a draw the game named. its matrices need no key, they belong to the member or to its group
  void add_member(uint32_t DRAW, uint32_t COUNT, const Layout &L) {
    ItemGroup &G = ITEMS.GROUPS[size_t(GROUP)];
    const uint32_t INDEX = G.FIRST + G.DRAWN;
    ItemMember &M = ITEMS.MEMBERS[INDEX];
    M.VERTICES = DRAW + 3;
    M.COUNT = uint16_t(COUNT);
    M.STRIDE = uint16_t(L.SIZE);
    M.POSITION = int16_t(L.POSITION);
    M.COLOR = int16_t(L.COLOR_SIZE == 4 ? L.COLOR : -1);
    M.FLOATS = L.DEPTH >= 0 ? 3 : 2;
    M.PRIMITIVE = P[DRAW] & GX_OPCODE_MASK;
    for (; UNNAMED < OUT.PATCHES.size(); ++UNNAMED) {
      OUT.PATCHES[UNNAMED].GROUP = GROUP;
      OUT.PATCHES[UNNAMED].DROPPED = false;
    }
    const int MATE = CURRENT >= 0 ? PATCH_OF[size_t(CURRENT)] : -1;
    if (MATE >= 0 && OUT.PATCHES[size_t(MATE)].GROUP == GROUP) OUT.PATCHES[size_t(MATE)].MEMBER = int(INDEX);
    const uint64_t NAME = mix(mix(uint64_t(reinterpret_cast<uintptr_t>(G.OWNER)), G.PART), M.ID);
    for (; UNNAMED_TEXTURES < OUT.TEXTURES.size(); ++UNNAMED_TEXTURES) {
      TexturePatch &ENTRY = OUT.TEXTURES[UNNAMED_TEXTURES];
      ENTRY.KEY = mix(NAME, ENTRY.KEY);
      ENTRY.MATE = MATE;
      // the middle of the picture
      ENTRY.HAS_VERTEX = true;
      ENTRY.VERTEX[0] = 0.5f;
      ENTRY.VERTEX[1] = 0.5f;
      ENTRY.VERTEX[2] = 1.0f;
    }
    for (; UNNAMED_COLORS < OUT.COLORS.size(); ++UNNAMED_COLORS) OUT.COLORS[UNNAMED_COLORS].KEY = mix(NAME, OUT.COLORS[UNNAMED_COLORS].KEY);
    if (++G.DRAWN == G.MEMBERS) GROUP = -1;
  }

  void load_texture(uint16_t SUB, const uint8_t *DATA) {
    if (SUB == GX_AURORA_LOAD_TLUT) {
      // the data pointer
      DRAW_STATE.PALETTES[DATA[0] & 31] = hash_bytes(0, DATA + 1, 8);
      return;
    }
    // the data pointer, the width, the height and the format, then the palette slot
    const uint32_t FORMAT = rd32(DATA + 17);
    const bool INDEXED = FORMAT == GX_TF_C4 || FORMAT == GX_TF_C8 || FORMAT == GX_TF_C14X2;
    DRAW_STATE.TEXTURES[DATA[0] & 7] = {hash_bytes(0, DATA + 1, 20), INDEXED ? int(rd32(DATA + 21) & 31) : -1,
                                         uint16_t(rd32(DATA + 9)), uint16_t(rd32(DATA + 13))};
  }

  // the bytes of a draw without its colours, which pulse while the thing stays the same
  uint64_t hash_shape(uint32_t DRAW, uint32_t SIZE, const Layout &L) const {
    uint64_t HASH = mix(SIZE, P[DRAW]);
    const uint32_t AFTER = uint32_t(L.COLOR) + L.COLOR_SIZE;
    for (uint32_t V = DRAW + 3; V < DRAW + SIZE; V += L.SIZE) {
      HASH = hash_bytes(HASH, P + V, uint32_t(L.COLOR));
      HASH = hash_bytes(HASH, P + V + AFTER, L.SIZE - AFTER);
    }
    return HASH;
  }

  // a colour is named by the first draw after it: its size and its first corners when they hold no colour
  void name_colors(uint32_t DRAW, uint32_t SIZE, const Layout *L) {
    const bool TINTED = L != nullptr && L->COLOR >= 0;
    const uint64_t HASH = TINTED ? mix(SIZE, P[DRAW]) : hash_bytes(SIZE, P + DRAW, std::min(SIZE, COLOR_NAME_BYTES));
    const int ROW = L != nullptr && L->SKINNED ? P[DRAW + 3] & 63 : CURRENT;
    for (; UNNAMED_COLORS < OUT.COLORS.size(); ++UNNAMED_COLORS) {
      ColorLoad &ENTRY = OUT.COLORS[UNNAMED_COLORS];
      ENTRY.KEY = mix(HASH, ENTRY.KEY);
      ENTRY.MATE = ROW < 0 ? -1 : PATCH_OF[size_t(ROW)];
    }
  }

  void name(uint32_t DRAW, uint32_t SIZE, const Layout *L) {
    if (UNNAMED_COLORS != OUT.COLORS.size()) name_colors(DRAW, SIZE, L);
    if (UNNAMED == OUT.PATCHES.size() && UNNAMED_TEXTURES == OUT.TEXTURES.size()) return;
    const bool DIRECT = L != nullptr && L->DIRECT;
    const uint64_t HASH = hash_bytes(SIZE, P + DRAW, SIZE);
    for (; UNNAMED < OUT.PATCHES.size(); ++UNNAMED) {
      Patch &ENTRY = OUT.PATCHES[UNNAMED];
      ENTRY.KEY = mix(HASH, ENTRY.KEY);
      // a 2d element is moved by its corners, never by its matrix
      ENTRY.DROPPED = ENTRY.FLAT && (DIRECT || PERSPECTIVE);
    }
    if (UNNAMED_TEXTURES == OUT.TEXTURES.size()) return;
    const uint64_t SHAPE = L != nullptr && L->COLOR >= 0 ? hash_shape(DRAW, SIZE, *L) : HASH;
    const int ROW = L != nullptr && L->SKINNED ? P[DRAW + 3] & 63 : CURRENT;
    for (; UNNAMED_TEXTURES < OUT.TEXTURES.size(); ++UNNAMED_TEXTURES) {
      TexturePatch &ENTRY = OUT.TEXTURES[UNNAMED_TEXTURES];
      ENTRY.KEY = mix(SHAPE, ENTRY.KEY);
      ENTRY.MATE = ROW < 0 ? -1 : PATCH_OF[size_t(ROW)];
      ENTRY.HAS_VERTEX = L != nullptr && L->POSITION >= 0 && SIZE > 3;
      if (!ENTRY.HAS_VERTEX) continue;
      const uint8_t *CORNER = P + DRAW + 3;
      ENTRY.VERTEX[0] = rdf(CORNER + L->POSITION);
      ENTRY.VERTEX[1] = rdf(CORNER + L->POSITION + 4);
      ENTRY.VERTEX[2] = L->DEPTH >= 0 ? rdf(CORNER + L->DEPTH) : 0.0f;
    }
  }

  void add_element(uint32_t DRAW, uint32_t COUNT, const Layout &L) {
    if (L.SKINNED || !L.DIRECT || CURRENT < 0 || CURRENT > 62) return;
    const int LOADED = PATCH_OF[size_t(CURRENT)];
    if (LOADED >= 0) {
      // a matrix of a 3d pass moves with the camera
      if (!OUT.PATCHES[size_t(LOADED)].FLAT) return;
      OUT.PATCHES[size_t(LOADED)].DROPPED = true;
    }
    const bool TEXTURED = (DRAW_STATE.STAGE0 & 0x40) != 0;
    const uint32_t ROW_X = ROWS[size_t(CURRENT)];
    const uint32_t ROW_Y = ROWS[size_t(CURRENT) + 1];
    const bool SHORT = L.POSITION < 0 && L.SHORTS >= 0;
    if ((L.POSITION < 0 && !SHORT) || COUNT == 0 || COUNT > FLAT_CORNERS || OUT.FLAT_PASSES.empty() || ROW_X == 0 || ROW_Y == 0) return;
    if (TEXTURED && L.TEXCOORD < 0 && !SHORT) return;
    float X[4];
    float Y[4];
    for (uint32_t i = 0; i < 4; ++i) {
      X[i] = rdf(P + ROW_X + i * 4);
      Y[i] = rdf(P + ROW_Y + i * 4);
    }
    if (std::fabs(X[0] * Y[1] - X[1] * Y[0]) < 1e-6f) return;
    FlatElement E{};
    E.VERTICES = DRAW + 3;
    E.COUNT = uint16_t(COUNT);
    E.STRIDE = uint16_t(L.SIZE);
    E.POSITION = int16_t(SHORT ? L.SHORTS : L.POSITION);
    E.TEXCOORD = int16_t(TEXTURED ? L.TEXCOORD : -1);
    E.TINT_AT = int16_t(L.COLOR_SIZE == 4 ? L.COLOR : -1);
    E.SHORT = SHORT;
    E.SHEET = mix(OUT.FLAT_PASSES.back().PROJECTION, uint64_t(P[DRAW]) | uint64_t(COUNT) << 8 | uint64_t(L.SIZE) << 24);
    if (TEXTURED) {
      const BoundTexture &T = DRAW_STATE.TEXTURES[DRAW_STATE.STAGE0 & 7];
      E.SHEET = mix(E.SHEET, T.NAME);
      E.WIDTH = T.WIDTH;
      E.HEIGHT = T.HEIGHT;
      if (T.PALETTE >= 0) E.SHEET = mix(E.SHEET, DRAW_STATE.PALETTES[size_t(T.PALETTE)]);
    }
    if (L.COLOR >= 0 && L.COLOR_SIZE == 4) std::memcpy(E.COLOR, P + E.VERTICES + L.COLOR, sizeof(E.COLOR));
    E.LINEAR[0] = X[0];
    E.LINEAR[1] = X[1];
    E.LINEAR[2] = Y[0];
    E.LINEAR[3] = Y[1];
    E.CORNER = uint32_t(FLAT.CORNERS.size());
    E.BEFORE = -1;
    E.KEY = E.SHEET;
    for (uint32_t i = 0; i < COUNT; ++i) {
      const uint8_t *V = P + E.VERTICES + i * L.SIZE;
      const float PX = SHORT ? float(int16_t(rd16(V + L.SHORTS))) : rdf(V + L.POSITION);
      const float PY = SHORT ? float(int16_t(rd16(V + L.SHORTS + 2))) : rdf(V + L.POSITION + 4);
      const float PZ = SHORT ? 0.0f : L.DEPTH >= 0 ? rdf(V + L.DEPTH) : 0.0f;
      FlatCorner CORNER{X[0] * PX + X[1] * PY + X[2] * PZ + X[3], Y[0] * PX + Y[1] * PY + Y[2] * PZ + Y[3], 0.0f, 0.0f};
      if (E.TEXCOORD >= 0) {
        CORNER.U = rdf(V + L.TEXCOORD);
        CORNER.V = rdf(V + L.TEXCOORD + 4);
        E.KEY = hash_bytes(E.KEY, V + L.TEXCOORD, 8);
      }
      FLAT.CORNERS.push_back(CORNER);
    }
    FLAT.ELEMENTS.push_back(E);
  }
};

// matrices ---------------------------------------------------------------------------------------------------------

float dot3(const float *A, const float *B) { return A[0] * B[0] + A[1] * B[1] + A[2] * B[2]; }

float length3(const float *A) { return std::sqrt(dot3(A, A)); }

float delta_length(const float *A, const float *B) {
  const float D[3] = {A[0] - B[0], A[1] - B[1], A[2] - B[2]};
  return length3(D);
}

// the 3x4 matrix D that takes the view of the last tick to the view of the step S between the two ticks: V(S) times the inverse of
// the last tick's view. a rigid view (rotation and translation) is all the game builds with its look-at
bool step_matrix(const Camera &BEFORE, const Camera &AFTER, float S, float *D) {
  const float DISTANCE = delta_length(AFTER.POS, AFTER.AT);
  if (DISTANCE < 1e-3f || AFTER.ID != BEFORE.ID) return false;
  if (delta_length(AFTER.POS, BEFORE.POS) > CUT_FRACTION * DISTANCE || delta_length(AFTER.AT, BEFORE.AT) > CUT_FRACTION * DISTANCE) {
    return false;
  }
  auto lerp3 = [S](const float *FROM, const float *TO) {
    return Vec{FROM[0] + (TO[0] - FROM[0]) * S, FROM[1] + (TO[1] - FROM[1]) * S, FROM[2] + (TO[2] - FROM[2]) * S};
  };
  const Vec POS = lerp3(BEFORE.POS, AFTER.POS);
  const Vec AT = lerp3(BEFORE.AT, AFTER.AT);
  const Vec UP = lerp3(BEFORE.UP, AFTER.UP);
  Mtx VIEW;
  C_MTXLookAt(VIEW, &POS, &UP, &AT);
  const float *V = AFTER.VIEW;
  // inverse of a rigid [R|t] is [R^T|-R^T t]
  float INV[12];
  for (int R = 0; R < 3; ++R) {
    for (int C = 0; C < 3; ++C) INV[R * 4 + C] = V[C * 4 + R];
    INV[R * 4 + 3] = -(V[0 * 4 + R] * V[3] + V[1 * 4 + R] * V[7] + V[2 * 4 + R] * V[11]);
  }
  for (int R = 0; R < 3; ++R) {
    for (int C = 0; C < 4; ++C) {
      float SUM = (C == 3) ? VIEW[R][3] : 0.0f;
      for (int K = 0; K < 3; ++K) SUM += VIEW[R][K] * INV[K * 4 + C];
      D[R * 4 + C] = SUM;
    }
  }
  return true;
}

void apply_pos(uint8_t *P, const float *D) {
  float M[12];
  for (int I = 0; I < 12; ++I) M[I] = rdf(P + I * 4);
  float R[12];
  for (int ROW = 0; ROW < 3; ++ROW) {
    for (int C = 0; C < 4; ++C) {
      float SUM = (C == 3) ? D[ROW * 4 + 3] : 0.0f;
      for (int K = 0; K < 3; ++K) SUM += D[ROW * 4 + K] * M[K * 4 + C];
      R[ROW * 4 + C] = SUM;
    }
  }
  for (int I = 0; I < 12; ++I) wrf(P + I * 4, R[I]);
}

void apply_nrm(uint8_t *P, const float *D) {
  float N[9];
  for (int I = 0; I < 9; ++I) N[I] = rdf(P + I * 4);
  float R[9];
  for (int ROW = 0; ROW < 3; ++ROW) {
    for (int C = 0; C < 3; ++C) {
      float SUM = 0.0f;
      for (int K = 0; K < 3; ++K) SUM += D[ROW * 4 + K] * N[K * 3 + C];
      R[ROW * 3 + C] = SUM;
    }
  }
  for (int I = 0; I < 9; ++I) wrf(P + I * 4, R[I]);
}

// objects ----------------------------------------------------------------------------------------------------------

// a view space matrix with the rigid view V taken out of it: V^-1 * M, or R^-1 * N for a normal matrix
std::array<float, 12> to_world(const uint8_t *P, uint8_t KIND, const float *V) {
  std::array<float, 12> W{};
  const int COLUMNS = KIND == PATCH_POS ? 4 : 3;
  float M[12];
  for (int I = 0; I < 3 * COLUMNS; ++I) M[I] = rdf(P + I * 4);
  if (KIND == PATCH_POS) {
    for (int R = 0; R < 3; ++R) M[R * 4 + 3] -= V[R * 4 + 3];
  }
  for (int R = 0; R < 3; ++R) {
    for (int C = 0; C < COLUMNS; ++C) {
      for (int K = 0; K < 3; ++K) W[R * COLUMNS + C] += V[K * 4 + R] * M[K * COLUMNS + C];
    }
  }
  return W;
}

float move_length(const std::array<float, 12> &A, const std::array<float, 12> &B) {
  const float D[3] = {A[3] - B[3], A[7] - B[7], A[11] - B[11]};
  return length3(D);
}

// whether the 3x3 part of B is a small step from A's
bool same_shape(const std::array<float, 12> &A, const std::array<float, 12> &B, int COLUMNS) {
  for (int C = 0; C < 3; ++C) {
    const float X[3] = {A[C], A[COLUMNS + C], A[2 * COLUMNS + C]};
    const float Y[3] = {B[C], B[COLUMNS + C], B[2 * COLUMNS + C]};
    const float LX = length3(X);
    const float LY = length3(Y);
    if (LX < 1e-6f && LY < 1e-6f) continue;
    if (LX > LY * SCALE_RATIO || LY > LX * SCALE_RATIO || dot3(X, Y) < TURN_COS * LX * LY) return false;
  }
  return true;
}

bool same_place(const std::array<float, 12> &A, const std::array<float, 12> &B) {
  for (size_t i = 0; i < 12; ++i) {
    if (std::fabs(A[i] - B[i]) > 1e-3f) return false;
  }
  return true;
}

constexpr float NO_VIEW[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};

bool camera_only() {
  static const bool ON = env_flag("FEPOR_TEST_INTERP_CAMERA_ONLY");
  return ON;
}

// the matrix of a draw the game named. its partner is known, so it may go further than a guessed one, and when it turned too far its
// place still moves
void pair_named(const Analysis &A, Patch &P, const std::array<float, 12> &WORLD, const std::vector<int> &EVENTS_BEFORE) {
  if (P.MEMBER < 0) return;
  ItemGroup &G = ITEMS.GROUPS[size_t(P.GROUP)];
  ItemMember &M = ITEMS.MEMBERS[size_t(P.MEMBER)];
  int BEFORE = -1;
  if (G.OWN_MATRIX) {
    M.OBJECT = P.OBJECT;
    if (M.BEFORE >= 0) BEFORE = PREVIOUS_ITEMS.MEMBERS[size_t(M.BEFORE)].OBJECT;
  } else {
    G.OBJECT = P.OBJECT;
    if (G.BEFORE >= 0) BEFORE = PREVIOUS_ITEMS.GROUPS[size_t(G.BEFORE)].OBJECT;
  }
  if (BEFORE < 0 || size_t(BEFORE) >= PREVIOUS_OBJECTS.size() || (!P.FLAT && EVENTS_BEFORE[P.PASS] < 0)) return;
  const Object &O = PREVIOUS_OBJECTS[size_t(BEFORE)];
  float LIMIT = NAMED_JUMP_FRACTION;
  if (P.FLAT) {
    LIMIT *= A.FLAT_PASSES[P.PASS].WIDTH;
  } else {
    const Camera &C = EVENTS[size_t(A.PASSES[P.PASS].EVENT)];
    LIMIT *= delta_length(C.POS, C.AT);
  }
  const float MOVED = move_length(O.WORLD, WORLD);
  if (!(MOVED < LIMIT)) {
    ++STATS.OBJECTS_SNAPPED;
    return;
  }
  P.BEFORE = BEFORE;
  P.SLIDES = !same_shape(O.WORLD, WORLD, 4);
  ++STATS.OBJECTS_PAIRED;
  if (MOVED > 1e-4f) ++STATS.OBJECTS_MOVED;
}

// pairs each matrix with the one that drew the same thing in the last tick. two units of one class share a key, so the nearest free one
// is taken. EVENTS_BEFORE says which passes have a camera in the last tick. a model of an orthographic pass has no camera to take out
void pair_objects(Analysis &A, const std::vector<int> &EVENTS_BEFORE, std::vector<Object> &NOW) {
  NOW.clear();
  NOW.reserve(A.PATCHES.size());
  std::unordered_map<uint64_t, std::vector<int>> INDEX;
  // the matrices of named draws have no key
  for (size_t I = 0; I < PREVIOUS_OBJECTS.size(); ++I) {
    if (PREVIOUS_OBJECTS[I].KEY != 0) INDEX[PREVIOUS_OBJECTS[I].KEY].push_back(int(I));
  }
  // the position matrix last loaded in each slot: its entry in NOW and the entry of the last tick it was paired with
  std::array<std::array<int, 2>, 64> MATES;
  MATES.fill({-1, -1});
  for (Patch &P : A.PATCHES) {
    const int EVENT = P.FLAT ? -1 : A.PASSES[P.PASS].EVENT;
    if (P.DROPPED || (!P.FLAT && EVENT < 0)) continue;
    const float *VIEW = P.FLAT ? NO_VIEW : EVENTS[size_t(EVENT)].VIEW;
    const uint64_t KEY = P.GROUP >= 0 ? 0 : mix(P.KEY, P.FLAT ? A.FLAT_PASSES[P.PASS].PROJECTION : uint64_t(reinterpret_cast<uintptr_t>(EVENTS[size_t(EVENT)].ID)));
    const std::array<int, 2> MATE = MATES[P.SLOT];
    P.OBJECT = int(NOW.size());
    NOW.push_back({KEY, to_world(LIST + P.OFFSET, P.KIND, VIEW), P.KIND == PATCH_NRM ? MATE[0] : -1, -1});
    if (P.KIND == PATCH_POS) MATES[P.SLOT] = {P.OBJECT, -1};
    if (P.GROUP >= 0) {
      pair_named(A, P, NOW.back().WORLD, EVENTS_BEFORE);
      continue;
    }
    if (camera_only() || (!P.FLAT && EVENTS_BEFORE[P.PASS] < 0)) continue;
    const auto FOUND = INDEX.find(KEY);
    P.STEPS = true;
    if (FOUND == INDEX.end()) {
      ++STATS.OBJECTS_NEW;
      continue;
    }
    const std::array<float, 12> &WORLD = NOW.back().WORLD;
    const int COLUMNS = P.KIND == PATCH_POS ? 4 : 3;
    float BEST = JUMP_FRACTION * (P.FLAT ? A.FLAT_PASSES[P.PASS].WIDTH : delta_length(EVENTS[size_t(EVENT)].POS, EVENTS[size_t(EVENT)].AT));
    for (const int I : FOUND->second) {
      const Object &O = PREVIOUS_OBJECTS[size_t(I)];
      if (P.KIND == PATCH_NRM) {
        // a normal matrix has no place of its own, it follows its position matrix
        if (MATE[1] < 0 || O.MATE != MATE[1] || !same_shape(O.WORLD, WORLD, COLUMNS)) continue;
        P.BEFORE = I;
        break;
      }
      if (O.TAKER >= 0) {
        // the same thing drawn twice in one place, such as a blade and its newest after-image, goes along with the first
        if (!same_place(NOW[size_t(O.TAKER)].WORLD, WORLD)) continue;
        P.BEFORE = I;
        BEST = move_length(O.WORLD, WORLD);
        break;
      }
      if (!same_shape(O.WORLD, WORLD, COLUMNS)) continue;
      const float MOVED = move_length(O.WORLD, WORLD);
      if (MOVED < BEST) {
        BEST = MOVED;
        P.BEFORE = I;
      }
    }
    if (P.BEFORE < 0) {
      ++STATS.OBJECTS_SNAPPED;
      continue;
    }
    P.STEPS = false;
    PREVIOUS_OBJECTS[size_t(P.BEFORE)].TAKER = P.OBJECT;
    ++STATS.OBJECTS_PAIRED;
    if (P.KIND == PATCH_POS) {
      MATES[P.SLOT][1] = P.BEFORE;
      if (BEST > 1e-4f) {
        ++STATS.OBJECTS_MOVED;
        if (P.FLAT) ++STATS.FLAT_MODELS;
      }
    }
  }
}

// a trail hangs on a blade. when the blade steps to its new place because it turned too far, a trail that is half way there would hang in
// the air behind it, so it steps too. the blade is a rigid thing near the trail's end, any part that steps there counts
void trails_follow_blades(const Analysis &A, const std::vector<Object> &NOW) {
  for (ItemGroup &G : ITEMS.GROUPS) {
    if (!G.TRAIL || G.BEFORE < 0 || G.FLAT) continue;
    float NEW[2][3];
    float OLD[2][3];
    trail_blade(ITEMS, G, LIST, NEW);
    trail_blade(PREVIOUS_ITEMS, PREVIOUS_ITEMS.GROUPS[size_t(G.BEFORE)], OLD_LIST, OLD);
    const float X[3] = {NEW[1][0] - NEW[0][0], NEW[1][1] - NEW[0][1], NEW[1][2] - NEW[0][2]};
    const float Y[3] = {OLD[1][0] - OLD[0][0], OLD[1][1] - OLD[0][1], OLD[1][2] - OLD[0][2]};
    const float LENGTH = length3(X);
    bool STEPS = dot3(X, Y) < TURN_COS * LENGTH * length3(Y);
    for (const Patch &P : A.PATCHES) {
      if (STEPS) break;
      if (!P.STEPS || P.KIND != PATCH_POS || P.FLAT || P.PASS != G.PASS || P.OBJECT < 0) continue;
      const std::array<float, 12> &W = NOW[size_t(P.OBJECT)].WORLD;
      const float PLACE[3] = {W[3], W[7], W[11]};
      STEPS = std::min(delta_length(PLACE, NEW[0]), delta_length(PLACE, NEW[1])) < LENGTH;
    }
    if (!STEPS) continue;
    G.BEFORE = -1;
    ++STATS.TRAILS_SNAPPED;
  }
}

// whether a texture matrix went a small step since the last tick. STEP gets the way of the picture in parts of its size, SHIFT the
// whole periods a scroll jumped back by, which the picture doesn't show
bool texture_step(const TexturePatch &T, const TextureObject &BEFORE, const TextureObject &NOW, float *STEP, float *SHIFT) {
  const float *A = BEFORE.M.data();
  const float *B = NOW.M.data();
  bool TURNED = false;
  for (int R = 0; R < T.WORDS / 4; ++R) {
    const float CHANGE = delta_length(A + R * 4, B + R * 4);
    const float SIZE = std::max(length3(A + R * 4), length3(B + R * 4));
    if (CHANGE > TEX_SHAPE * SIZE) return false;
    TURNED |= CHANGE > 1e-4f * SIZE;
  }
  // a projected texture divides by the third row, its step is one of the divided coordinates
  if (T.WORDS == 12 && length3(B + 8) > 1e-6f) {
    const float DEPTH = T.HAS_VERTEX ? dot3(B + 8, T.VERTEX) + B[11] : B[11];
    if (std::fabs(DEPTH) < 1e-3f) return false;
    for (int R = 0; R < 2; ++R) {
      STEP[R] = (B[R * 4 + 3] - A[R * 4 + 3]) / DEPTH;
      SHIFT[R] = 0.0f;
    }
    return std::fabs(B[11] - A[11]) < TEX_SHAPE * std::fabs(DEPTH) && std::hypot(STEP[0], STEP[1]) < TEX_LIMIT;
  }
  if (T.WORDS == 12 && B[11] != A[11]) return false;
  for (int R = 0; R < 2; ++R) {
    float WAY = B[R * 4 + 3] - A[R * 4 + 3];
    SHIFT[R] = 0.0f;
    // a matrix that turns moves the picture by another way at every place, so the first corner decides
    if (T.HAS_VERTEX) WAY += dot3(B + R * 4, T.VERTEX) - dot3(A + R * 4, T.VERTEX);
    if (T.HAS_VERTEX || !TURNED) SHIFT[R] = std::round(WAY);
    STEP[R] = WAY - SHIFT[R];
  }
  const float LENGTH = std::hypot(STEP[0], STEP[1]);
  if (LENGTH <= TEX_FREE) return true;
  if (LENGTH > TEX_LIMIT) return false;
  const float OFF[2] = {STEP[0] - BEFORE.STEP[0], STEP[1] - BEFORE.STEP[1]};
  return std::hypot(OFF[0], OFF[1]) < 0.5f * LENGTH;
}

// a texture matrix belongs to the thing whose position matrix it is drawn with, so it is paired with the one that thing had in the last
// tick. a thing without a partner is new, or drawn from the stream with pulsing colours. then only a key both ticks have once will do
void pair_textures(Analysis &A, const std::vector<int> &EVENTS_BEFORE, std::vector<TextureObject> &NOW) {
  NOW.clear();
  NOW.reserve(A.TEXTURES.size());
  static std::unordered_map<uint64_t, std::vector<int>> INDEX;
  static std::unordered_map<uint64_t, int> COUNTS;
  INDEX.clear();
  COUNTS.clear();
  for (size_t i = 0; i < PREVIOUS_TEXTURES.size(); ++i) INDEX[PREVIOUS_TEXTURES[i].KEY].push_back(int(i));
  for (TexturePatch &T : A.TEXTURES) {
    const int EVENT = A.PASSES[T.PASS].EVENT;
    if (EVENT >= 0) T.KEY = mix(T.KEY, uint64_t(reinterpret_cast<uintptr_t>(EVENTS[size_t(EVENT)].ID)));
    ++COUNTS[T.KEY];
  }
  for (TexturePatch &T : A.TEXTURES) {
    const Patch *MATE = T.MATE >= 0 ? &A.PATCHES[size_t(T.MATE)] : nullptr;
    TextureObject O{T.KEY, {}, MATE != nullptr ? MATE->OBJECT : -1, {}, false};
    for (int i = 0; i < T.WORDS; ++i) O.M[size_t(i)] = rdf(LIST + T.OFFSET + i * 4);
    NOW.push_back(O);
    const auto FOUND = INDEX.find(T.KEY);
    if (camera_only() || A.PASSES[T.PASS].EVENT < 0 || EVENTS_BEFORE[T.PASS] < 0 || FOUND == INDEX.end()) continue;
    int PARTNER = -1;
    if (MATE != nullptr && MATE->BEFORE >= 0) {
      for (const int J : FOUND->second) {
        if (PREVIOUS_TEXTURES[size_t(J)].TAKEN || PREVIOUS_TEXTURES[size_t(J)].OBJECT != MATE->BEFORE) continue;
        PARTNER = J;
        break;
      }
    } else if (FOUND->second.size() == 1 && COUNTS[T.KEY] == 1) {
      PARTNER = FOUND->second[0];
    }
    if (PARTNER < 0) continue;
    TextureObject &BEFORE = PREVIOUS_TEXTURES[size_t(PARTNER)];
    BEFORE.TAKEN = true;
    ++STATS.TEXTURES_PAIRED;
    if (std::memcmp(BEFORE.M.data(), O.M.data(), sizeof(O.M)) == 0) continue;
    if (!texture_step(T, BEFORE, O, NOW.back().STEP, T.SHIFT)) {
      ++STATS.TEXTURES_SNAPPED;
      continue;
    }
    T.BEFORE = PARTNER;
    ++STATS.TEXTURES_MOVED;
  }
}

// the channels of a colour load: four bytes, or two signed fields of eleven bits
int color_channels(uint8_t REGISTER, uint32_t VALUE, int *OUT) {
  if (REGISTER < 4) {
    for (int i = 0; i < 4; ++i) OUT[i] = int((VALUE >> (24 - i * 8)) & 0xFF);
    return 4;
  }
  for (int i = 0; i < 2; ++i) OUT[i] = int(((VALUE >> (i * 12)) & 0x7FF) ^ 0x400) - 0x400;
  return 2;
}

// a colour belongs to the thing it is put on, like a texture matrix. it only fades when it is put on the same draws as in the last tick,
// because the game leaves out a load that repeats the last one
void pair_colors(Analysis &A, std::vector<ColorObject> &NOW) {
  NOW.clear();
  NOW.reserve(A.COLORS.size());
  static std::unordered_map<uint64_t, std::vector<int>> INDEX;
  static std::unordered_map<uint64_t, int> COUNTS;
  INDEX.clear();
  COUNTS.clear();
  for (size_t i = 0; i < PREVIOUS_COLORS.size(); ++i) INDEX[PREVIOUS_COLORS[i].KEY].push_back(int(i));
  for (ColorLoad &C : A.COLORS) {
    const int EVENT = C.FLAT ? -1 : A.PASSES[C.PASS].EVENT;
    C.KEY = mix(C.KEY, C.FLAT ? A.FLAT_PASSES[C.PASS].PROJECTION : EVENT >= 0 ? uint64_t(reinterpret_cast<uintptr_t>(EVENTS[size_t(EVENT)].ID)) : 0);
    ++COUNTS[C.KEY];
  }
  for (ColorLoad &C : A.COLORS) {
    const Patch *MATE = C.MATE >= 0 && !A.PATCHES[size_t(C.MATE)].DROPPED ? &A.PATCHES[size_t(C.MATE)] : nullptr;
    // a tev register load carries its number in the top byte, as a colour load does not
    const uint32_t VALUE = rd32(LIST + C.OFFSET);
    ColorObject O{C.KEY, VALUE, MATE != nullptr ? MATE->OBJECT : -1, C.DRAWS, C.MIX, 0, false};
    const auto FOUND = INDEX.find(C.KEY);
    if (FOUND != INDEX.end() && C.DRAWS > 0) {
      int PARTNER = -1;
      if (MATE != nullptr && MATE->BEFORE >= 0) {
        for (const int J : FOUND->second) {
          if (PREVIOUS_COLORS[size_t(J)].TAKEN || PREVIOUS_COLORS[size_t(J)].OBJECT != MATE->BEFORE) continue;
          PARTNER = J;
          break;
        }
      } else if (MATE == nullptr && FOUND->second.size() == 1 && COUNTS[C.KEY] == 1) {
        PARTNER = FOUND->second[0];
      }
      if (PARTNER >= 0) {
        ColorObject &BEFORE = PREVIOUS_COLORS[size_t(PARTNER)];
        BEFORE.TAKEN = true;
        ++STATS.COLORS_PAIRED;
        if (BEFORE.VALUE != VALUE) {
          int FROM[4];
          int TO[4];
          const int CHANNELS = color_channels(C.REGISTER, BEFORE.VALUE, FROM);
          color_channels(C.REGISTER, VALUE, TO);
          int STEP = 0;
          for (int i = 0; i < CHANNELS; ++i) {
            if (std::abs(TO[i] - FROM[i]) > std::abs(STEP)) STEP = TO[i] - FROM[i];
          }
          O.TINT = int16_t(STEP);
          if (is_fade(STEP, BEFORE.TINT) && BEFORE.DRAWS == C.DRAWS && BEFORE.MIX == C.MIX) {
            C.BEFORE = PARTNER;
            ++STATS.COLORS_MOVED;
          } else {
            ++STATS.COLORS_SNAPPED;
          }
        }
      }
    }
    NOW.push_back(O);
  }
}

void apply_color(uint8_t *P, uint8_t REGISTER, uint32_t BEFORE, float S) {
  const uint32_t VALUE = rd32(P);
  int FROM[4];
  int TO[4];
  const int CHANNELS = color_channels(REGISTER, BEFORE, FROM);
  color_channels(REGISTER, VALUE, TO);
  for (int i = 0; i < CHANNELS; ++i) TO[i] = int(std::lround(float(FROM[i]) + float(TO[i] - FROM[i]) * S));
  if (REGISTER < 4) {
    wr32(P, uint32_t(TO[0]) << 24 | uint32_t(TO[1]) << 16 | uint32_t(TO[2]) << 8 | uint32_t(TO[3]));
  } else {
    wr32(P, (VALUE & ~0x7FF7FFu) | (uint32_t(TO[0]) & 0x7FF) | (uint32_t(TO[1]) & 0x7FF) << 12);
  }
}

// the matrix at step S of the way from the last tick, still seen by this tick's camera: V * lerp(before, now). the camera step comes after
void apply_object(uint8_t *P, uint8_t KIND, const float *V, const std::array<float, 12> &BEFORE, float S, bool SLIDES) {
  std::array<float, 12> W = to_world(P, KIND, V);
  const int COLUMNS = KIND == PATCH_POS ? 4 : 3;
  for (int I = SLIDES ? 3 : 0; I < 3 * COLUMNS; I += SLIDES ? 4 : 1) W[I] = BEFORE[I] + (W[I] - BEFORE[I]) * S;
  for (int R = 0; R < 3; ++R) {
    for (int C = 0; C < COLUMNS; ++C) {
      float SUM = C == 3 ? V[R * 4 + 3] : 0.0f;
      for (int K = 0; K < 3; ++K) SUM += V[R * 4 + K] * W[K * COLUMNS + C];
      wrf(P + (R * COLUMNS + C) * 4, SUM);
    }
  }
}

void apply_texture(uint8_t *P, const TexturePatch &T, const TextureObject &BEFORE, float S) {
  for (int i = 0; i < T.WORDS; ++i) {
    const float FROM = BEFORE.M[size_t(i)] + (i == 3 || i == 7 ? T.SHIFT[i / 4] : 0.0f);
    const float TO = rdf(P + i * 4);
    wrf(P + i * 4, FROM + (TO - FROM) * S);
  }
}

// the six values GXSetProjection writes for a perspective matrix, in the order it writes them
void projection_values(const float *M, float *OUT) {
  OUT[0] = M[0];
  OUT[1] = M[2];
  OUT[2] = M[5];
  OUT[3] = M[6];
  OUT[4] = M[10];
  OUT[5] = M[11];
}

// frames --------------------------------------------------------------------------------------------------------------

void stamp_present() {
  const uint64_t NOW = SDL_GetTicksNS();
  if (LAST_PRESENT_NS != 0) {
    const uint64_t US = (NOW - LAST_PRESENT_NS) / 1000;
    if (US <= INTERVAL_CAP_US) {
      STATS.INTERVAL_SUM_US += US;
      STATS.INTERVAL_SQ_SUM_US += US * US;
      STATS.INTERVAL_MAX_US = std::max<unsigned int>(STATS.INTERVAL_MAX_US, static_cast<unsigned int>(US));
      ++STATS.INTERVAL_COUNT;
    }
  }
  LAST_PRESENT_NS = NOW;
  ++STATS.PRESENTS;
}

// a buffer of at least ROOM bytes. what it held is lost
void make_room(uint8_t *&BUFFER, uint32_t &HAS, uint32_t ROOM) {
  if (HAS >= ROOM) return;
  std::free(BUFFER);
  BUFFER = static_cast<uint8_t *>(std::malloc(ROOM));
  HAS = ROOM;
  if (BUFFER == nullptr) {
    std::fputs("fepor: frame interpolation could not allocate its list buffers\n", stderr);
    std::abort();
  }
}

void drop_lists() {
  for (uint8_t **BUFFER : {&LIST, &OLD_LIST, &COPY}) {
    std::free(*BUFFER);
    *BUFFER = nullptr;
  }
  LIST_ROOM = OLD_ROOM = COPY_ROOM = 0;
  // both point into the last list
  PREVIOUS_FLAT.clear();
  PREVIOUS_ITEMS.clear();
}

// true when the list that was just recorded had room for all of it
bool list_whole(uint32_t LEN) {
  if (LEN >= LIST_ROOM / 2) LIST_WANTED = std::min(LIST_ROOM * 2, LIST_MOST);
  return LEN < LIST_ROOM - LIST_SPARE;
}

void submit_list(const uint8_t *LIST_DATA, uint32_t LEN) { GXCallDisplayList(LIST_DATA, LEN); }

// a list that is played again has to start as it did the first time: with the registers the game's last list left, not with those its own end
// left, which may also hold colours between two ticks
void submit_kept_state(const Analysis &A) {
  alignas(32) uint8_t BYTES[STATE_REGISTERS * 9 + 31];
  uint32_t SIZE = 0;
  for (size_t i = 0; i < STATE_REGISTERS; ++i) {
    if (!A.LATE[i]) continue;
    if (i >= STATE_XF) {
      BYTES[SIZE] = GX_LOAD_XF_REG;
      wr32(BYTES + SIZE + 1, uint32_t(0x1000 + i - STATE_XF));
      SIZE += 5;
    } else if (i >= STATE_CP) {
      BYTES[SIZE] = GX_LOAD_CP_REG;
      BYTES[SIZE + 1] = uint8_t(i - STATE_CP);
      SIZE += 2;
    } else {
      BYTES[SIZE++] = GX_LOAD_BP_REG;
    }
    wr32(BYTES + SIZE, KEPT.VALUES[i]);
    SIZE += 4;
  }
  if (SIZE > 0) submit_list(BYTES, SIZE);
}

// ends the recording. a list without room for the whole frame is not played
uint32_t end_list(bool &WHOLE) {
  RECORDING = false;
  fepor_interp_naming = 0;
  const uint32_t LEN = fepor_gx_record_end();
  WHOLE = list_whole(LEN);
  if (!WHOLE) fepor_gx_record_drop();
  return LEN;
}

// the tick's camera step for one pass at step S of the way from the last tick, or false when the pass keeps its matrices
bool pass_matrix(const Analysis &A, const std::vector<int> &BEFORE, size_t PASS_INDEX, float S, float *D) {
  const Pass &PASS = A.PASSES[PASS_INDEX];
  if (PASS.EVENT < 0 || BEFORE[PASS_INDEX] < 0) return false;
  return step_matrix(PREVIOUS_EVENTS[size_t(BEFORE[PASS_INDEX])], EVENTS[size_t(PASS.EVENT)], S, D);
}

void patch_copy(uint32_t LEN, const Analysis &A, const std::vector<int> &BEFORE, float S, bool MOVE) {
  make_room(COPY, COPY_ROOM, LEN);
  std::memcpy(COPY, LIST, LEN);
  if (!MOVE) return;
  std::vector<std::array<float, 12>> STEPS(A.PASSES.size());
  std::vector<char> HAS(A.PASSES.size(), 0);
  for (size_t P = 0; P < A.PASSES.size(); ++P) {
    HAS[P] = pass_matrix(A, BEFORE, P, S, STEPS[P].data());
    if (!HAS[P]) continue;
    // the projection moves with the camera too (zoom), the six values of the load
    const Camera &CUR = EVENTS[size_t(A.PASSES[P].EVENT)];
    const Camera &PREV = PREVIOUS_EVENTS[size_t(BEFORE[P])];
    float WAS[6];
    float NOW[6];
    projection_values(PREV.PROJ, WAS);
    projection_values(CUR.PROJ, NOW);
    for (int I = 0; I < 6; ++I) wrf(COPY + A.PASSES[P].OFFSET + I * 4, WAS[I] + (NOW[I] - WAS[I]) * S);
  }
  // a test step past the tick belongs to the camera and the objects, a picture or a window has no place there
  const float WITHIN = std::min(S, 1.0f);
  for (const TexturePatch &T : A.TEXTURES) {
    if (HAS[T.PASS] && T.BEFORE >= 0) apply_texture(COPY + T.OFFSET, T, PREVIOUS_TEXTURES[size_t(T.BEFORE)], WITHIN);
  }
  if (FLAT_MOVES) {
    for (const FlatElement &E : FLAT.ELEMENTS) {
      if (E.MOVES || E.TINTS || E.SCROLLS) flat_apply(COPY, FLAT, LIST, PREVIOUS_FLAT, OLD_LIST, E, WITHIN);
    }
  }
  for (ItemGroup &G : ITEMS.GROUPS) G.MOVES = G.DRAWN > 0 && (G.FLAT ? FLAT_MOVES : HAS[size_t(G.PASS)] != 0);
  item_apply(COPY, ITEMS, LIST, PREVIOUS_ITEMS, OLD_LIST, WITHIN);
  for (const ColorLoad &C : A.COLORS) {
    if (C.BEFORE < 0 || !(C.FLAT ? FLAT_MOVES : HAS[C.PASS] != 0)) continue;
    apply_color(COPY + C.OFFSET, C.REGISTER, PREVIOUS_COLORS[size_t(C.BEFORE)].VALUE, WITHIN);
  }
  for (const Patch &ENTRY : A.PATCHES) {
    if (ENTRY.FLAT) {
      if (FLAT_MOVES && ENTRY.BEFORE >= 0) {
        apply_object(COPY + ENTRY.OFFSET, ENTRY.KIND, NO_VIEW, PREVIOUS_OBJECTS[size_t(ENTRY.BEFORE)].WORLD, WITHIN, ENTRY.SLIDES);
      }
      continue;
    }
    if (!HAS[ENTRY.PASS]) continue;
    if (ENTRY.BEFORE >= 0) {
      const Camera &CAM = EVENTS[size_t(A.PASSES[ENTRY.PASS].EVENT)];
      apply_object(COPY + ENTRY.OFFSET, ENTRY.KIND, CAM.VIEW, PREVIOUS_OBJECTS[size_t(ENTRY.BEFORE)].WORLD, S, ENTRY.SLIDES);
    }
    if (ENTRY.KIND == PATCH_POS) {
      apply_pos(COPY + ENTRY.OFFSET, STEPS[ENTRY.PASS].data());
      ++STATS.PATCHED_POS;
    } else {
      apply_nrm(COPY + ENTRY.OFFSET, STEPS[ENTRY.PASS].data());
      ++STATS.PATCHED_NRM;
    }
  }
}

void build_copy(uint32_t LEN, const Analysis &A, const std::vector<int> &BEFORE, float S, bool MOVE) {
  const uint64_t START = SDL_GetTicksNS();
  patch_copy(LEN, A, BEFORE, S, MOVE);
  STATS.PATCH_NS += SDL_GetTicksNS() - START;
  ++STATS.PATCH_COUNT;
}

// a frame that waited for a shader or a load says nothing about the next one, so a sample counts as one tick at most
void average_cost(uint64_t &COST, uint64_t SAMPLE) { COST = (COST * 7 + std::min<uint64_t>(SAMPLE, 1000000000ull / tick_hz())) / 8; }

// a tick without extra frames measures nothing. the averages come down slowly, so the extra frames are tried again
void forget_cost() {
  COST_OPEN_NS -= COST_OPEN_NS / 32;
  COST_WORK_NS -= COST_WORK_NS / 32;
}

// FEPOR_TEST_INTERP_UNNAMED=1 leaves out the named draws, colours and scrolling pictures, to compare the cost and the picture
bool unnamed_only() {
  static const bool ON = env_flag("FEPOR_TEST_INTERP_UNNAMED");
  return ON;
}

int names_draws() { return !camera_only() && !unnamed_only() && !fepor_interp_nopatch(); }

// frames this tick can present: the asked for number, cut to what fits in the tick's time left. a ticked clock has no real time to fit in
uint32_t affordable_frames(uint32_t FACTOR, uint64_t TICK_NS, uint64_t WORKED_NS) {
  if (fepor_speed_enabled()) return FACTOR;
  FACTOR = std::min(FACTOR, FRAME_LIMIT);
  const int64_t BUDGET = int64_t(BUDGET_FRACTION * float(TICK_NS)) - int64_t(WORKED_NS);
  if (BUDGET <= 0) return 1;
  // the first extra frame is the one the game opened, so n frames open n - 1. the real frame's end and the next tick's open come after them
  const int64_t PER_FRAME = int64_t(COST_OPEN_NS + COST_WORK_NS);
  const int64_t LEFT = BUDGET - int64_t(COST_OPEN_NS + COST_WORK_NS);
  const int64_t COUNT = LEFT < 0 ? 1 : LEFT / PER_FRAME + 1;
  return uint32_t(std::clamp<int64_t>(COUNT, 1, FACTOR));
}

void sleep_until(uint64_t TARGET_NS) {
  if (fepor_speed_enabled()) return;
  const uint64_t NOW = SDL_GetTicksNS();
  if (NOW >= TARGET_NS) return;
  fepor_window_sleep(TRUE);
  fepor_blocking_begin();
  FEPOR_PERF_PHASE(FEPOR_PERF_SLEEP);
  fepor_delay(TARGET_NS - NOW);
  FEPOR_PERF_PHASE(FEPOR_PERF_TURNS);
  fepor_blocking_end();
  fepor_window_sleep(FALSE);
  FEPOR_PERF_PHASE(FEPOR_PERF_HOST);
}

void remember_camera_events() {
  PREVIOUS_EVENTS = EVENTS;
  PREVIOUS_VALID = true;
}

} // namespace

extern "C" {

int fepor_interp_naming;

void fepor_interp_group(const void *OWNER, const void *SOURCE, unsigned int PART, float TIME, int OWN_MATRIX) {
  // the number of the group goes into the stream, so the walker knows where its draws start
  char TEXT[MARKER_LENGTH + 1];
  std::memcpy(TEXT, MARKER, sizeof(MARKER) - 1);
  uint32_t INDEX = uint32_t(ITEMS.GROUPS.size());
  for (uint32_t i = MARKER_LENGTH; i > sizeof(MARKER) - 1; --i, INDEX >>= 4) TEXT[i - 1] = char('A' + (INDEX & 15));
  TEXT[MARKER_LENGTH] = 0;
  GXInsertDebugMarker(TEXT);
  ItemGroup G{};
  G.OWNER = OWNER;
  G.SOURCE = SOURCE;
  G.PART = PART;
  G.TIME = TIME;
  G.OWN_MATRIX = OWN_MATRIX != 0;
  G.FIRST = uint32_t(ITEMS.MEMBERS.size());
  G.BEFORE = -1;
  G.OBJECT = -1;
  ITEMS.GROUPS.push_back(G);
}

void fepor_interp_member(unsigned long long ID, float AGE) {
  if (ITEMS.GROUPS.empty()) return;
  ItemMember M{};
  M.ID = ID;
  M.AGE = AGE;
  M.BEFORE = -1;
  M.OBJECT = -1;
  ITEMS.MEMBERS.push_back(M);
  ++ITEMS.GROUPS.back().MEMBERS;
}

void fepor_interp_trail(const void *OWNER, int SAMPLES, int SUBDIV, int HEAD, int COUNT, int CAPACITY) {
  fepor_interp_group(OWNER, nullptr, 0, 0.0f, 0);
  ItemGroup &G = ITEMS.GROUPS.back();
  G.TRAIL = true;
  G.SAMPLES = SAMPLES;
  G.SUBDIV = SUBDIV;
  G.HEAD = HEAD;
  G.COUNT = COUNT;
  G.CAPACITY = CAPACITY;
  fepor_interp_member(0, 0.0f);
  fepor_interp_member(1, 0.0f);
}

int fepor_interp_nopatch(void) {
  static const bool ON = env_flag("FEPOR_TEST_INTERP_NOPATCH");
  return ON;
}

// FEPOR_TEST_INTERP_SHOW=<thousandths>: the frame that ends a tick plays the extra frame's copy at that step instead of the game's own
// list, so a capture shows a step between two ticks. the game state is not touched. -1 when the switch is not set
int fepor_interp_show(void) {
  static const int STEP = [] {
    const char *VALUE = std::getenv("FEPOR_TEST_INTERP_SHOW");
    return VALUE != nullptr ? std::atoi(VALUE) : -1;
  }();
  return STEP;
}

void fepor_interp_frame_open(void) {
  // the game asks again for a frame it already holds open (the disc error loop, a tick that skips the present). the recording goes on
  if (RECORDING) return;
  EVENTS.clear();
  OPEN_NS = SDL_GetTicksNS();
  if (!usable_now()) {
    PREVIOUS_VALID = false;
    // nobody reads what this frame leaves in the registers
    KEPT.KNOWN.reset();
    if (factor() <= 1 && LIST_ROOM != 0) drop_lists();
    return;
  }
  make_room(LIST, LIST_ROOM, LIST_WANTED);
  seed_vertex_state();
  fepor_gx_record_begin(LIST, LIST_ROOM);
  RECORDING = true;
  ITEMS.clear();
  fepor_interp_naming = names_draws();
  ++STATS.FRAMES_RECORDED;
  STATS.FACTOR = factor();
  STATS.TARGET_HZ = target_hz();
}

int fepor_interp_recording(void) { return RECORDING; }

void fepor_interp_submit_now(void) {
  if (!RECORDING) return;
  bool WHOLE;
  const uint32_t LEN = end_list(WHOLE);
  PREVIOUS_VALID = false;
  KEPT.KNOWN.reset();
  if (LEN > 0 && WHOLE) submit_list(LIST, LEN);
}

void fepor_interp_game_dl_begin(void *LIST_PTR, unsigned int SIZE) {
  if (RECORDING) {
    // aurora keeps one list at a time. what was recorded so far goes to the picture as it is, the rest of the frame is live
    ++STATS.SKIP_GAME_LIST;
    fepor_interp_submit_now();
  }
  GXBeginDisplayList(LIST_PTR, SIZE);
}

void fepor_interp_camera(const void *ID, const float *VIEW, const float *POS, const float *AT, const float *UP, const float *PROJ) {
  if (!RECORDING) return;
  Camera C;
  C.ID = ID;
  std::memcpy(C.VIEW, VIEW, sizeof(C.VIEW));
  std::memcpy(C.POS, POS, sizeof(C.POS));
  std::memcpy(C.AT, AT, sizeof(C.AT));
  std::memcpy(C.UP, UP, sizeof(C.UP));
  std::memcpy(C.PROJ, PROJ, sizeof(C.PROJ));
  EVENTS.push_back(C);
}

int fepor_interp_before_present(void) {
  ++PRESENT_COUNT;
  if (!RECORDING) return 1;
  bool WHOLE;
  const uint32_t LEN = end_list(WHOLE);
  STATS.DL_MAX_BYTES = std::max<unsigned int>(STATS.DL_MAX_BYTES, LEN);
  if (!WHOLE) {
    ++STATS.SKIP_OVERFLOW;
    PREVIOUS_VALID = false;
    std::fprintf(stderr, "fepor: frame interpolation list of %u bytes is full, the frame is lost\n", LEN);
    return 1;
  }
  const uint32_t FACTOR = factor();
  FEPOR_PERF_PHASE(FEPOR_PERF_HOST);
  const uint64_t ANALYSIS_START = SDL_GetTicksNS();
  Analysis A;
  FLAT.clear();
  const bool WALKED = Walker(LIST, LEN, A, FLAT).walk();
  STATS.INDEXED_LOADS += A.INDEXED;
  // bind each perspective pass to the camera event that built its projection, and to the same camera's event in the last tick
  std::vector<int> BEFORE(A.PASSES.size(), -1);
  size_t EVENT_AT = 0;
  bool PRE_OK = WALKED && PREVIOUS_VALID && A.INDEXED == 0;
  if (WALKED) {
    for (Pass &PASS : A.PASSES) {
      float WANT[6];
      for (int I = 0; I < 6; ++I) WANT[I] = rdf(LIST + PASS.OFFSET + I * 4);
      for (size_t E = EVENT_AT; E < EVENTS.size(); ++E) {
        float HAVE[6];
        projection_values(EVENTS[E].PROJ, HAVE);
        if (std::memcmp(WANT, HAVE, sizeof(WANT)) == 0) {
          PASS.EVENT = int(E);
          EVENT_AT = E + 1;
          break;
        }
      }
    }
    for (size_t P = 0; P < A.PASSES.size(); ++P) {
      const int E = A.PASSES[P].EVENT;
      if (E < 0) continue;
      size_t ORDINAL = 0;
      for (int K = 0; K < E; ++K) ORDINAL += EVENTS[size_t(K)].ID == EVENTS[size_t(E)].ID;
      int LAST = -1;
      for (size_t K = 0; K < PREVIOUS_EVENTS.size(); ++K) {
        if (PREVIOUS_EVENTS[K].ID != EVENTS[size_t(E)].ID) continue;
        LAST = int(K);
        if (ORDINAL-- == 0) {
          BEFORE[P] = int(K);
          break;
        }
      }
      // extra CameraRestore passes appear mid-frame as units enter view, so reuse the last event for the same camera
      if (BEFORE[P] < 0) BEFORE[P] = LAST;
    }
  }
  std::vector<Object> OBJECTS;
  static std::vector<TextureObject> TEXTURES;
  static std::vector<ColorObject> COLORS;
  COLORS.clear();
  FlatCounts ELEMENTS{};
  ItemCounts NAMED{};
  // after a frame that wasn't recorded the last tick's names may stand for other things
  if (!PREVIOUS_VALID) {
    PREVIOUS_ITEMS.clear();
    PREVIOUS_COLORS.clear();
  }
  if (WALKED) {
    NAMED = item_pair(ITEMS, LIST, PREVIOUS_ITEMS, OLD_LIST);
    pair_objects(A, BEFORE, OBJECTS);
    if (NAMED.TRAILS > 0) trails_follow_blades(A, OBJECTS);
    pair_textures(A, BEFORE, TEXTURES);
    if (names_draws()) pair_colors(A, COLORS);
    if (!camera_only()) ELEMENTS = flat_pair(FLAT, LIST, PREVIOUS_FLAT, OLD_LIST, !unnamed_only());
  }
  STATS.ANALYSIS_NS += SDL_GetTicksNS() - ANALYSIS_START;
  ++STATS.ANALYSIS_COUNT;
  STATS.PASSES += unsigned(A.PASSES.size());
  size_t USABLE = 0;
  // a cut takes the 2d layer with it
  bool CUT = false;
  for (size_t P = 0; P < A.PASSES.size(); ++P) {
    float D[12];
    if (A.PASSES[P].EVENT >= 0 && BEFORE[P] >= 0 && step_matrix(PREVIOUS_EVENTS[size_t(BEFORE[P])], EVENTS[size_t(A.PASSES[P].EVENT)], 0.5f, D)) {
      ++USABLE;
    } else if (A.PASSES[P].EVENT >= 0) {
      CUT = true;
      if (BEFORE[P] >= 0) ++STATS.PASSES_SNAPPED;
    }
  }
  const bool MODELS = std::any_of(A.PATCHES.begin(), A.PATCHES.end(), [](const Patch &P) { return P.FLAT && P.BEFORE >= 0; });
  FLAT_MOVES = PRE_OK && !CUT && !camera_only();
  STATS.FLAT_PAIRED += ELEMENTS.PAIRED;
  STATS.FLAT_MOVED += ELEMENTS.MOVED;
  STATS.FLAT_SNAPPED += ELEMENTS.SNAPPED;
  STATS.FLAT_FADES += ELEMENTS.FADES;
  STATS.FLAT_FADES_SNAPPED += ELEMENTS.FADES_SNAPPED;
  STATS.FLAT_SCROLLS += ELEMENTS.SCROLLS;
  STATS.ITEMS_PAIRED += NAMED.PAIRED;
  STATS.ITEMS_MOVED += NAMED.MOVED;
  STATS.ITEMS_NEW += NAMED.NEW;
  STATS.TRAILS += NAMED.TRAILS;
  const bool FADES = std::any_of(A.COLORS.begin(), A.COLORS.end(), [](const ColorLoad &C) { return C.FLAT && C.BEFORE >= 0; });
  if (FLAT_MOVES && (MODELS || FADES || ELEMENTS.MOVED + ELEMENTS.FADES + ELEMENTS.SCROLLS + NAMED.MOVED > 0)) {
    FLAT_HOLD = FLAT_HOLD_TICKS;
  } else if (FLAT_HOLD > 0) {
    --FLAT_HOLD;
  }
  // a menu has no camera, it gets extra frames while something on it moves
  const bool MENU = A.PASSES.empty() && FLAT_HOLD > 0;
  bool EXTRA = FACTOR > 1 && PRE_OK && (USABLE > 0 || MENU);
  if (EXTRA && (A.LATE & ~KEPT.KNOWN).any()) {
    // the list can't be played twice, it draws with a register whose value from before nobody saw. from the next tick on it is known
    ++STATS.SKIP_STATE;
    EXTRA = false;
  }
  if (EXTRA && MENU) ++STATS.FLAT_TICKS;
  if (!WALKED) {
    ++STATS.SKIP_PARSE;
  } else if (A.PASSES.empty()) {
    if (!EXTRA) ++STATS.SKIP_NO_PASS;
  } else if (!PREVIOUS_VALID || A.INDEXED != 0) {
    ++STATS.SKIP_NO_PREV;
  } else if (USABLE == 0) {
    ++STATS.SKIP_MISMATCH;
  }
  const uint64_t TICK_NS = 1000000000ull / tick_hz();
  const uint64_t WORKED_NS = SDL_GetTicksNS() - OPEN_NS;
  const uint32_t FRAMES = EXTRA ? affordable_frames(FACTOR, TICK_NS, WORKED_NS) : 1;
  EXTRA_THIS_TICK = false;
  if (EXTRA && FRAMES < 2) {
    ++STATS.SKIP_LATE;
    forget_cost();
    EXTRA = false;
  }
  EXTRA_THIS_TICK = EXTRA;
  if (EXTRA) {
    ++STATS.EXTRA_TICKS;
    STATS.FRAMES_PLANNED += FRAMES;
  }
  const bool MOVE = !fepor_interp_nopatch();
  const uint64_t FIRST_NS = SDL_GetTicksNS();
  // a test that shows one step presents no extra frames, so every capture is the frame at that step
  const bool SHOWING = fepor_interp_show() >= 0;
  if (EXTRA && !SHOWING) {
    for (uint32_t J = 1; J < FRAMES; ++J) {
      // the first extra frame uses the frame the game opened, the others open their own. each is presented a step after the last
      if (J > 1) {
        const uint64_t OPEN_START = SDL_GetTicksNS();
        if (!fepor_interp_open_frame()) return 0;
        average_cost(COST_OPEN_NS, SDL_GetTicksNS() - OPEN_START);
      }
      sleep_until(FIRST_NS + (TICK_NS * (J - 1)) / FRAMES);
      const uint64_t WORK_START = SDL_GetTicksNS();
      build_copy(LEN, A, BEFORE, float(J) / float(FRAMES), MOVE);
      if (J > 1) submit_kept_state(A);
      submit_list(COPY, LEN);
      fepor_options_ui_frame();
      fepor_blocking_begin();
      FEPOR_PERF_PHASE(FEPOR_PERF_END);
      aurora_end_frame();
      FEPOR_PERF_PHASE(FEPOR_PERF_TURNS);
      fepor_blocking_end();
      FEPOR_PERF_PHASE(FEPOR_PERF_HOST);
      average_cost(COST_WORK_NS, SDL_GetTicksNS() - WORK_START);
      stamp_present();
      ++STATS.FRAMES_EXTRA;
    }
    const uint64_t OPEN_START = SDL_GetTicksNS();
    if (!fepor_interp_open_frame()) return 0;
    average_cost(COST_OPEN_NS, SDL_GetTicksNS() - OPEN_START);
    sleep_until(FIRST_NS + (TICK_NS * (FRAMES - 1)) / FRAMES);
  }
  if (EXTRA && SHOWING) {
    build_copy(LEN, A, BEFORE, float(fepor_interp_show()) / 1000.0f, MOVE);
    submit_list(COPY, LEN);
  } else {
    if (EXTRA) submit_kept_state(A);
    submit_list(LIST, LEN);
  }
  for (size_t i = 0; i < STATE_REGISTERS; ++i) {
    if (A.LAST.KNOWN[i]) KEPT.VALUES[i] = A.LAST.VALUES[i];
  }
  KEPT.KNOWN |= A.LAST.KNOWN;
  if (!WALKED) KEPT.KNOWN.reset();
  ++STATS.FRAMES_REAL;
  remember_camera_events();
  PREVIOUS_OBJECTS.swap(OBJECTS);
  PREVIOUS_TEXTURES.swap(TEXTURES);
  PREVIOUS_COLORS.swap(COLORS);
  std::swap(PREVIOUS_FLAT, FLAT);
  std::swap(PREVIOUS_ITEMS, ITEMS);
  std::swap(OLD_LIST, LIST);
  std::swap(OLD_ROOM, LIST_ROOM);
  return 1;
}

void fepor_interp_after_present(void) {
  stamp_present();
  // the real frames alone: their spacing is the tick, which the extra frames must not stretch
  const uint64_t NOW = SDL_GetTicksNS();
  if (LAST_REAL_NS != 0) {
    const uint64_t US = (NOW - LAST_REAL_NS) / 1000;
    if (US <= INTERVAL_CAP_US) {
      STATS.REAL_SUM_US += US;
      ++STATS.REAL_COUNT;
      if (EXTRA_THIS_TICK && !fepor_speed_enabled()) {
        const uint64_t TICK_US = 1000000ull / tick_hz();
        if (US > TICK_US + TICK_US / 25) {
          // one late tick (a load) is nothing, three close together mean the frames do not fit
          SLIP_SCORE += 20;
          INTIME_TICKS = 0;
          if (SLIP_SCORE >= 60) {
            FRAME_LIMIT = std::max<uint32_t>(2, FRAME_LIMIT - 1);
            SLIP_SCORE = 0;
          }
        } else {
          if (SLIP_SCORE > 0) --SLIP_SCORE;
          if (++INTIME_TICKS >= 300 && FRAME_LIMIT < MAX_FACTOR) {
            ++FRAME_LIMIT;
            INTIME_TICKS = 0;
          }
        }
      }
    }
  }
  LAST_REAL_NS = NOW;
}

void fepor_interp_abort(void) {
  if (!RECORDING) return;
  bool WHOLE;
  const uint32_t LEN = end_list(WHOLE);
  if (LEN > 0 && WHOLE) submit_list(LIST, LEN);
}

void fepor_interp_stats(FeporInterpStats *OUT) {
  *OUT = STATS;
}

void fepor_interp_interval_reset(void) {
  STATS.INTERVAL_SUM_US = 0;
  STATS.INTERVAL_SQ_SUM_US = 0;
  STATS.INTERVAL_MAX_US = 0;
  STATS.INTERVAL_COUNT = 0;
  STATS.REAL_SUM_US = 0;
  STATS.REAL_COUNT = 0;
  LAST_PRESENT_NS = 0;
  LAST_REAL_NS = 0;
}

} // extern "C"
