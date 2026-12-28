#include "game/port_texobj.h"

#include <dolphin/gx/GXExtra.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <set>
#include <tuple>
#include <vector>

namespace {
std::mutex MUTEX;

bool set_in(const char *NAME) {
  const char *VALUE = std::getenv(NAME);
  return VALUE && VALUE[0] == '1';
}

// FEPOR_TEST_TEXOBJ_KEEP=1 leaves the objects to aurora's 600 frames, FEPOR_TEST_TEXOBJ_NEW=1 makes a new one each time,
// FEPOR_TEST_TEXOBJ_VERIFY=1 looks at the pixels whenever an object is used again and prints those that changed, and
// FEPOR_TEST_COPYTEX_KEEP=1 leaves every copy of the picture in aurora
struct Switches {
  bool KEEP = set_in("FEPOR_TEST_TEXOBJ_KEEP");
  bool NEW = set_in("FEPOR_TEST_TEXOBJ_NEW") || KEEP;
  bool VERIFY = set_in("FEPOR_TEST_TEXOBJ_VERIFY");
  bool KEEP_COPIES = set_in("FEPOR_TEST_COPYTEX_KEEP");
};
const Switches &switches() {
  static const Switches S;
  return S;
}

std::uintptr_t address(const void *AT) { return reinterpret_cast<std::uintptr_t>(AT); }

std::uint64_t digest(const void *DATA, unsigned int SIZE) {
  const auto *AT = static_cast<const unsigned char *>(DATA);
  std::uint64_t SUM = SIZE;
  for (; SIZE >= 8; SIZE -= 8, AT += 8) {
    std::uint64_t WORD;
    std::memcpy(&WORD, AT, 8);
    SUM = (SUM ^ WORD) * 0x9E3779B97F4A7C15ull;
    SUM ^= SUM >> 29;
  }
  for (; SIZE > 0; SIZE--) SUM = (SUM ^ *AT++) * 0x9E3779B97F4A7C15ull;
  return SUM;
}

// the texture objects and palettes of this frame, first by the address of their data. the copies hold aurora's id, the game's own objects
// are mostly on the stack. aurora keeps one picture for an id, so what the picture is made from is all in the name: with mip levels that is
// only known once the levels are set
using Shape = std::tuple<std::uintptr_t, u16, u16, u32, u32, u32, u32>;
using MipShape = std::tuple<Shape, u32, u32, f32, f32, f32, u32, u32, u32>;
template <typename Object> struct Made {
  Object OBJ;
  std::uint64_t DIGEST = 0;
};
std::map<Shape, Made<GXTexObj>> TEXTURES;
std::map<MipShape, Made<GXTexObj>> MIPPED;
std::map<Shape, Made<GXTlutObj>> PALETTES;
// made in this frame and never used again: those without a place above, and those for memory the game has freed since
std::vector<GXTexObj> LEFT;
FeporTexObjStats STATS;

void asked(unsigned int BYTES) {
  STATS.ASKED++;
  STATS.ASKED_BYTES += BYTES;
}

template <typename Key, typename Object, typename Init>
void same_or_new(std::map<Key, Made<Object>> &POOL, const Key &KEY, Object *OBJ, const void *DATA, unsigned int BYTES, Init INIT) {
  const auto FOUND = POOL.find(KEY);
  if (FOUND != POOL.end()) {
    STATS.SAME++;
    STATS.SAME_BYTES += BYTES;
    if (switches().VERIFY && digest(DATA, BYTES) != FOUND->second.DIGEST) {
      STATS.CHANGED++;
      std::printf("fepor: texture data at %p changed within a frame, %u bytes\n", DATA, BYTES);
      FOUND->second.DIGEST = digest(DATA, BYTES);
    }
    *OBJ = FOUND->second.OBJ;
    return;
  }
  INIT();
  Made<Object> &MADE = POOL[KEY];
  MADE.OBJ = *OBJ;
  if (switches().VERIFY) MADE.DIGEST = digest(DATA, BYTES);
}

void forget(std::uintptr_t LOW, unsigned int SIZE) {
  const Shape FROM{LOW, 0, 0, 0, 0, 0, 0}, TO{LOW + SIZE, 0, 0, 0, 0, 0, 0};
  for (auto IT = TEXTURES.lower_bound(FROM); IT != TEXTURES.end() && IT->first < TO; IT = TEXTURES.erase(IT)) LEFT.push_back(IT->second.OBJ);
  for (auto IT = MIPPED.lower_bound(MipShape{FROM, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0}); IT != MIPPED.end() && std::get<0>(IT->first) < TO; IT = MIPPED.erase(IT)) {
    LEFT.push_back(IT->second.OBJ);
  }
  PALETTES.erase(PALETTES.lower_bound(FROM), PALETTES.lower_bound(TO));
}

// the buffers of the game that aurora holds a copy of the picture for. the heap may hand out a freed one again
enum class Buffer { Used, Freed, Taken };
std::map<std::uintptr_t, Buffer> COPIES;
bool ANY_FREED;
// dropped, and nothing should draw from there until the heap hands the memory out again
std::set<std::uintptr_t> GONE;
FeporCopyTexStats COPY_STATS;

void look_for_copy(std::uintptr_t AT) {
  const auto FOUND = COPIES.find(AT);
  if (FOUND != COPIES.end() && FOUND->second == Buffer::Taken) COPY_STATS.STALE++;
  if (GONE.count(AT) || (switches().KEEP_COPIES && FOUND != COPIES.end() && FOUND->second == Buffer::Freed)) COPY_STATS.LATE++;
}

void drop_copies() {
  if (!ANY_FREED || switches().KEEP_COPIES) return;
  ANY_FREED = false;
  for (auto IT = COPIES.begin(); IT != COPIES.end();) {
    if (IT->second == Buffer::Used) {
      ++IT;
      continue;
    }
    GXDestroyCopyTex(reinterpret_cast<void *>(IT->first));
    COPY_STATS.DROPPED++;
    if (IT->second == Buffer::Freed) GONE.insert(IT->first);
    IT = COPIES.erase(IT);
  }
}
} // namespace

extern "C" {
void fepor_init_texobj(GXTexObj *OBJ, const void *DATA, u16 W, u16 H, GXTexFmt FORMAT, GXTexWrapMode WRAP_S, GXTexWrapMode WRAP_T,
                       GXBool MIPMAP) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  look_for_copy(address(DATA));
  const unsigned int BYTES = GXGetTexBufferSize(W, H, FORMAT, GX_FALSE, 0);
  asked(BYTES);
  const auto INIT = [&] { GXInitTexObj(OBJ, DATA, W, H, FORMAT, WRAP_S, WRAP_T, MIPMAP); };
  if (switches().NEW || MIPMAP) {
    INIT();
    LEFT.push_back(*OBJ);
    return;
  }
  same_or_new(TEXTURES, Shape{address(DATA), W, H, u32(FORMAT), u32(WRAP_S), u32(WRAP_T), 0u}, OBJ, DATA, BYTES, INIT);
}

void fepor_init_texobj_ci(GXTexObj *OBJ, const void *DATA, u16 W, u16 H, GXCITexFmt FORMAT, GXTexWrapMode WRAP_S,
                          GXTexWrapMode WRAP_T, GXBool MIPMAP, u32 TLUT) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  look_for_copy(address(DATA));
  const unsigned int BYTES = GXGetTexBufferSize(W, H, FORMAT, GX_FALSE, 0);
  asked(BYTES);
  const auto INIT = [&] { GXInitTexObjCI(OBJ, DATA, W, H, FORMAT, WRAP_S, WRAP_T, MIPMAP, TLUT); };
  if (switches().NEW || MIPMAP) {
    INIT();
    LEFT.push_back(*OBJ);
    return;
  }
  same_or_new(TEXTURES, Shape{address(DATA), W, H, u32(FORMAT), u32(WRAP_S), u32(WRAP_T), 1 + TLUT}, OBJ, DATA, BYTES, INIT);
}

void fepor_init_texobj_lod(GXTexObj *OBJ, GXTexFilter MIN, GXTexFilter MAG, f32 LEAST, f32 MOST, f32 SHIFT, GXBool CLAMP, GXBool EDGE,
                           GXAnisotropy ANISO) {
  const auto LEVELS = [&](GXTexObj *TO) { GXInitTexObjLOD(TO, MIN, MAG, LEAST, MOST, SHIFT, CLAMP, EDGE, ANISO); };
  if (switches().NEW || !GXGetTexObjMipMap(OBJ)) {
    LEVELS(OBJ);
    return;
  }
  std::lock_guard<std::mutex> LOCK(MUTEX);
  const void *DATA = GXGetTexObjData(OBJ);
  const u16 W = GXGetTexObjWidth(OBJ), H = GXGetTexObjHeight(OBJ);
  const u32 FORMAT = GXGetTexObjFmt(OBJ), TLUT = GXGetTexObjTlut(OBJ);
  const GXTexWrapMode WRAP_S = GXGetTexObjWrapS(OBJ), WRAP_T = GXGetTexObjWrapT(OBJ);
  const bool COLOURS = FORMAT == GX_TF_C4 || FORMAT == GX_TF_C8 || FORMAT == GX_TF_C14X2;
  const MipShape KEY{Shape{address(DATA), W, H, FORMAT, u32(WRAP_S), u32(WRAP_T), COLOURS ? 1 + TLUT : 0u}, u32(MIN), u32(MAG), LEAST, MOST, SHIFT,
                     u32(CLAMP), u32(EDGE), u32(ANISO)};
  same_or_new(MIPPED, KEY, OBJ, DATA, GXGetTexBufferSize(W, H, FORMAT, GX_TRUE, static_cast<u8>(MOST) + 1), [&] {
    // an id of its own, the object may have been through here with other levels
    if (COLOURS) GXInitTexObjCI(OBJ, DATA, W, H, static_cast<GXCITexFmt>(FORMAT), WRAP_S, WRAP_T, GX_TRUE, TLUT);
    else GXInitTexObj(OBJ, DATA, W, H, static_cast<GXTexFmt>(FORMAT), WRAP_S, WRAP_T, GX_TRUE);
    LEVELS(OBJ);
  });
}

void fepor_init_tlutobj(GXTlutObj *OBJ, const void *DATA, GXTlutFmt FORMAT, u16 ENTRIES) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  const auto INIT = [&] { GXInitTlutObj(OBJ, DATA, FORMAT, ENTRIES); };
  if (switches().NEW) INIT();
  else same_or_new(PALETTES, Shape{address(DATA), ENTRIES, 0, u32(FORMAT), 0, 0, 0}, OBJ, DATA, ENTRIES * 2u, INIT);
}

// an object the game keeps and draws again later loses nothing but time: aurora resolves an id it no longer knows from the
// object's data once more and keeps it from then on, because it is dropped only after the frame that made it
void fepor_texobj_frame(void) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  drop_copies();
  if (!switches().KEEP) {
    for (auto &ENTRY : TEXTURES) GXDestroyTexObj(&ENTRY.second.OBJ);
    for (auto &ENTRY : MIPPED) GXDestroyTexObj(&ENTRY.second.OBJ);
    for (GXTexObj &OBJ : LEFT) GXDestroyTexObj(&OBJ);
  }
  TEXTURES.clear();
  MIPPED.clear();
  LEFT.clear();
  // a palette goes with the last texture that used it. told to, aurora would look at every binding again
  PALETTES.clear();
}

void fepor_texobj_stats(FeporTexObjStats *OUT) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  *OUT = STATS;
}

void fepor_copy_tex(void *DEST, GXBool CLEAR) {
  {
    std::lock_guard<std::mutex> LOCK(MUTEX);
    COPIES[address(DEST)] = Buffer::Used;
    GONE.erase(address(DEST));
    if (COPIES.size() > COPY_STATS.MOST) COPY_STATS.MOST = static_cast<unsigned int>(COPIES.size());
  }
  GXCopyTex(DEST, CLEAR);
}

void fepor_texture_memory_freed(const void *BEGIN, unsigned int SIZE) {
  const std::uintptr_t LOW = address(BEGIN);
  std::lock_guard<std::mutex> LOCK(MUTEX);
  forget(LOW, SIZE);
  for (auto IT = COPIES.lower_bound(LOW); IT != COPIES.end() && IT->first < LOW + SIZE; ++IT) {
    IT->second = Buffer::Freed;
    ANY_FREED = true;
  }
}

void fepor_texture_memory_taken(const void *BEGIN, unsigned int SIZE) {
  const std::uintptr_t LOW = address(BEGIN);
  std::lock_guard<std::mutex> LOCK(MUTEX);
  GONE.erase(GONE.lower_bound(LOW), GONE.lower_bound(LOW + SIZE));
  if (!ANY_FREED) return;
  for (auto IT = COPIES.lower_bound(LOW); IT != COPIES.end() && IT->first < LOW + SIZE; ++IT) {
    if (IT->second == Buffer::Freed) IT->second = Buffer::Taken;
  }
}

void fepor_copy_tex_stats(FeporCopyTexStats *OUT) {
  std::lock_guard<std::mutex> LOCK(MUTEX);
  *OUT = COPY_STATS;
  OUT->KEPT = static_cast<unsigned int>(COPIES.size());
}
}
