// pairs the 2d draws of two ticks and moves them in the extra frames, see port_interp_flat.h.
// a pair must be certain, everything else is drawn at its new place as before:
// - the same thing is the same texture, texture coordinates and shape. when a tick draws it several times the order decides, and only when
//   both ticks draw it equally often. otherwise it must follow or precede a paired element in both ticks
// - an element goes a short way freely. a longer way counts as a move only when it went the same way the tick before, so a sliding window
//   moves from its second step on and a cursor that jumps to the next row does not
// - an element that lies closer to another one of the same kind must move along with its neighbour in the list
// - a colour goes along when it is a fade (fi4, is_fade), and a picture that scrolls inside a rect that stands still when it goes a short way
// - new content (a digit that changes) keeps its new picture and only follows the motion of a paired neighbour
#include "port_interp_flat.h"

#include "port_interp_bytes.h"
#include "port_interp_items.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <unordered_map>

namespace {

// pixels of the 640x480 layer. a way up to FREE_STEP needs no history, none may be longer than LONGEST_STEP
constexpr float FREE_STEP = 16.0f;
constexpr float LONGEST_STEP = 160.0f;
// a slide speeds up or slows down by this ratio a tick at most
constexpr float PACE_RATIO = 3.0f;
constexpr float STILL = 0.01f;
constexpr int COLOR_STEP = 64;
// the game places the digits of a growing number on whole pixels
constexpr float FOLLOW_ERROR = 1.5f;
// a picture that went more than this part of its rect in a tick may be the next cell of a sheet
constexpr float SCROLL_PART = 0.25f;

enum PairKind : uint8_t { PAIR_NONE, PAIR_SAME, PAIR_CONTENT };

// where a chain of elements that show the same sheet stands
struct Sheet {
  int NOW = 0;
  int BEFORE = 0;
  int NEXT = 0;
};

struct Occurrences {
  int NOW = 0;
  int BEFORE = 0;
  int FIRST = -1;
  int LAST = -1;
};

float length(const float *V) { return std::sqrt(V[0] * V[0] + V[1] * V[1]); }

bool same_step(const FlatElement &A, const FlatElement &B) {
  return std::fabs(A.STEP[0] - B.STEP[0]) < 0.05f && std::fabs(A.STEP[1] - B.STEP[1]) < 0.05f;
}

// the way of the corner that went furthest
void measure(FlatElement &E, const FlatTick &NOW, const FlatTick &BEFORE) {
  const FlatCorner *TO = &NOW.CORNERS[E.CORNER];
  const FlatCorner *FROM = &BEFORE.CORNERS[BEFORE.ELEMENTS[size_t(E.BEFORE)].CORNER];
  float LONGEST = -1.0f;
  for (int i = 0; i < E.COUNT; ++i) {
    const float WAY[2] = {TO[i].X - FROM[i].X, TO[i].Y - FROM[i].Y};
    const float LENGTH = length(WAY);
    if (LENGTH <= LONGEST) continue;
    LONGEST = LENGTH;
    E.STEP[0] = WAY[0];
    E.STEP[1] = WAY[1];
  }
}

bool small_or_steady(const FlatElement &E, const FlatElement &OLD) {
  const float LENGTH = length(E.STEP);
  if (LENGTH <= FREE_STEP) return true;
  const float LAST = length(OLD.STEP);
  if (LENGTH > LONGEST_STEP || LENGTH > PACE_RATIO * LAST || LAST > PACE_RATIO * LENGTH) return false;
  return E.STEP[0] * OLD.STEP[0] + E.STEP[1] * OLD.STEP[1] > 0.8f * LENGTH * LAST;
}

bool same_color(const FlatElement &A, const FlatElement &B) {
  for (int i = 0; i < 3; ++i) {
    if (std::abs(int(A.COLOR[i]) - int(B.COLOR[i])) > COLOR_STEP) return false;
  }
  return true;
}

bool same_texcoords(const FlatElement &E, const FlatTick &NOW, const FlatTick &BEFORE) {
  const FlatCorner *TO = &NOW.CORNERS[E.CORNER];
  const FlatCorner *FROM = &BEFORE.CORNERS[BEFORE.ELEMENTS[size_t(E.BEFORE)].CORNER];
  for (int i = 0; i < E.COUNT; ++i) {
    if (TO[i].U != FROM[i].U || TO[i].V != FROM[i].V) return false;
  }
  return true;
}

// a rect whose edge moved over a picture that stood still, such as a draining bar: every corner shows the texel its place showed before
bool is_crop(const FlatElement &E, const FlatTick &NOW, const FlatTick &BEFORE) {
  if (E.COUNT != 4 || E.TEXCOORD < 0) return false;
  const FlatCorner *TO = &NOW.CORNERS[E.CORNER];
  const FlatCorner *FROM = &BEFORE.CORNERS[BEFORE.ELEMENTS[size_t(E.BEFORE)].CORNER];
  int FIXED = 0;
  for (int i = 0; i < 4; ++i) FIXED += std::memcmp(&TO[i], &FROM[i], sizeof(TO[i])) == 0;
  if (FIXED != 2) return false;
  // the picture's scale along each axis, from the corner across
  const float WIDTH = TO[3].X - TO[0].X;
  const float HEIGHT = TO[3].Y - TO[0].Y;
  if (std::fabs(WIDTH) < 0.5f || std::fabs(HEIGHT) < 0.5f) return false;
  const float SCALE_U = (TO[3].U - TO[0].U) / WIDTH;
  const float SCALE_V = (TO[3].V - TO[0].V) / HEIGHT;
  for (int i = 0; i < 4; ++i) {
    const float U = SCALE_U * (TO[i].X - FROM[i].X);
    const float V = SCALE_V * (TO[i].Y - FROM[i].Y);
    if (std::fabs(TO[i].U - FROM[i].U - U) > 0.01f * std::fabs(U) + 1e-4f) return false;
    if (std::fabs(TO[i].V - FROM[i].V - V) > 0.01f * std::fabs(V) + 1e-4f) return false;
  }
  return true;
}

// the way a picture went inside a rect that stood still, in pixels. every corner's texture coordinates have to go the same way
bool is_scroll(FlatElement &E, const FlatTick &NOW, const FlatTick &BEFORE) {
  if (E.TEXCOORD < 0 || length(E.STEP) >= STILL) return false;
  const FlatElement &OLD = BEFORE.ELEMENTS[size_t(E.BEFORE)];
  const FlatCorner *TO = &NOW.CORNERS[E.CORNER];
  const FlatCorner *FROM = &BEFORE.CORNERS[OLD.CORNER];
  float LOW[4];
  float HIGH[4];
  for (int K = 0; K < 4; ++K) LOW[K] = HIGH[K] = (&TO[0].X)[K];
  float WAY[2] = {TO[0].U - FROM[0].U, TO[0].V - FROM[0].V};
  for (int i = 1; i < E.COUNT; ++i) {
    for (int K = 0; K < 4; ++K) {
      LOW[K] = std::min(LOW[K], (&TO[i].X)[K]);
      HIGH[K] = std::max(HIGH[K], (&TO[i].X)[K]);
    }
  }
  const float SPAN[2] = {HIGH[2] - LOW[2], HIGH[3] - LOW[3]};
  if (SPAN[0] <= 0.0f || SPAN[1] <= 0.0f) return false;
  for (int i = 1; i < E.COUNT; ++i) {
    if (std::fabs(TO[i].U - FROM[i].U - WAY[0]) > 1e-3f * SPAN[0] || std::fabs(TO[i].V - FROM[i].V - WAY[1]) > 1e-3f * SPAN[1]) return false;
  }
  const float SIZE[2] = {HIGH[0] - LOW[0], HIGH[1] - LOW[1]};
  // a scroll that starts over jumps back by whole pictures, which a repeated texture doesn't show. coordinates count texels or pictures
  const float PERIOD[2] = {SPAN[0] > 4.0f ? float(E.WIDTH) : 1.0f, SPAN[1] > 4.0f ? float(E.HEIGHT) : 1.0f};
  bool WRAPPED = false;
  for (int K = 0; K < 2; ++K) {
    if (std::fabs(WAY[K]) > SCROLL_PART * SPAN[K] && PERIOD[K] > 0.0f) {
      const float TURNS = std::round(WAY[K] / PERIOD[K]);
      WAY[K] -= TURNS * PERIOD[K];
      WRAPPED |= TURNS != 0.0f;
    }
    if (std::fabs(WAY[K]) > SCROLL_PART * SPAN[K]) return false;
    E.SCROLL[K] = WAY[K];
  }
  const float PIXELS[2] = {WAY[0] / SPAN[0] * SIZE[0], WAY[1] / SPAN[1] * SIZE[1]};
  if (WRAPPED) {
    const float OFF[2] = {WAY[0] - OLD.SCROLL[0], WAY[1] - OLD.SCROLL[1]};
    if (length(OFF) > 0.5f * length(WAY)) return false;
  }
  return length(PIXELS) <= FREE_STEP && length(WAY) > 0.0f;
}

// the largest colour step of its corners since the last tick
int tint_of(const FlatElement &E, const uint8_t *LIST, const FlatElement &OLD, const uint8_t *OLD_LIST) {
  if (E.TINT_AT < 0 || OLD.TINT_AT != E.TINT_AT || OLD.STRIDE != E.STRIDE) return 0;
  const uint8_t *A = LIST + E.VERTICES + E.TINT_AT;
  const uint8_t *B = OLD_LIST + OLD.VERTICES + OLD.TINT_AT;
  int TINT = 0;
  for (int i = 0; i < E.COUNT; ++i, A += E.STRIDE, B += E.STRIDE) {
    if (std::memcmp(A, B, 4) == 0) continue;
    const int STEP = tint_step(B, A, 4);
    if (std::abs(STEP) > std::abs(TINT)) TINT = STEP;
  }
  return TINT;
}

// the scale and offset that took an element's extent along one axis to its new one
void motion(const FlatCorner *FROM, const FlatCorner *TO, int COUNT, float FlatCorner::*AXIS, float &SCALE, float &OFFSET) {
  int LOW = 0;
  int HIGH = 0;
  for (int i = 1; i < COUNT; ++i) {
    if (FROM[i].*AXIS < FROM[LOW].*AXIS) LOW = i;
    if (FROM[i].*AXIS > FROM[HIGH].*AXIS) HIGH = i;
  }
  const float SPAN = FROM[HIGH].*AXIS - FROM[LOW].*AXIS;
  SCALE = SPAN < 0.5f ? 1.0f : (TO[HIGH].*AXIS - TO[LOW].*AXIS) / SPAN;
  OFFSET = TO[LOW].*AXIS - SCALE * FROM[LOW].*AXIS;
}

// whether E's corners went the way its neighbour N went
bool follows(const FlatElement &E, const FlatElement &N, const FlatTick &NOW, const FlatTick &BEFORE) {
  if (!N.MOVES || N.CROPS) return false;
  const FlatCorner *TO = &NOW.CORNERS[N.CORNER];
  const FlatCorner *FROM = &BEFORE.CORNERS[BEFORE.ELEMENTS[size_t(N.BEFORE)].CORNER];
  float SCALE[2];
  float OFFSET[2];
  motion(FROM, TO, N.COUNT, &FlatCorner::X, SCALE[0], OFFSET[0]);
  motion(FROM, TO, N.COUNT, &FlatCorner::Y, SCALE[1], OFFSET[1]);
  TO = &NOW.CORNERS[E.CORNER];
  FROM = &BEFORE.CORNERS[BEFORE.ELEMENTS[size_t(E.BEFORE)].CORNER];
  for (int i = 0; i < E.COUNT; ++i) {
    if (std::fabs(SCALE[0] * FROM[i].X + OFFSET[0] - TO[i].X) > FOLLOW_ERROR) return false;
    if (std::fabs(SCALE[1] * FROM[i].Y + OFFSET[1] - TO[i].Y) > FOLLOW_ERROR) return false;
  }
  return true;
}

// pairs the elements that are left when both ticks draw their sheet equally often, in order, and keeps the ones that scroll
void pair_scrolls(FlatTick &NOW, const FlatTick &BEFORE, const std::vector<char> &USED, std::vector<char> &SCROLLING) {
  const std::vector<FlatElement> &OLD = BEFORE.ELEMENTS;
  static std::unordered_map<uint64_t, Sheet> SHEETS;
  SHEETS.clear();
  for (const FlatElement &E : NOW.ELEMENTS) {
    if (E.BEFORE < 0 && E.TEXCOORD >= 0) ++SHEETS[E.SHEET].NOW;
  }
  if (SHEETS.empty()) return;
  for (size_t j = 0; j < OLD.size(); ++j) {
    if (USED[j]) continue;
    const auto FOUND = SHEETS.find(OLD[j].SHEET);
    if (FOUND != SHEETS.end()) ++FOUND->second.BEFORE;
  }
  for (size_t i = 0; i < NOW.ELEMENTS.size(); ++i) {
    FlatElement &E = NOW.ELEMENTS[i];
    if (E.BEFORE >= 0 || E.TEXCOORD < 0) continue;
    Sheet &S = SHEETS[E.SHEET];
    if (S.NOW != S.BEFORE) continue;
    while (USED[size_t(S.NEXT)] || OLD[size_t(S.NEXT)].SHEET != E.SHEET) ++S.NEXT;
    E.BEFORE = S.NEXT++;
    measure(E, NOW, BEFORE);
    SCROLLING[i] = is_scroll(E, NOW, BEFORE);
    if (!SCROLLING[i]) E.BEFORE = -1;
  }
}

} // namespace

FlatCounts flat_pair(FlatTick &NOW, const uint8_t *LIST, const FlatTick &BEFORE, const uint8_t *OLD_LIST, bool COLORS) {
  FlatCounts COUNTS{};
  std::vector<FlatElement> &NEW = NOW.ELEMENTS;
  const std::vector<FlatElement> &OLD = BEFORE.ELEMENTS;
  if (NEW.empty() || OLD.empty()) return COUNTS;
  static std::unordered_map<uint64_t, Occurrences> KEYS;
  static std::vector<PairKind> PAIRS;
  static std::vector<char> USED;
  // the next element of the last tick with the same key
  static std::vector<int> NEXT;
  KEYS.clear();
  PAIRS.assign(NEW.size(), PAIR_NONE);
  USED.assign(OLD.size(), 0);
  NEXT.assign(OLD.size(), -1);
  for (size_t i = 0; i < OLD.size(); ++i) {
    Occurrences &K = KEYS[OLD[i].KEY];
    if (K.BEFORE++ == 0) {
      K.FIRST = int(i);
    } else {
      NEXT[size_t(K.LAST)] = int(i);
    }
    K.LAST = int(i);
  }
  for (const FlatElement &E : NEW) {
    const auto FOUND = KEYS.find(E.KEY);
    if (FOUND != KEYS.end()) ++FOUND->second.NOW;
  }
  auto pair = [&](size_t I, int J, PairKind KIND) {
    NEW[I].BEFORE = J;
    PAIRS[I] = KIND;
    USED[size_t(J)] = 1;
    measure(NEW[I], NOW, BEFORE);
  };
  // drawn equally often: the order decides. LAST walks along the chain
  for (auto &[KEY, K] : KEYS) K.LAST = K.FIRST;
  for (size_t i = 0; i < NEW.size(); ++i) {
    const auto FOUND = KEYS.find(NEW[i].KEY);
    if (FOUND == KEYS.end() || FOUND->second.NOW != FOUND->second.BEFORE) continue;
    const int J = FOUND->second.LAST;
    FOUND->second.LAST = NEXT[size_t(J)];
    pair(i, J, PAIR_SAME);
  }
  // the rest: next to a paired element in both ticks
  auto extend = [&](size_t I, size_t FROM, int SIDE) {
    if (NEW[I].BEFORE >= 0 || NEW[FROM].BEFORE < 0) return;
    const int J = NEW[FROM].BEFORE + SIDE;
    if (J < 0 || J >= int(OLD.size()) || USED[size_t(J)] || OLD[size_t(J)].SHEET != NEW[I].SHEET) return;
    pair(I, J, OLD[size_t(J)].KEY == NEW[I].KEY ? PAIR_SAME : PAIR_CONTENT);
  };
  for (size_t i = 1; i < NEW.size(); ++i) extend(i, i - 1, 1);
  for (size_t i = NEW.size() - 1; i > 0; --i) extend(i - 1, i, -1);

  // a picture that scrolls has new texture coordinates each tick. it is the same rect when both ticks draw the sheet equally often in the
  // same places
  static std::vector<char> SCROLLING;
  SCROLLING.assign(NEW.size(), 0);
  if (COLORS) pair_scrolls(NOW, BEFORE, USED, SCROLLING);

  auto neighbour_agrees = [&](size_t I) {
    for (const int SIDE : {-1, 1}) {
      const size_t N = I + size_t(SIDE);
      if (N >= NEW.size() || PAIRS[N] != PAIR_SAME) continue;
      if (NEW[N].BEFORE == NEW[I].BEFORE + SIDE && same_step(NEW[N], NEW[I])) return true;
    }
    return false;
  };
  // true when another element of the last tick that drew the same thing lies closer than the partner
  auto closer_one = [&](const FlatElement &E) {
    const FlatCorner &TO = NOW.CORNERS[E.CORNER];
    auto distance = [&](int J) {
      const FlatCorner &FROM = BEFORE.CORNERS[OLD[size_t(J)].CORNER];
      return std::hypot(TO.X - FROM.X, TO.Y - FROM.Y);
    };
    const float OWN = distance(E.BEFORE);
    for (int J = KEYS[E.KEY].FIRST; J >= 0; J = NEXT[size_t(J)]) {
      if (J != E.BEFORE && distance(J) < OWN) return true;
    }
    return false;
  };
  for (size_t i = 0; i < NEW.size(); ++i) {
    FlatElement &E = NEW[i];
    if (E.BEFORE < 0) continue;
    ++COUNTS.PAIRED;
    const FlatElement &PARTNER = OLD[size_t(E.BEFORE)];
    if (length(E.STEP) < STILL) {
      if (COLORS && PAIRS[i] == PAIR_CONTENT) SCROLLING[i] = is_scroll(E, NOW, BEFORE);
      E.SCROLLS = SCROLLING[i] != 0;
      COUNTS.SCROLLS += E.SCROLLS;
      continue;
    }
    if (PAIRS[i] == PAIR_SAME) {
      E.MOVES = small_or_steady(E, PARTNER) && same_color(E, PARTNER) && (!closer_one(E) || neighbour_agrees(i));
    } else if (small_or_steady(E, PARTNER) && is_crop(E, NOW, BEFORE)) {
      E.MOVES = true;
      E.CROPS = true;
    }
  }
  // new content goes along with a neighbour that moves
  for (size_t i = 0; i < NEW.size(); ++i) {
    FlatElement &E = NEW[i];
    if (E.BEFORE < 0 || length(E.STEP) < STILL) continue;
    if (!E.MOVES && PAIRS[i] == PAIR_CONTENT && !same_texcoords(E, NOW, BEFORE)) {
      E.MOVES = (i > 0 && PAIRS[i - 1] == PAIR_SAME && follows(E, NEW[i - 1], NOW, BEFORE)) ||
                (i + 1 < NEW.size() && PAIRS[i + 1] == PAIR_SAME && follows(E, NEW[i + 1], NOW, BEFORE));
    }
    ++(E.MOVES ? COUNTS.MOVED : COUNTS.SNAPPED);
  }
  // the colour of what stands still, goes along or scrolls. an element that jumped, or that shows something new, has none to come from
  for (size_t i = 0; COLORS && i < NEW.size(); ++i) {
    FlatElement &E = NEW[i];
    if (E.BEFORE < 0 || !(E.SCROLLS || (PAIRS[i] == PAIR_SAME && (E.MOVES || length(E.STEP) < STILL)))) continue;
    const FlatElement &PARTNER = OLD[size_t(E.BEFORE)];
    E.TINT = int16_t(tint_of(E, LIST, PARTNER, OLD_LIST));
    if (E.TINT == 0) continue;
    E.TINTS = is_fade(E.TINT, PARTNER.TINT);
    ++(E.TINTS ? COUNTS.FADES : COUNTS.FADES_SNAPPED);
  }
  return COUNTS;
}

void flat_apply(uint8_t *COPY, const FlatTick &NOW, const uint8_t *LIST, const FlatTick &BEFORE, const uint8_t *OLD_LIST, const FlatElement &E,
                float S) {
  if (E.TINTS) {
    const FlatElement &OLD = BEFORE.ELEMENTS[size_t(E.BEFORE)];
    for (uint32_t i = 0; i < E.COUNT; ++i) {
      const uint32_t AT = i * E.STRIDE + uint32_t(E.TINT_AT);
      tint_apply(COPY + E.VERTICES + AT, OLD_LIST + OLD.VERTICES + AT, LIST + E.VERTICES + AT, 4, S);
    }
  }
  if (E.SCROLLS) {
    for (uint32_t i = 0; i < E.COUNT; ++i) {
      uint8_t *P = COPY + E.VERTICES + i * E.STRIDE + uint32_t(E.TEXCOORD);
      wrf(P, rdf(P) - E.SCROLL[0] * (1.0f - S));
      wrf(P + 4, rdf(P + 4) - E.SCROLL[1] * (1.0f - S));
    }
  }
  if (!E.MOVES) return;
  const FlatCorner *TO = &NOW.CORNERS[E.CORNER];
  const FlatCorner *FROM = &BEFORE.CORNERS[BEFORE.ELEMENTS[size_t(E.BEFORE)].CORNER];
  const float *M = E.LINEAR;
  const float SCALE = (1.0f - S) / (M[0] * M[3] - M[1] * M[2]);
  for (int i = 0; i < E.COUNT; ++i) {
    uint8_t *VERTEX = COPY + E.VERTICES + uint32_t(i) * E.STRIDE;
    // the way back to the step, on the screen and then in the vertices' own space
    const float X = FROM[i].X - TO[i].X;
    const float Y = FROM[i].Y - TO[i].Y;
    uint8_t *P = VERTEX + E.POSITION;
    if (E.SHORT) {
      const float WAY[2] = {(M[3] * X - M[1] * Y) * SCALE, (M[0] * Y - M[2] * X) * SCALE};
      for (int K = 0; K < 2; ++K) {
        const int PLACE = int(std::lround(float(int16_t(rd16(P + K * 2))) + WAY[K]));
        P[K * 2] = uint8_t(PLACE >> 8);
        P[K * 2 + 1] = uint8_t(PLACE);
      }
      continue;
    }
    wrf(P, rdf(P) + (M[3] * X - M[1] * Y) * SCALE);
    wrf(P + 4, rdf(P + 4) + (M[0] * Y - M[2] * X) * SCALE);
    if (E.CROPS) {
      wrf(VERTEX + E.TEXCOORD, TO[i].U + (FROM[i].U - TO[i].U) * (1.0f - S));
      wrf(VERTEX + E.TEXCOORD + 4, TO[i].V + (FROM[i].V - TO[i].V) * (1.0f - S));
    }
  }
}
