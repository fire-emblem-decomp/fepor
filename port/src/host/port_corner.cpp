#include "port_corner.hpp"

#include <algorithm>
#include <cmath>

namespace fepor_corner {
namespace {

// how far each button is from the diamond's middle
constexpr float STEP = 15.5f;
constexpr float ROUND = 9.6f;

struct Rect {
  float X0, Y0, X1, Y1;
};

float overlap(const Rect &A, const Rect &B) {
  const float X = std::min(A.X1, B.X1) - std::max(A.X0, B.X0), Y = std::min(A.Y1, B.Y1) - std::max(A.Y0, B.Y0);
  return X > 0.0f && Y > 0.0f ? X * Y : 0.0f;
}

// how far the inside of a rect reaches into a round button, 0 when they are apart
float into(const Rect &R, const Spot &S) {
  const float X = std::max({R.X0 - S.AT.X, S.AT.X - R.X1, 0.0f}), Y = std::max({R.Y0 - S.AT.Y, S.AT.Y - R.Y1, 0.0f});
  if (S.HALF_WIDTH > S.HALF_HEIGHT * 1.3f) {
    const Rect BOX = {S.AT.X - S.HALF_WIDTH, S.AT.Y - S.HALF_HEIGHT, S.AT.X + S.HALF_WIDTH, S.AT.Y + S.HALF_HEIGHT};
    return overlap(R, BOX) > 0.0f ? 10.0f : 0.0f;
  }
  return std::max(0.0f, S.HALF_WIDTH + 1.0f - std::sqrt(X * X + Y * Y));
}

float gap(const Rect &R, const Spot &S) {
  const float X = std::max({R.X0 - S.AT.X - S.HALF_WIDTH, S.AT.X - S.HALF_WIDTH - R.X1, 0.0f});
  const float Y = std::max({R.Y0 - S.AT.Y - S.HALF_HEIGHT, S.AT.Y - S.HALF_HEIGHT - R.Y1, 0.0f});
  return std::sqrt(X * X + Y * Y);
}

// the panel's inside, without the cut corners at the top left and the bottom right
bool inside(const Rect &R) {
  return R.X0 >= 4.0f && R.X1 <= WIDTH - 4.0f && R.Y0 >= 3.0f && R.Y1 <= HEIGHT - 3.0f && R.X0 + R.Y0 >= 17.0f &&
         (WIDTH - R.X1) + (HEIGHT - R.Y1) >= 17.0f;
}

Spot place(Place PLACE, Point DIAMOND, int &FREE) {
  Spot S;
  S.HALF_WIDTH = S.HALF_HEIGHT = ROUND;
  const auto shoulder = [&](float X, float Y) {
    S.AT = {X, Y};
    S.HALF_WIDTH = 18.0f;
    S.HALF_HEIGHT = 7.5f;
  };
  switch (PLACE) {
  case Place::Top: S.AT = {DIAMOND.X, DIAMOND.Y - STEP}; break;
  case Place::Bottom: S.AT = {DIAMOND.X, DIAMOND.Y + STEP}; break;
  case Place::Left: S.AT = {DIAMOND.X - STEP, DIAMOND.Y}; break;
  case Place::Right: S.AT = {DIAMOND.X + STEP, DIAMOND.Y}; break;
  case Place::Start:
    S.AT = {18.0f, 24.0f};
    S.HALF_WIDTH = S.HALF_HEIGHT = 8.0f;
    break;
  case Place::Back:
    S.AT = {18.0f, 44.0f};
    S.HALF_WIDTH = S.HALF_HEIGHT = 8.0f;
    break;
  case Place::RightBumper: shoulder(151.0f, 14.0f); break;
  case Place::LeftBumper: shoulder(34.0f, 14.0f); break;
  case Place::RightTrigger: shoulder(151.0f, 14.0f); break;
  case Place::LeftTrigger: shoulder(34.0f, 14.0f); break;
  case Place::LeftStick:
  case Place::Dpad: S.AT = {22.0f, 92.0f}; break;
  case Place::RightStick: S.AT = {148.0f, 88.0f}; break;
  case Place::Free:
    // what the pad has no place for stands in a row at the left
    S.AT = {18.0f, 48.0f + 21.0f * FREE++};
    break;
  }
  return S;
}

struct Choice {
  Rect AT;
  float COST;
  bool BROKEN;
  // how far other words stay away, to the sides and above and below
  float APART_X = 5.0f, APART_Y = 2.0f;
};

void choices(std::vector<Choice> &OUT, const Spot &S, const Button &B, Manner MANNER, bool BROKEN) {
  const float W = static_cast<float>(BROKEN ? B.BROKEN_WIDTH : B.WORD_WIDTH), H = static_cast<float>(BROKEN ? B.BROKEN_HEIGHT : B.WORD_HEIGHT);
  const float X = S.AT.X, Y = S.AT.Y, RX = S.HALF_WIDTH + 2.5f, RY = S.HALF_HEIGHT + 1.5f;
  const float DROP = S.HALF_HEIGHT * 0.55f;
  const auto add = [&](float LEFT, float TOP, float COST) {
    const Rect R = {std::round(LEFT), std::round(TOP), std::round(LEFT) + W, std::round(TOP) + H};
    if (inside(R)) OUT.push_back({R, COST + (BROKEN ? 6.0f : 0.0f), BROKEN});
  };
  // a word that slides along its button costs a little more with every pixel, one that names the small start button should be level with it
  const float SLIDE = B.PLACE == Place::Start || B.PLACE == Place::Back ? 1.5f : 0.5f;
  const auto side = [&](bool RIGHT, float COST) {
    for (int i = -14; i <= 14; i += 2) add(RIGHT ? X + RX : X - RX - W, Y - H * 0.5f + i, COST + std::abs(i) * SLIDE);
    // further off the middle it may tuck in over or under the round of the button
    for (const float I : {-1.0f, 1.0f}) {
      const float OFF = I * (H * 0.5f + DROP);
      add(RIGHT ? X + RX * 0.84f : X - RX * 0.84f - W, Y - H * 0.5f + OFF, COST + SLIDE * SLIDE * 28.0f);
    }
  };
  const auto over = [&](bool ABOVE, float COST) {
    for (int i = -48; i <= 48; i += 2) add(X - W * 0.5f + i, ABOVE ? Y - RY - H : Y + RY, COST + std::abs(i) * 0.35f);
  };
  const bool AROUND = MANNER == Manner::Around;
  float LEFT = 40.0f, RIGHT = 40.0f, ABOVE = 40.0f, BELOW = 40.0f;
  switch (B.PLACE) {
  case Place::Top: ABOVE = AROUND ? 0.0f : 8.0f; RIGHT = AROUND ? 8.0f : 0.0f; LEFT = 12.0f; break;
  case Place::Bottom: BELOW = AROUND ? 0.0f : 8.0f; RIGHT = AROUND ? 8.0f : 0.0f; LEFT = 12.0f; break;
  case Place::Left: LEFT = 0.0f; ABOVE = 9.0f; BELOW = 9.0f; break;
  case Place::Right: RIGHT = 0.0f; ABOVE = 9.0f; BELOW = 9.0f; break;
  case Place::Start:
  case Place::Back: RIGHT = 0.0f; BELOW = 3.0f; ABOVE = 8.0f; LEFT = 20.0f; break;
  case Place::RightBumper:
  case Place::RightTrigger: LEFT = 0.0f; BELOW = 8.0f; break;
  case Place::LeftBumper:
  case Place::LeftTrigger: RIGHT = 0.0f; BELOW = 8.0f; break;
  default: RIGHT = 0.0f; ABOVE = 6.0f; BELOW = 6.0f; LEFT = 6.0f; break;
  }
  side(true, RIGHT);
  side(false, LEFT);
  over(true, ABOVE);
  over(false, BELOW);
}

struct Search {
  std::vector<std::vector<Choice>> OPEN;
  std::vector<const Choice *> NOW, BEST;
  float BEST_COST = 1e9f;

  void run(size_t DEPTH, float COST) {
    if (COST >= BEST_COST) return;
    if (DEPTH == OPEN.size()) {
      BEST = NOW;
      BEST_COST = COST;
      return;
    }
    for (const Choice &C : OPEN[DEPTH]) {
      if (COST + C.COST >= BEST_COST) break;
      bool CLEAR = true;
      for (const Choice *P : NOW) {
        const float X = std::max(P->APART_X, C.APART_X), Y = std::max(P->APART_Y, C.APART_Y);
        const Rect WIDE = {P->AT.X0 - X, P->AT.Y0 - Y, P->AT.X1 + X, P->AT.Y1 + Y};
        if (overlap(C.AT, WIDE) > 0.0f) {
          CLEAR = false;
          break;
        }
      }
      if (!CLEAR) continue;
      NOW.push_back(&C);
      run(DEPTH + 1, COST + C.COST);
      NOW.pop_back();
    }
  }
};

} // namespace

const Word *word(int LANGUAGE, int PICTURE) {
  constexpr int FIRST = 8, COUNT = 15;
  static const Word WORDS[5][15] = {
      {{0, 0, 35, 14, 0, 0}, {2, 0, 33, 29, 0, 0}, {0, 0, 40, 29, 0, 0}, {0, 0, 70, 17, 28, 34}, {0, 0, 70, 17, 28, 34}, {0, 0, 37, 14, 0, 0}, {0, 0, 46, 14, 0, 0}, {0, 0, 69, 17, 45, 50},
       {0, 0, 46, 32, 0, 0}, {0, 0, 85, 17, 38, 44}, {0, 0, 40, 14, 0, 0}, {0, 0, 34, 14, 0, 0}, {0, 0, 26, 14, 0, 0}, {0, 0, 45, 14, 0, 0}, {0, 0, 30, 17, 0, 0}},
      {{0, 0, 33, 17, 0, 0}, {0, 0, 32, 29, 0, 0}, {0, 0, 32, 29, 0, 0}, {0, 0, 79, 14, 46, 46}, {0, 0, 79, 14, 46, 46}, {0, 0, 33, 17, 0, 0}, {0, 0, 46, 14, 0, 0}, {0, 0, 51, 14, 30, 35},
       {0, 0, 31, 28, 0, 0}, {0, 0, 58, 17, 30, 34}, {0, 0, 39, 14, 0, 0}, {0, 0, 26, 14, 0, 0}, {0, 0, 34, 14, 0, 0}, {0, 0, 46, 14, 0, 0}, {0, 0, 32, 14, 0, 0}},
      {{0, 0, 24, 14, 0, 0}, {0, 0, 37, 28, 0, 0}, {0, 0, 39, 28, 0, 0}, {0, 0, 57, 27, 0, 0}, {0, 0, 95, 14, 55, 60}, {0, 0, 58, 17, 0, 0}, {0, 0, 46, 14, 0, 0}, {0, 0, 48, 14, 0, 0},
       {0, 1, 70, 28, 0, 0}, {0, 0, 46, 14, 0, 0}, {0, 0, 40, 14, 0, 0}, {0, 0, 46, 14, 0, 0}, {0, 0, 21, 14, 0, 0}, {0, 0, 52, 14, 0, 0}, {0, 0, 30, 14, 0, 0}},
      {{0, 0, 47, 14, 0, 0}, {0, 0, 43, 14, 0, 0}, {0, 0, 32, 29, 0, 0}, {0, 0, 79, 17, 36, 42}, {0, 0, 77, 17, 36, 42}, {0, 0, 29, 14, 0, 0}, {0, 1, 80, 13, 0, 0}, {0, 0, 31, 16, 0, 0},
       {0, 0, 44, 15, 0, 0}, {0, 0, 25, 14, 0, 0}, {0, 0, 40, 14, 0, 0}, {0, 0, 44, 14, 0, 0}, {0, 0, 15, 14, 0, 0}, {0, 0, 19, 14, 0, 0}, {0, 0, 40, 17, 0, 0}},
      {{0, 0, 39, 16, 0, 0}, {2, 0, 37, 27, 0, 0}, {0, 0, 54, 14, 0, 0}, {0, 0, 80, 17, 36, 41}, {0, 0, 80, 17, 36, 41}, {0, 0, 40, 14, 0, 0}, {0, 0, 38, 14, 0, 0}, {0, 0, 60, 17, 45, 49},
       {0, 0, 46, 28, 0, 0}, {0, 0, 74, 17, 28, 33}, {0, 0, 32, 14, 0, 0}, {0, 0, 24, 14, 0, 0}, {0, 0, 21, 14, 0, 0}, {0, 0, 50, 14, 0, 0}, {0, 0, 27, 14, 0, 0}},
  };
  return PICTURE >= FIRST && PICTURE < FIRST + COUNT ? &WORDS[LANGUAGE][PICTURE - FIRST] : nullptr;
}

void set_word(Button &BUTTON, const Word &WORD) {
  BUTTON.WORD_WIDTH = WORD.W;
  BUTTON.WORD_HEIGHT = WORD.H;
  if (!WORD.CUT) return;
  BUTTON.BROKEN_WIDTH = std::max<int>(WORD.CUT, WORD.W - WORD.NEXT);
  BUTTON.BROKEN_HEIGHT = WORD.H + static_cast<int>(LINE);
}

const Fixed &fixed(bool RIGHT, int LANGUAGE) {
  static const Fixed FIXED[2][5] = {
      {{{88, 64}, {5, 34}, {61, 4}, false}, {{98, 60}, {29, 24}, {52, 3}, false}, {{74, 60}, {29, 17}, {74, 3}, false},
       {{100, 66}, {5, 34}, {52, 6}, false}, {{88, 64}, {5, 34}, {51, 4}, false}},
      {{{84, 62}, {5, 34}, {102, 23}, false}, {{78, 64}, {4, 34}, {92, 23}, false}, {{86, 66}, {29, 17}, {115, 23}, false},
       {{98, 64}, {5, 34}, {52, 4}, false}, {{84, 66}, {5, 34}, {132, 23}, true}},
  };
  return FIXED[RIGHT ? 1 : 0][LANGUAGE];
}

Layout arrange(const std::vector<Button> &BUTTONS, Manner MANNER, Point DIAMOND) {
  Layout OUT;
  int FREE = 0;
  for (const Button &B : BUTTONS) {
    Spot S = place(B.PLACE, DIAMOND, FREE);
    // two buttons at one place stand under each other, or side by side at the bottom
    for (const Spot &T : OUT.SPOTS) {
      if (std::fabs(T.AT.X - S.AT.X) >= 1.0f || std::fabs(T.AT.Y - S.AT.Y) >= 1.0f) continue;
      const float DOWN = S.HALF_HEIGHT * 2.0f + 2.0f;
      if (S.AT.Y + DOWN + S.HALF_HEIGHT < HEIGHT) S.AT.Y += DOWN;
      else S.AT.X += S.HALF_WIDTH * 2.0f + 2.0f;
    }
    OUT.SPOTS.push_back(S);
  }
  Search FIND;
  std::vector<size_t> OWNER;
  for (size_t i = 0; i < BUTTONS.size(); i++) {
    if (!BUTTONS[i].WORD_WIDTH) continue;
    std::vector<Choice> LIST;
    const Button &B = BUTTONS[i];
    if (B.FIXED) {
      const float W = static_cast<float>(B.BROKEN ? B.BROKEN_WIDTH : B.WORD_WIDTH), H = static_cast<float>(B.BROKEN ? B.BROKEN_HEIGHT : B.WORD_HEIGHT);
      LIST.push_back({{B.WORD.X, B.WORD.Y, B.WORD.X + W, B.WORD.Y + H}, 0.0f, B.BROKEN});
    } else {
      choices(LIST, OUT.SPOTS[i], B, MANNER, false);
    }
    if (!B.FIXED && B.BROKEN_WIDTH) choices(LIST, OUT.SPOTS[i], BUTTONS[i], MANNER, true);
    std::vector<Choice> KEEP;
    for (Choice C : LIST) {
      // the start button's word is white like a face button's, side by side they would read as one
      if (B.PLACE == Place::Start || B.PLACE == Place::Back) {
        C.APART_X = 14.0f;
        C.APART_Y = 7.0f;
      }
      bool CLEAR = true;
      const float OWN = gap(C.AT, OUT.SPOTS[i]);
      for (size_t j = 0; j < OUT.SPOTS.size() && CLEAR; j++) {
        CLEAR = into(C.AT, OUT.SPOTS[j]) <= 0.0f;
        // a word nearer to another button would be read as that one's
        if (j != i && gap(C.AT, OUT.SPOTS[j]) < OWN + 1.5f) C.COST += 14.0f;
      }
      if (CLEAR) KEEP.push_back(C);
    }
    std::stable_sort(KEEP.begin(), KEEP.end(), [](const Choice &A, const Choice &C) { return A.COST < C.COST; });
    if (KEEP.size() > 90) KEEP.resize(90);
    if (KEEP.empty()) {
      OUT.CLEAN = false;
      if (!LIST.empty()) KEEP.push_back(LIST[0]);
    }
    if (KEEP.empty()) continue;
    FIND.OPEN.push_back(std::move(KEEP));
    OWNER.push_back(i);
  }
  FIND.run(0, 0.0f);
  OUT.COST = FIND.BEST_COST;
  if (FIND.BEST.size() != OWNER.size()) {
    OUT.CLEAN = false;
    FIND.BEST.clear();
    for (const std::vector<Choice> &LIST : FIND.OPEN) FIND.BEST.push_back(&LIST[0]);
  }
  for (size_t i = 0; i < OWNER.size(); i++) {
    OUT.SPOTS[OWNER[i]].WORD = {FIND.BEST[i]->AT.X0, FIND.BEST[i]->AT.Y0};
    OUT.SPOTS[OWNER[i]].BROKEN = FIND.BEST[i]->BROKEN;
  }
  return OUT;
}

fepor_art::Picture draw_panel(const std::vector<Spot> &SPOTS, int SCALE) {
  fepor_art::Picture OUT;
  OUT.WIDTH = WIDTH * SCALE;
  OUT.HEIGHT = HEIGHT * SCALE;
  OUT.PIXELS.resize(static_cast<size_t>(OUT.WIDTH) * OUT.HEIGHT);
  constexpr float CUT = 15.0f;
  for (int y = 0; y < OUT.HEIGHT; y++) {
    for (int x = 0; x < OUT.WIDTH; x++) {
      const float X = (x + 0.5f) / SCALE, Y = (y + 0.5f) / SCALE;
      // how deep the point is inside the frame, whose top left and bottom right corners are cut
      const float CORNER = std::min(X + Y - CUT, (WIDTH - X) + (HEIGHT - Y) - CUT) * 0.7071f;
      const float DEEP = std::min({X, Y, WIDTH - X, HEIGHT - Y, CORNER});
      if (DEEP <= 0.0f) continue;
      const auto bell = [](float V, float W) { return std::exp(-V * V / (W * W)); };
      float SHADE = 0.13f + 0.44f * bell(X - 88.0f, 52.0f);
      float HOLLOW = 0.0f;
      for (const Spot &S : SPOTS) {
        const float DX = std::max(std::fabs(X - S.AT.X) - (S.HALF_WIDTH - S.HALF_HEIGHT), 0.0f), DY = Y - S.AT.Y;
        HOLLOW = std::max(HOLLOW, bell(std::sqrt(DX * DX + DY * DY), S.HALF_HEIGHT * 1.45f));
      }
      SHADE += (0.74f - SHADE) * HOLLOW * 0.8f;
      // the two fine grooves along the top and the bottom
      const float GROOVE = std::min(std::fabs(Y - 5.6f), std::fabs(HEIGHT - 5.6f - Y));
      if (GROOVE < 1.0f && X > 12.0f && X < WIDTH - 12.0f) SHADE *= 0.25f + 0.75f * GROOVE;
      const float LINE = std::clamp(1.35f - DEEP, 0.0f, 1.0f);
      SHADE += (0.74f - SHADE) * LINE;
      SHADE *= std::clamp(DEEP * SCALE, 0.0f, 1.0f);
      OUT.PIXELS[static_cast<size_t>(y) * OUT.WIDTH + x].A = static_cast<unsigned char>(std::clamp(SHADE, 0.0f, 1.0f) * 255.0f + 0.5f);
    }
  }
  return OUT;
}

} // namespace fepor_corner
