// pairs and moves the draws the game names itself, see port_interp_items.h
#include "port_interp_items.h"

#include "port_interp_bytes.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace {

// ticks of the game's clock a system may go on by between two pictures
constexpr float TIME_STEP = 8.0f;
// a colour step up to this counts as a fade by itself
constexpr int FREE_TINT = 16;
constexpr int TINT_RATIO = 3;
constexpr uint32_t LOOK_AHEAD = 16;

bool same_system(const ItemGroup &A, const ItemGroup &B) {
  return A.OWNER == B.OWNER && A.SOURCE == B.SOURCE && A.PART == B.PART && A.TRAIL == B.TRAIL && A.OWN_MATRIX == B.OWN_MATRIX;
}

// the last index of the strip that lies at the blade. the samples after it are the game's own tip and stay with it
int blade_index(const ItemGroup &G) { return (G.COUNT - 1) * G.SUBDIV - 1; }
int first_index(const ItemGroup &G) { return G.COUNT * G.SUBDIV - G.SAMPLES; }

struct Point {
  float V[3];
};

Point corner(const uint8_t *LIST, const ItemMember &M, int VERTEX) {
  const uint8_t *P = LIST + M.VERTICES + uint32_t(VERTEX) * M.STRIDE + uint32_t(M.POSITION);
  return {{rdf(P), rdf(P + 4), rdf(P + 8)}};
}

Point mix_points(const Point &A, const Point &B, float S) {
  Point R;
  for (int i = 0; i < 3; ++i) R.V[i] = A.V[i] + (B.V[i] - A.V[i]) * S;
  return R;
}

bool trail_strip(const ItemGroup &G, const ItemMember &M) {
  return G.SAMPLES >= 2 && M.COUNT == G.SAMPLES * 2 && M.POSITION >= 0 && M.FLOATS == 3 && M.COLOR >= 0;
}

// a trail goes on when the blade's places of the last tick are still in it, which the corners at the last one prove
bool trail_goes_on(ItemGroup &G, const ItemGroup &OLD, const ItemTick &NOW, const uint8_t *LIST, const ItemTick &BEFORE, const uint8_t *OLD_LIST) {
  if (G.MEMBERS != 2 || OLD.MEMBERS != 2 || G.DRAWN != 2 || OLD.DRAWN != 2 || G.SUBDIV != OLD.SUBDIV || G.CAPACITY != OLD.CAPACITY) return false;
  if (OLD.COUNT < 2 || G.COUNT < OLD.COUNT || G.CAPACITY <= 0) return false;
  const int DROPPED = (G.HEAD - OLD.HEAD + G.CAPACITY) % G.CAPACITY;
  G.PUSHED = DROPPED + G.COUNT - OLD.COUNT;
  if (G.PUSHED > 2) return false;
  const int BLADE = blade_index(OLD) - first_index(OLD);
  const int SAME = blade_index(G) - G.PUSHED * G.SUBDIV - first_index(G);
  if (BLADE < 0 || SAME < 0) return false;
  for (uint32_t i = 0; i < 2; ++i) {
    const ItemMember &M = NOW.MEMBERS[G.FIRST + i];
    const ItemMember &O = BEFORE.MEMBERS[OLD.FIRST + i];
    if (!trail_strip(G, M) || !trail_strip(OLD, O)) return false;
    const uint8_t *A = LIST + M.VERTICES + uint32_t(SAME * 2) * M.STRIDE + uint32_t(M.POSITION);
    const uint8_t *B = OLD_LIST + O.VERTICES + uint32_t(BLADE * 2) * O.STRIDE + uint32_t(O.POSITION);
    if (std::memcmp(A, B, 12) != 0) return false;
  }
  return true;
}

// the trail at step S: the same curve, cut where the blade and the tail are at that step
void apply_trail(uint8_t *COPY, const ItemGroup &G, const ItemTick &NOW, const uint8_t *LIST, const ItemGroup &OLD, const ItemTick &BEFORE,
                 const uint8_t *OLD_LIST, float S) {
  // indices count from the first stored place of this tick, OLD's lie DROPPED places before
  const int SHIFT = (G.PUSHED - (G.COUNT - OLD.COUNT)) * G.SUBDIV;
  const int FIRST = first_index(G);
  const int OLD_FIRST = first_index(OLD) - SHIFT;
  const int BLADE = blade_index(G);
  const int OLD_BLADE = blade_index(OLD) - SHIFT;
  if (BLADE <= FIRST) return;
  const float TAIL = float(OLD_FIRST) + float(FIRST - OLD_FIRST) * S;
  const float END = float(OLD_BLADE) + float(BLADE - OLD_BLADE) * S;
  for (uint32_t i = 0; i < 2; ++i) {
    const ItemMember &M = NOW.MEMBERS[G.FIRST + i];
    const ItemMember &O = BEFORE.MEMBERS[OLD.FIRST + i];
    for (int SIDE = 0; SIDE < 2; ++SIDE) {
      auto sample = [&](int INDEX) {
        if (INDEX < FIRST && INDEX >= OLD_FIRST) return corner(OLD_LIST, O, (INDEX - OLD_FIRST) * 2 + SIDE);
        return corner(LIST, M, (std::clamp(INDEX, FIRST, BLADE) - FIRST) * 2 + SIDE);
      };
      auto along = [&](float PLACE) {
        const int INDEX = int(std::floor(PLACE));
        return mix_points(sample(INDEX), sample(INDEX + 1), PLACE - float(INDEX));
      };
      const Point TIP = along(END);
      const Point NEW_BLADE = corner(LIST, M, (BLADE - FIRST) * 2 + SIDE);
      const Point LAST_BLADE = corner(OLD_LIST, O, (OLD_BLADE - OLD_FIRST) * 2 + SIDE);
      // the brightest corner says how far the whole trail has faded
      const int BRIGHT = LIST[M.VERTICES + uint32_t((G.SAMPLES - 1) * 2 + SIDE) * M.STRIDE + uint32_t(M.COLOR) + 3];
      const int OLD_BRIGHT = OLD_LIST[O.VERTICES + uint32_t((OLD.SAMPLES - 1) * 2 + SIDE) * O.STRIDE + uint32_t(O.COLOR) + 3];
      const float FADE = BRIGHT > 0 ? (float(OLD_BRIGHT) + float(BRIGHT - OLD_BRIGHT) * S) / float(BRIGHT) : 1.0f;
      for (int j = 0; j < G.SAMPLES; ++j) {
        const int INDEX = FIRST + j;
        Point P;
        if (INDEX <= BLADE) {
          P = along(TAIL + (END - TAIL) * float(j) / float(BLADE - FIRST));
        } else {
          P = corner(LIST, M, j * 2 + SIDE);
          const Point Q = corner(OLD_LIST, O, (INDEX - BLADE + OLD_BLADE - OLD_FIRST) * 2 + SIDE);
          for (int K = 0; K < 3; ++K) {
            const float OFFSET = P.V[K] - NEW_BLADE.V[K];
            const float OLD_OFFSET = Q.V[K] - LAST_BLADE.V[K];
            P.V[K] = TIP.V[K] + OLD_OFFSET + (OFFSET - OLD_OFFSET) * S;
          }
        }
        uint8_t *OUT = COPY + M.VERTICES + uint32_t(j * 2 + SIDE) * M.STRIDE;
        for (int K = 0; K < 3; ++K) wrf(OUT + M.POSITION + K * 4, P.V[K]);
        uint8_t &ALPHA = OUT[M.COLOR + 3];
        ALPHA = uint8_t(std::min(255.0f, float(ALPHA) * FADE + 0.5f));
      }
    }
  }
}

// what changed in the corners of a member since its partner was drawn
void compare(ItemMember &M, const uint8_t *LIST, const ItemMember &O, const uint8_t *OLD_LIST) {
  if (M.COUNT != O.COUNT || M.STRIDE != O.STRIDE || M.POSITION != O.POSITION || M.COLOR != O.COLOR || M.PRIMITIVE != O.PRIMITIVE) return;
  const uint8_t *A = LIST + M.VERTICES;
  const uint8_t *B = OLD_LIST + O.VERTICES;
  if (std::memcmp(A, B, size_t(M.COUNT) * M.STRIDE) == 0) return;
  for (int i = 0; i < M.COUNT; ++i, A += M.STRIDE, B += M.STRIDE) {
    if (M.POSITION >= 0 && !M.MOVES) M.MOVES = std::memcmp(A + M.POSITION, B + M.POSITION, size_t(M.FLOATS) * 4) != 0;
    if (M.COLOR < 0) continue;
    const int STEP = tint_step(B + M.COLOR, A + M.COLOR, 4);
    if (std::abs(STEP) > std::abs(int(M.TINT))) M.TINT = int16_t(STEP);
  }
  M.TINTS = M.TINT != 0 && is_fade(M.TINT, O.TINT);
}

} // namespace

bool is_fade(int STEP, int LAST) {
  const int SIZE = std::abs(STEP);
  if (SIZE <= FREE_TINT) return true;
  return (STEP > 0) == (LAST > 0) && SIZE <= TINT_RATIO * std::abs(LAST) && std::abs(LAST) <= TINT_RATIO * SIZE;
}

int tint_step(const uint8_t *FROM, const uint8_t *TO, int CHANNELS) {
  int STEP = 0;
  for (int i = 0; i < CHANNELS; ++i) {
    const int WAY = int(TO[i]) - int(FROM[i]);
    if (std::abs(WAY) > std::abs(STEP)) STEP = WAY;
  }
  return STEP;
}

void tint_apply(uint8_t *P, const uint8_t *FROM, const uint8_t *TO, int CHANNELS, float S) {
  const int SHARE = int(S * 256.0f);
  for (int i = 0; i < CHANNELS; ++i) P[i] = uint8_t(int(FROM[i]) + (((int(TO[i]) - int(FROM[i])) * SHARE) >> 8));
}

void trail_blade(const ItemTick &TICK, const ItemGroup &G, const uint8_t *LIST, float ENDS[2][3]) {
  const uint32_t PLACE = uint32_t(blade_index(G) - first_index(G)) * 2;
  // the second strip starts at one end of the blade, the first one ends at the other
  for (uint32_t i = 0; i < 2; ++i) {
    const ItemMember &M = TICK.MEMBERS[G.FIRST + 1 - i];
    const Point P = corner(LIST, M, int(PLACE + i));
    for (int K = 0; K < 3; ++K) ENDS[i][K] = P.V[K];
  }
}

ItemCounts item_pair(ItemTick &NOW, const uint8_t *LIST, const ItemTick &BEFORE, const uint8_t *OLD_LIST) {
  ItemCounts COUNTS{};
  size_t NEXT = 0;
  for (ItemGroup &G : NOW.GROUPS) {
    // the systems of two ticks are mostly drawn in the same order
    const size_t OLD_COUNT = BEFORE.GROUPS.size();
    for (size_t i = 0; i < OLD_COUNT; ++i) {
      const size_t J = (NEXT + i) % OLD_COUNT;
      if (!same_system(G, BEFORE.GROUPS[J])) continue;
      G.BEFORE = int(J);
      NEXT = J + 1;
      break;
    }
    if (G.BEFORE < 0) {
      COUNTS.NEW += G.DRAWN;
      continue;
    }
    const ItemGroup &OLD = BEFORE.GROUPS[size_t(G.BEFORE)];
    if (G.TRAIL) {
      if (!trail_goes_on(G, OLD, NOW, LIST, BEFORE, OLD_LIST)) {
        G.BEFORE = -1;
      } else {
        ++COUNTS.TRAILS;
      }
      continue;
    }
    if (G.TIME < OLD.TIME || G.TIME > OLD.TIME + TIME_STEP) {
      G.BEFORE = -1;
      COUNTS.NEW += G.DRAWN;
      continue;
    }
    // members keep their order, those of the last tick that are missing are gone
    uint32_t AT = OLD.FIRST;
    const uint32_t OLD_END = OLD.FIRST + OLD.DRAWN;
    // a new member is looked for once over the whole group, after that only close by. a long rain of new ones comes at the end
    uint32_t SEARCH = OLD.DRAWN + LOOK_AHEAD;
    for (uint32_t i = G.FIRST; i < G.FIRST + G.DRAWN; ++i) {
      ItemMember &M = NOW.MEMBERS[i];
      uint32_t FOUND = AT;
      const uint32_t END = std::min(OLD_END, AT + std::max(SEARCH, LOOK_AHEAD));
      while (FOUND < END && BEFORE.MEMBERS[FOUND].ID != M.ID) ++FOUND;
      SEARCH -= std::min(SEARCH, FOUND - AT);
      if (FOUND == END) {
        ++COUNTS.NEW;
        continue;
      }
      AT = FOUND + 1;
      const ItemMember &O = BEFORE.MEMBERS[FOUND];
      if (M.AGE < O.AGE) {
        ++COUNTS.NEW;
        continue;
      }
      M.BEFORE = int(FOUND);
      ++COUNTS.PAIRED;
      compare(M, LIST, O, OLD_LIST);
      COUNTS.MOVED += M.MOVES || M.TINTS;
    }
  }
  return COUNTS;
}

void item_apply(uint8_t *COPY, const ItemTick &NOW, const uint8_t *LIST, const ItemTick &BEFORE, const uint8_t *OLD_LIST, float S) {
  for (const ItemGroup &G : NOW.GROUPS) {
    if (G.BEFORE < 0 || !G.MOVES) continue;
    if (G.TRAIL) {
      apply_trail(COPY, G, NOW, LIST, BEFORE.GROUPS[size_t(G.BEFORE)], BEFORE, OLD_LIST, S);
      continue;
    }
    for (uint32_t i = G.FIRST; i < G.FIRST + G.DRAWN; ++i) {
      const ItemMember &M = NOW.MEMBERS[i];
      if (!M.MOVES && !M.TINTS) continue;
      const uint8_t *A = OLD_LIST + BEFORE.MEMBERS[size_t(M.BEFORE)].VERTICES;
      const uint8_t *B = LIST + M.VERTICES;
      uint8_t *P = COPY + M.VERTICES;
      for (int j = 0; j < M.COUNT; ++j, A += M.STRIDE, B += M.STRIDE, P += M.STRIDE) {
        if (M.MOVES) {
          for (int K = 0; K < M.FLOATS; ++K) {
            const float FROM = rdf(A + M.POSITION + K * 4);
            wrf(P + M.POSITION + K * 4, FROM + (rdf(B + M.POSITION + K * 4) - FROM) * S);
          }
        }
        if (M.TINTS) tint_apply(P + M.COLOR, A + M.COLOR, B + M.COLOR, 4, S);
      }
    }
  }
}
