// aurora writes the state of every draw it sees to cache/pipeline_cache.db and makes a shader for each row at the next start. it ends the
// program on a state it can't write a shader for, so one such row (a bug in a draw, or a damaged file) would end every start from then
// on. the lists are read before aurora does that and such rows are taken out. the rule is the one of lib/gx/shader.cpp: every FATAL and
// every out of range value there. a shader that is only missing is made when it is needed
#include "lib/gfx/hash.hpp"
#include "lib/gx/pipeline.hpp"
#include "lib/gx/shader_info.hpp"

#include "game/port_shader_list.h"

#include <sqlite3.h>

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <system_error>
#include <type_traits>
#include <vector>

namespace {
using namespace aurora::gx;

constexpr int SCHEMA = 1;
constexpr const char *PLAYER_LIST = "pipeline_cache.db";
constexpr const char *SHIPPED_LIST = "initial_pipeline_cache.db";

template <typename T>
bool within(T VALUE, uint32_t LAST) {
  return static_cast<uint32_t>(VALUE) <= LAST;
}

bool within_or_none(uint32_t VALUE, uint32_t LAST, uint32_t NONE) { return VALUE <= LAST || VALUE == NONE; }

bool op_valid(const TevOp &OP) {
  return (within(OP.op, GX_TEV_SUB) || (OP.op >= GX_TEV_COMP_R8_GT && OP.op <= GX_TEV_COMP_RGB8_EQ)) && within(OP.bias, GX_TB_SUBHALF) &&
    within(OP.scale, GX_CS_DIVIDE_2) && within(OP.outReg, GX_TEVREG2);
}

bool stage_valid(const TevStage &S) {
  bool SAMPLES = false;
  for (const GXTevColorArg ARG : {S.colorPass.a, S.colorPass.b, S.colorPass.c, S.colorPass.d}) {
    if (!within(ARG, GX_CC_ZERO)) return false;
    SAMPLES |= ARG == GX_CC_TEXC || ARG == GX_CC_TEXA;
    if (ARG == GX_CC_KONST && !(within(S.kcSel, GX_TEV_KCSEL_1_8) || (S.kcSel >= GX_TEV_KCSEL_K0 && S.kcSel <= GX_TEV_KCSEL_K3_A))) return false;
  }
  for (const GXTevAlphaArg ARG : {S.alphaPass.a, S.alphaPass.b, S.alphaPass.c, S.alphaPass.d}) {
    if (!within(ARG, GX_CA_ZERO)) return false;
    SAMPLES |= ARG == GX_CA_TEXA;
    if (ARG == GX_CA_KONST && !(within(S.kaSel, GX_TEV_KASEL_1_8) || (S.kaSel >= GX_TEV_KASEL_K0_R && S.kaSel <= GX_TEV_KASEL_K3_A))) return false;
  }
  if (!op_valid(S.colorOp) || !op_valid(S.alphaOp)) return false;
  if (!within_or_none(S.texCoordId, GX_TEXCOORD7, GX_TEXCOORD_NULL) || !within_or_none(S.texMapId, GX_TEXMAP7, GX_TEXMAP_NULL)) return false;
  if (SAMPLES && S.texMapId != GX_TEXMAP_NULL && S.texCoordId == GX_TEXCOORD_NULL) return false;
  if (!within_or_none(S.channelId, GX_ALPHA_BUMPN, GX_COLOR_NULL)) return false;
  if (!within(S.tevSwapRas, GX_TEV_SWAP3) || !within(S.tevSwapTex, GX_TEV_SWAP3)) return false;
  const bool MATRIX = S.indTexMtxId <= GX_ITM_2 || (S.indTexMtxId >= GX_ITM_S0 && S.indTexMtxId <= GX_ITM_S2) ||
    (S.indTexMtxId >= GX_ITM_T0 && S.indTexMtxId <= GX_ITM_T2);
  return MATRIX && within(S.indTexStage, GX_INDTEXSTAGE3) && within(S.indTexFormat, GX_ITF_3) && within(S.indTexBiasSel, GX_ITB_STU) &&
    within(S.indTexAlphaSel, GX_ITBA_U) && within(S.indTexWrapS, GX_ITW_0) && within(S.indTexWrapT, GX_ITW_0);
}

bool attributes_valid(const ShaderConfig &C) {
  if (C.attrs[GX_VA_POS].attrType == GX_NONE) return false;
  for (int A = GX_VA_PNMTXIDX; A <= GX_VA_TEX7; ++A) {
    const AttrConfig &ATTR = C.attrs[size_t(A)];
    if (!within(ATTR.attrType, GX_INDEX16)) return false;
    if (ATTR.attrType == GX_NONE || A < GX_VA_POS) continue;
    const bool COLOR = A == GX_VA_CLR0 || A == GX_VA_CLR1;
    if (!within(ATTR.compType, COLOR ? uint32_t(GX_RGBA8) : uint32_t(GX_F32))) return false;
    if (A == GX_VA_POS && ATTR.cnt != 2 && ATTR.cnt != 3) return false;
    if (A == GX_VA_NRM && ATTR.cnt != 3 && ATTR.cnt != 9) return false;
    if (A >= GX_VA_TEX0 && ATTR.cnt != 1 && ATTR.cnt != 2) return false;
  }
  return true;
}

// whether the texture coordinates that the stages read are made, and from something the vertices have
bool coordinates_valid(const ShaderConfig &C, const ShaderInfo &INFO) {
  const AttrConfig &NORMAL = C.attrs[GX_VA_NRM];
  const bool TANGENTS = NORMAL.attrType != GX_NONE && NORMAL.cnt == 9;
  for (size_t i = 0; i < INFO.sampledTexCoords.size(); ++i) {
    if (!INFO.sampledTexCoords.test(i)) continue;
    const TcgConfig &T = C.tcgs[i];
    if (!within(T.type, GX_TG_SRTG)) return false;
    if (T.type >= GX_TG_BUMP0 && T.type <= GX_TG_BUMP7) {
      if (!TANGENTS || T.embossSrc >= i) return false;
      continue;
    }
    if (T.src >= GX_TG_TEX0 && T.src <= GX_TG_TEX7) {
      if (C.attrs[size_t(GX_VA_TEX0 + (T.src - GX_TG_TEX0))].attrType == GX_NONE) return false;
    } else if (T.src >= GX_TG_TEXCOORD0 && T.src <= GX_TG_TEXCOORD6) {
      const size_t FROM = size_t(T.src - GX_TG_TEXCOORD0);
      if (FROM >= i || !INFO.sampledTexCoords.test(FROM)) return false;
    } else if (T.src == GX_TG_BINRM || T.src == GX_TG_TANGENT) {
      if (!TANGENTS) return false;
    } else if (T.src != GX_TG_POS && T.src != GX_TG_NRM && T.src != GX_TG_COLOR0 && T.src != GX_TG_COLOR1) {
      return false;
    }
    if (!(within(T.mtx, GX_TEXMTX9) || T.mtx == GX_IDENTITY) || !(T.postMtx >= GX_PTTEXMTX0 && T.postMtx <= GX_PTIDENTITY)) return false;
  }
  return true;
}

bool fog_valid(uint8_t TYPE) {
  switch (TYPE) {
  case GX_FOG_NONE:
  case GX_FOG_PERSP_LIN:
  case GX_FOG_PERSP_EXP:
  case GX_FOG_PERSP_EXP2:
  case GX_FOG_PERSP_REVEXP:
  case GX_FOG_PERSP_REVEXP2:
  case GX_FOG_ORTHO_LIN:
  case GX_FOG_ORTHO_EXP:
  case GX_FOG_ORTHO_EXP2:
  case GX_FOG_ORTHO_REVEXP:
  case GX_FOG_ORTHO_REVEXP2: return true;
  default: return false;
  }
}

// whether aurora can make the shaders and the pipeline of a state
bool can_be_built(const PipelineConfig &P) {
  const ShaderConfig &C = P.shaderConfig;
  if (C.tevStageCount > MaxTevStages || C.numIndStages > MaxIndStages || !fog_valid(C.fogType)) return false;
  for (const TevSwap &SWAP : C.tevSwapTable) {
    if (!within(SWAP.red, GX_CH_ALPHA) || !within(SWAP.green, GX_CH_ALPHA) || !within(SWAP.blue, GX_CH_ALPHA) || !within(SWAP.alpha, GX_CH_ALPHA)) return false;
  }
  for (uint32_t i = 0; i < C.tevStageCount; ++i) {
    if (!stage_valid(C.tevStages[i])) return false;
  }
  for (uint32_t i = 0; i < C.numIndStages; ++i) {
    const IndStage &S = C.indStages[i];
    if (!within(S.texCoordId, GX_TEXCOORD7) || !within(S.texMapId, GX_TEXMAP7) || !within(S.scaleS, GX_ITS_256) || !within(S.scaleT, GX_ITS_256)) return false;
  }
  for (const ColorChannelConfig &CHANNEL : C.colorChannels) {
    if (!within(CHANNEL.matSrc, GX_SRC_VTX) || !within(CHANNEL.ambSrc, GX_SRC_VTX) || !within(CHANNEL.diffFn, GX_DF_CLAMP) || !within(CHANNEL.attnFn, GX_AF_NONE)) return false;
  }
  if (C.alphaCompare && (!within(C.alphaCompare.comp0, GX_ALWAYS) || !within(C.alphaCompare.comp1, GX_ALWAYS) || !within(C.alphaCompare.op, GX_AOP_XNOR))) return false;
  if (!within(P.depthFunc, GX_ALWAYS) || !within(P.cullMode, GX_CULL_BACK) || !within(P.blendMode, GX_BM_SUBTRACT)) return false;
  if (P.blendMode == GX_BM_BLEND && (!within(P.blendFacSrc, GX_BL_INVDSTALPHA) || !within(P.blendFacDst, GX_BL_INVDSTALPHA))) return false;
  if (P.blendMode == GX_BM_LOGIC && P.blendOp != GX_LO_CLEAR && P.blendOp != GX_LO_COPY && P.blendOp != GX_LO_NOOP) return false;
  return attributes_valid(C) && coordinates_valid(C, build_shader_info(C));
}

struct ListCheck {
  int ROWS = 0;
  std::vector<sqlite3_int64> BAD;
  bool READ = false;
};

// reads the rows aurora would take: its schema, its version, its size. it leaves out all others itself, so they stay
ListCheck read_list(sqlite3 *DB) {
  ListCheck CHECK;
  sqlite3_stmt *S = nullptr;
  bool KNOWN = false;
  if (sqlite3_prepare_v2(DB, "SELECT value FROM aurora_schema", -1, &S, nullptr) == SQLITE_OK) {
    while (sqlite3_step(S) == SQLITE_ROW) KNOWN |= sqlite3_column_int(S, 0) == SCHEMA;
  }
  sqlite3_finalize(S);
  S = nullptr;
  if (!KNOWN || sqlite3_prepare_v2(DB, "SELECT hash, config FROM pipeline_cache WHERE type = ? AND config_version = ?", -1, &S, nullptr) != SQLITE_OK) {
    sqlite3_finalize(S);
    return CHECK;
  }
  constexpr auto TYPE = aurora::gfx::ShaderType::GX;
  sqlite3_bind_int(S, 1, int(TYPE));
  sqlite3_bind_int(S, 2, int(GXPipelineConfigVersion));
  int RESULT;
  while ((RESULT = sqlite3_step(S)) == SQLITE_ROW) {
    ++CHECK.ROWS;
    const void *BLOB = sqlite3_column_blob(S, 1);
    if (BLOB == nullptr || sqlite3_column_bytes(S, 1) != int(sizeof(PipelineConfig))) continue;
    PipelineConfig P;
    std::memcpy(static_cast<void *>(&P), BLOB, sizeof(P));
    if (P.version != GXPipelineConfigVersion) continue;
    // the name of a row is the hash of its bytes, so a damaged one shows
    const sqlite3_int64 HASH = sqlite3_column_int64(S, 0);
    const bool WHOLE = sqlite3_int64(aurora::xxh3_hash(P, static_cast<aurora::HashType>(TYPE))) == HASH;
    if (!WHOLE || !can_be_built(P)) CHECK.BAD.push_back(HASH);
  }
  CHECK.READ = RESULT == SQLITE_DONE;
  sqlite3_finalize(S);
  return CHECK;
}

bool take_out(sqlite3 *DB, const std::vector<sqlite3_int64> &BAD) {
  sqlite3_stmt *S = nullptr;
  bool DONE = sqlite3_exec(DB, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr) == SQLITE_OK &&
    sqlite3_prepare_v2(DB, "DELETE FROM pipeline_cache WHERE type = ? AND hash = ?", -1, &S, nullptr) == SQLITE_OK;
  for (size_t i = 0; DONE && i < BAD.size(); ++i) {
    sqlite3_bind_int(S, 1, int(aurora::gfx::ShaderType::GX));
    sqlite3_bind_int64(S, 2, BAD[i]);
    DONE = sqlite3_step(S) == SQLITE_DONE;
    sqlite3_reset(S);
  }
  sqlite3_finalize(S);
  return DONE && sqlite3_exec(DB, "COMMIT", nullptr, nullptr, nullptr) == SQLITE_OK;
}

sqlite3 *open_list(const std::string &PATH, bool WRITES) {
  sqlite3 *DB = nullptr;
  if (sqlite3_open_v2(PATH.c_str(), &DB, WRITES ? SQLITE_OPEN_READWRITE : SQLITE_OPEN_READONLY, nullptr) != SQLITE_OK) {
    sqlite3_close(DB);
    return nullptr;
  }
  sqlite3_busy_timeout(DB, 2000);
  return DB;
}

std::filesystem::path file_path(const std::string &TEXT) { return std::filesystem::path(reinterpret_cast<const char8_t *>(TEXT.c_str())); }

bool exists(const std::string &PATH) {
  std::error_code ERROR;
  return std::filesystem::exists(file_path(PATH), ERROR);
}

void remove_list(const std::string &PATH) {
  for (const char *END : {"", "-wal", "-shm"}) {
    std::error_code ERROR;
    std::filesystem::remove(file_path(PATH + END), ERROR);
  }
}

// takes the bad rows out of a list, or the whole list away when that can't be done. a list that can't be read is left to aurora, which goes
// on without it
void clean_list(const std::string &PATH, const char *NAME) {
  if (!exists(PATH)) return;
  sqlite3 *DB = open_list(PATH, true);
  if (DB == nullptr) return;
  const ListCheck CHECK = read_list(DB);
  const bool CLEAN = CHECK.BAD.empty() || take_out(DB, CHECK.BAD);
  sqlite3_close(DB);
  if (CHECK.BAD.empty()) return;
  if (!CLEAN) remove_list(PATH);
  std::printf("fepor: shader list %s: %zu of %d rows can't be built, %s\n", NAME, CHECK.BAD.size(), CHECK.ROWS, CLEAN ? "taken out" : "list removed");
}

} // namespace

extern "C" {

const char *fepor_shader_lists_check(const char *CACHE_DIR, const char *PROGRAM_DIR) {
  static std::string FOLDER;
  const std::string CACHE = std::string(CACHE_DIR) + "/";
  clean_list(CACHE + PLAYER_LIST, PLAYER_LIST);
  // the shipped list is copied into the player's at every start, so it is read as well. it may be in a folder that can't be written
  const std::string SHIPPED = std::string(PROGRAM_DIR) + SHIPPED_LIST;
  if (!exists(SHIPPED)) return nullptr;
  sqlite3 *DB = open_list(SHIPPED, false);
  if (DB == nullptr) return nullptr;
  const ListCheck CHECK = read_list(DB);
  sqlite3_close(DB);
  if (CHECK.BAD.empty()) return nullptr;
  // aurora takes a cleaned copy instead, or finds none in that folder
  const std::string COPY = CACHE + SHIPPED_LIST;
  remove_list(COPY);
  std::error_code ERROR;
  if (std::filesystem::copy_file(file_path(SHIPPED), file_path(COPY), std::filesystem::copy_options::overwrite_existing, ERROR)) {
    std::filesystem::permissions(file_path(COPY), std::filesystem::perms::owner_write, std::filesystem::perm_options::add, ERROR);
    clean_list(COPY, SHIPPED_LIST);
  }
  FOLDER = CACHE;
  return FOLDER.c_str();
}

int fepor_shader_list_print(const char *PATH) {
  sqlite3 *DB = open_list(PATH, false);
  const ListCheck CHECK = DB != nullptr ? read_list(DB) : ListCheck{};
  sqlite3_close(DB);
  if (!CHECK.READ) {
    std::printf("fepor: %s is not a shader list of this version\n", PATH);
    return 2;
  }
  for (const sqlite3_int64 HASH : CHECK.BAD) std::printf("bad %016llx\n", static_cast<unsigned long long>(HASH));
  std::printf("fepor: %s: %d rows, %zu can't be built\n", PATH, CHECK.ROWS, CHECK.BAD.size());
  return CHECK.BAD.empty() ? 0 : 1;
}

} // extern "C"
