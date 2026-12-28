#include "port_button_art.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <map>

namespace fepor_art {
namespace {

struct Vec {
  float X = 0.0f, Y = 0.0f;
};

struct Paint {
  float R = 0.0f, G = 0.0f, B = 0.0f, A = 1.0f;
};

Paint mix(const Paint &A, const Paint &B, float T) {
  T = std::clamp(T, 0.0f, 1.0f);
  return {A.R + (B.R - A.R) * T, A.G + (B.G - A.G) * T, A.B + (B.B - A.B) * T, A.A + (B.A - A.A) * T};
}

constexpr Paint rgb(int HEX, float A = 1.0f) {
  return {(HEX >> 16 & 255) / 255.0f, (HEX >> 8 & 255) / 255.0f, (HEX & 255) / 255.0f, A};
}

// the canvas works in game pixels. a shape is a function that gives the distance to its edge, negative inside
struct Canvas {
  int WIDTH, HEIGHT;
  float SCALE;
  // premultiplied
  std::vector<Paint> PIXELS;

  Canvas(int W, int H, int S) : WIDTH(W * S), HEIGHT(H * S), SCALE(static_cast<float>(S)), PIXELS(static_cast<size_t>(W * S) * (H * S), Paint{0.0f, 0.0f, 0.0f, 0.0f}) {}

  template <typename Shape, typename Fill>
  void fill(const Shape &SHAPE, const Fill &FILL, float SOFT = 0.0f) {
    // half an output pixel of blend on either side, more for a soft shadow
    const float EDGE = std::max(0.5f / SCALE, SOFT);
    // a distance never changes faster than the point moves, so one look at the middle of a block rules out most of them
    constexpr int BLOCK = 8;
    const float REACH = BLOCK * 0.7072f / SCALE + EDGE;
    for (int by = 0; by < HEIGHT; by += BLOCK) {
      for (int bx = 0; bx < WIDTH; bx += BLOCK) {
        const float MIDDLE = SHAPE({(bx + BLOCK * 0.5f) / SCALE, (by + BLOCK * 0.5f) / SCALE});
        if (MIDDLE > REACH) continue;
        const bool FULL = MIDDLE < -REACH;
        for (int y = by; y < std::min(by + BLOCK, HEIGHT); y++) {
          for (int x = bx; x < std::min(bx + BLOCK, WIDTH); x++) {
            const Vec P = {(x + 0.5f) / SCALE, (y + 0.5f) / SCALE};
            const float COVER = FULL ? 1.0f : std::clamp(0.5f - SHAPE(P) / (2.0f * EDGE), 0.0f, 1.0f);
            if (COVER > 0.0f) blend(PIXELS[static_cast<size_t>(y) * WIDTH + x], FILL(P), COVER);
          }
        }
      }
    }
  }

  static void blend(Paint &D, const Paint &C, float COVER) {
    const float A = C.A * COVER;
    D.R = C.R * A + D.R * (1.0f - A);
    D.G = C.G * A + D.G * (1.0f - A);
    D.B = C.B * A + D.B * (1.0f - A);
    D.A = A + D.A * (1.0f - A);
  }
};

auto flat(Paint C) {
  return [C](Vec) { return C; };
}

// the game's light comes from the top left
auto lit(Vec CENTRE, float RADIUS, Paint LIGHT, Paint BODY, Paint SHADE) {
  return [=](Vec P) {
    const float T = ((P.X - CENTRE.X) + (P.Y - CENTRE.Y)) / (RADIUS * 1.4142f);
    return T < 0.0f ? mix(BODY, LIGHT, -T * 1.25f) : mix(BODY, SHADE, T * 1.1f);
  };
}

float length(Vec P) { return std::sqrt(P.X * P.X + P.Y * P.Y); }

auto disc(Vec C, float R) {
  return [=](Vec P) { return length({P.X - C.X, P.Y - C.Y}) - R; };
}

// a box with its own radius on the top and bottom corners
auto box(float X0, float Y0, float X1, float Y1, float TL, float TR, float BR, float BL) {
  return [=](Vec P) {
    const float CX = (X0 + X1) * 0.5f, CY = (Y0 + Y1) * 0.5f;
    const float DX = P.X - CX, DY = P.Y - CY;
    const float R = DX < 0.0f ? (DY < 0.0f ? TL : BL) : (DY < 0.0f ? TR : BR);
    const float QX = std::fabs(DX) - (X1 - X0) * 0.5f + R, QY = std::fabs(DY) - (Y1 - Y0) * 0.5f + R;
    return std::min(std::max(QX, QY), 0.0f) + length({std::max(QX, 0.0f), std::max(QY, 0.0f)}) - R;
  };
}

auto box(float X0, float Y0, float X1, float Y1, float R) { return box(X0, Y0, X1, Y1, R, R, R, R); }

template <typename Shape>
auto grow(const Shape &SHAPE, float BY) {
  return [=](Vec P) { return SHAPE(P) - BY; };
}

template <typename Shape>
auto shift(const Shape &SHAPE, float X, float Y) {
  return [=](Vec P) { return SHAPE({P.X - X, P.Y - Y}); };
}

// a filled polygon
struct Polygon {
  std::vector<Vec> POINTS;
  float operator()(Vec P) const {
    float D = 1e9f;
    bool IN = false;
    for (size_t i = 0, j = POINTS.size() - 1; i < POINTS.size(); j = i++) {
      const Vec A = POINTS[i], B = POINTS[j];
      const Vec E = {B.X - A.X, B.Y - A.Y}, W = {P.X - A.X, P.Y - A.Y};
      const float T = std::clamp((W.X * E.X + W.Y * E.Y) / (E.X * E.X + E.Y * E.Y), 0.0f, 1.0f);
      D = std::min(D, length({W.X - E.X * T, W.Y - E.Y * T}));
      if ((A.Y > P.Y) != (B.Y > P.Y) && P.X < (B.X - A.X) * (P.Y - A.Y) / (B.Y - A.Y) + A.X) IN = !IN;
    }
    return IN ? -D : D;
  }
};

// lines of one width with round ends
struct Strokes {
  struct Line {
    Vec A, B;
  };
  std::vector<Line> LINES;
  float HALF = 0.0f;
  float operator()(Vec P) const {
    float D = 1e9f;
    for (const Line &L : LINES) {
      const Vec E = {L.B.X - L.A.X, L.B.Y - L.A.Y}, W = {P.X - L.A.X, P.Y - L.A.Y};
      const float LL = E.X * E.X + E.Y * E.Y;
      const float T = LL > 0.0f ? std::clamp((W.X * E.X + W.Y * E.Y) / LL, 0.0f, 1.0f) : 0.0f;
      const float X = W.X - E.X * T, Y = W.Y - E.Y * T;
      D = std::min(D, X * X + Y * Y);
    }
    return std::sqrt(D) - HALF;
  }
};

// our own letters as pen paths on a grid 100 high. M starts a line, L goes on straight and Q curves through a control point.
// the number in front is the width
struct Letter {
  int WIDTH;
  const char *PATH;
};

const std::map<char32_t, Letter> &letters() {
  static const std::map<char32_t, Letter> TABLE = {
      {U'A', {72, "M0 100 L36 0 L72 100 M13 66 L59 66"}},
      {U'B', {62, "M0 0 L0 100 L34 100 Q62 100 62 73 Q62 48 34 48 L0 48 M34 48 Q57 48 57 24 Q57 0 32 0 L0 0"}},
      {U'C', {68, "M68 20 Q58 0 37 0 Q0 0 0 50 Q0 100 37 100 Q58 100 68 80"}},
      {U'D', {66, "M0 0 L0 100 L26 100 Q66 100 66 50 Q66 0 26 0 L0 0"}},
      {U'E', {54, "M54 0 L0 0 L0 100 L54 100 M0 48 L46 48"}},
      {U'F', {52, "M52 0 L0 0 L0 100 M0 50 L44 50"}},
      {U'G', {70, "M68 20 Q58 0 37 0 Q0 0 0 50 Q0 100 37 100 Q70 100 70 66 L70 54 L42 54"}},
      {U'H', {62, "M0 0 L0 100 M62 0 L62 100 M0 49 L62 49"}},
      {U'I', {0, "M0 0 L0 100"}},
      {U'J', {46, "M46 0 L46 68 Q46 100 22 100 Q2 100 0 74"}},
      {U'K', {62, "M0 0 L0 100 M60 0 L0 58 M22 38 L62 100"}},
      {U'L', {50, "M0 0 L0 100 L50 100"}},
      {U'M', {80, "M0 100 L0 0 L40 66 L80 0 L80 100"}},
      {U'N', {64, "M0 100 L0 0 L64 100 L64 0"}},
      {U'O', {74, "M37 0 Q0 0 0 50 Q0 100 37 100 Q74 100 74 50 Q74 0 37 0"}},
      {U'P', {60, "M0 100 L0 0 L32 0 Q60 0 60 28 Q60 57 32 57 L0 57"}},
      {U'Q', {74, "M37 0 Q0 0 0 50 Q0 100 37 100 Q74 100 74 50 Q74 0 37 0 M46 72 L74 104"}},
      {U'R', {62, "M0 100 L0 0 L33 0 Q60 0 60 27 Q60 54 33 54 L0 54 M33 54 L62 100"}},
      {U'S', {60, "M57 18 Q50 0 30 0 Q3 0 3 25 Q3 44 30 49 Q60 54 60 76 Q60 100 30 100 Q7 100 0 80"}},
      {U'T', {64, "M0 0 L64 0 M32 0 L32 100"}},
      {U'U', {64, "M0 0 L0 64 Q0 100 32 100 Q64 100 64 64 L64 0"}},
      {U'V', {68, "M0 0 L34 100 L68 0"}},
      {U'W', {96, "M0 0 L24 100 L48 14 L72 100 L96 0"}},
      {U'X', {66, "M0 0 L66 100 M66 0 L0 100"}},
      {U'Y', {66, "M0 0 L33 52 L66 0 M33 52 L33 100"}},
      {U'Z', {62, "M0 0 L62 0 L0 100 L62 100"}},
      {U'0', {62, "M31 0 Q0 0 0 50 Q0 100 31 100 Q62 100 62 50 Q62 0 31 0"}},
      {U'1', {26, "M0 20 L26 0 L26 100"}},
      {U'2', {60, "M2 26 Q4 0 30 0 Q58 0 58 27 Q58 46 34 66 L0 100 L60 100"}},
      {U'3', {60, "M3 18 Q10 0 30 0 Q56 0 56 24 Q56 47 26 47 Q60 47 60 73 Q60 100 29 100 Q6 100 0 80"}},
      {U'4', {66, "M50 100 L50 0 L0 70 L66 70"}},
      {U'5', {60, "M54 0 L9 0 L5 46 Q16 37 31 37 Q60 37 60 68 Q60 100 29 100 Q6 100 0 82"}},
      {U'6', {62, "M54 12 Q46 0 33 0 Q0 0 0 58 Q0 100 32 100 Q62 100 62 69 Q62 40 33 40 Q8 40 1 62"}},
      {U'7', {58, "M0 0 L58 0 L20 100"}},
      {U'8', {62, "M31 47 Q5 47 5 24 Q5 0 31 0 Q57 0 57 24 Q57 47 31 47 Q0 47 0 74 Q0 100 31 100 Q62 100 62 74 Q62 47 31 47"}},
      {U'9', {62, "M8 88 Q16 100 29 100 Q62 100 62 42 Q62 0 30 0 Q0 0 0 31 Q0 60 29 60 Q54 60 61 38"}},
      {U'-', {44, "M0 52 L44 52"}},
      {U'+', {60, "M0 52 L60 52 M30 22 L30 82"}},
      {U'=', {54, "M0 36 L54 36 M0 66 L54 66"}},
      {U'[', {26, "M26 -4 L0 -4 L0 104 L26 104"}},
      {U']', {26, "M0 -4 L26 -4 L26 104 L0 104"}},
      {U'\\', {46, "M0 0 L46 100"}},
      {U'/', {46, "M46 0 L0 100"}},
      {U';', {8, "M4 34 L4 36 M6 88 L0 112"}},
      {U':', {8, "M4 34 L4 36 M4 88 L4 90"}},
      {U'\'', {0, "M0 0 L0 30"}},
      {U'"', {24, "M0 0 L0 30 M24 0 L24 30"}},
      {U',', {8, "M6 92 L0 116"}},
      {U'.', {4, "M2 97 L2 99"}},
      {U'`', {20, "M0 0 L20 22"}},
      {U'^', {44, "M0 34 L22 0 L44 34"}},
      {U'~', {60, "M0 58 Q4 40 18 42 Q28 44 36 54 Q46 62 60 44"}},
      {U'*', {48, "M24 6 L24 58 M2 18 L46 46 M46 18 L2 46"}},
      {U'<', {48, "M48 20 L0 52 L48 84"}},
      {U'>', {48, "M0 20 L48 52 L0 84"}},
      {U'#', {64, "M22 0 L12 100 M52 0 L42 100 M4 32 L64 32 M0 68 L60 68"}},
      {U'!', {4, "M2 0 L2 66 M2 97 L2 99"}},
      {U'?', {52, "M0 24 Q2 0 26 0 Q52 0 52 24 Q52 40 36 50 Q25 57 25 70 M25 97 L25 99"}},
      {U'$', {60, "M57 22 Q50 8 30 8 Q3 8 3 29 Q3 45 30 49 Q60 54 60 72 Q60 92 30 92 Q7 92 0 76 M30 -6 L30 106"}},
      {U'(', {22, "M22 -4 Q0 16 0 50 Q0 84 22 104"}},
      {U')', {22, "M0 -4 Q22 16 22 50 Q22 84 0 104"}},
      {U'ß', {58, "M0 100 L0 28 Q0 0 28 0 Q52 0 52 22 Q52 40 28 46 Q58 48 58 74 Q58 100 24 100"}},
      {U'§', {44, "M42 14 Q36 0 22 0 Q2 0 2 17 Q2 30 22 36 Q44 44 44 58 Q44 70 26 74 M20 34 Q0 40 0 54 Q0 64 20 72 Q42 80 42 90 Q42 108 22 108 Q8 108 2 94"}},
      {U'°', {30, "M15 0 Q0 0 0 15 Q0 30 15 30 Q30 30 30 15 Q30 0 15 0"}},
  };
  return TABLE;
}

// a letter with a mark is the letter a little lower and the mark above it
struct Marked {
  char32_t BASE;
  const char *MARK;
};

const std::map<char32_t, Marked> &marked() {
  static const char *const DOTS = "M-16 -18 L-16 -17 M16 -18 L16 -17";
  static const char *const ACUTE = "M-6 -12 L10 -28";
  static const char *const GRAVE = "M6 -12 L-10 -28";
  static const char *const HAT = "M-15 -12 L0 -28 L15 -12";
  static const char *const TILDE = "M-18 -14 Q-12 -26 0 -20 Q12 -14 18 -26";
  static const char *const RING = "M0 -30 Q-11 -30 -11 -20 Q-11 -10 0 -10 Q11 -10 11 -20 Q11 -30 0 -30";
  static const char *const TAIL = "M0 100 L-2 112 Q14 112 10 124 Q6 130 -8 126";
  static const std::map<char32_t, Marked> TABLE = {
      {U'Ä', {U'A', DOTS}}, {U'Ö', {U'O', DOTS}}, {U'Ü', {U'U', DOTS}}, {U'É', {U'E', ACUTE}}, {U'È', {U'E', GRAVE}},
      {U'À', {U'A', GRAVE}}, {U'Ù', {U'U', GRAVE}}, {U'Ì', {U'I', GRAVE}}, {U'Ò', {U'O', GRAVE}}, {U'Ñ', {U'N', TILDE}},
      {U'Ç', {U'C', TAIL}}, {U'Å', {U'A', RING}}, {U'Ê', {U'E', HAT}},
  };
  return TABLE;
}

std::u32string decode(const std::string &TEXT) {
  std::u32string OUT;
  for (size_t i = 0; i < TEXT.size();) {
    const unsigned char C = TEXT[i];
    const int MORE = C >= 0xf0 ? 3 : C >= 0xe0 ? 2 : C >= 0xc0 ? 1 : 0;
    char32_t V = MORE == 3 ? C & 7 : MORE == 2 ? C & 15 : MORE == 1 ? C & 31 : C;
    for (int j = 1; j <= MORE && i + j < TEXT.size(); j++) V = V << 6 | (static_cast<unsigned char>(TEXT[i + j]) & 63);
    OUT.push_back(V);
    i += MORE + 1;
  }
  return OUT;
}

struct Text {
  std::vector<Strokes::Line> LINES;
  float WIDTH = 0.0f;
};

void add_path(Text &OUT, const char *PATH, float X, float SQUASH) {
  Vec PEN;
  const auto number = [&PATH] {
    char *END;
    const float V = std::strtof(PATH, &END);
    PATH = END;
    return V;
  };
  while (*PATH) {
    const char OP = *PATH++;
    if (OP == ' ') continue;
    const float A = number(), B = number();
    if (OP == 'M') {
      PEN = {X + A, B * SQUASH};
    } else if (OP == 'L') {
      const Vec TO = {X + A, B * SQUASH};
      OUT.LINES.push_back({PEN, TO});
      PEN = TO;
    } else {
      const Vec MID = {X + A, B * SQUASH};
      const float C = number(), D = number();
      const Vec TO = {X + C, D * SQUASH};
      Vec LAST = PEN;
      constexpr int STEPS = 10;
      for (int i = 1; i <= STEPS; i++) {
        const float T = static_cast<float>(i) / STEPS, U = 1.0f - T;
        const Vec AT = {U * U * PEN.X + 2 * U * T * MID.X + T * T * TO.X, U * U * PEN.Y + 2 * U * T * MID.Y + T * T * TO.Y};
        OUT.LINES.push_back({LAST, AT});
        LAST = AT;
      }
      PEN = TO;
    }
  }
}

// on the 100 high grid
Text layout(const std::string &TEXT, float GAP) {
  Text OUT;
  float X = 0.0f;
  bool FIRST = true;
  for (const char32_t C : decode(TEXT)) {
    if (C == U' ') {
      X += 34.0f;
      continue;
    }
    if (!FIRST) X += GAP;
    FIRST = false;
    const auto MARK = marked().find(C);
    const auto SHAPE = letters().find(MARK == marked().end() ? C : MARK->second.BASE);
    if (SHAPE == letters().end()) continue;
    add_path(OUT, SHAPE->second.PATH, X, 1.0f);
    if (MARK != marked().end()) add_path(OUT, MARK->second.MARK, X + SHAPE->second.WIDTH * 0.5f, 1.0f);
    X += SHAPE->second.WIDTH;
  }
  OUT.WIDTH = X;
  return OUT;
}

// TEXT centred on a point, HIGH tall and squeezed when it is wider than WIDE. WEIGHT is the pen against the height
Strokes write(const std::string &TEXT, Vec CENTRE, float HIGH, float WIDE, float WEIGHT) {
  const Text T = layout(TEXT, 34.0f);
  const float PEN = HIGH * WEIGHT;
  const float TALL = HIGH - PEN;
  const float SY = TALL / 100.0f;
  const float SX = T.WIDTH > 0.0f ? std::min(SY, (WIDE - PEN) / T.WIDTH) : SY;
  Strokes OUT;
  // a squeezed letter takes a thinner pen, or its bars close up
  OUT.HALF = PEN * 0.5f * std::clamp(0.45f + 0.55f * SX / SY, 0.5f, 1.0f);
  const float LEFT = CENTRE.X - T.WIDTH * SX * 0.5f, TOP = CENTRE.Y - TALL * 0.5f;
  for (const Strokes::Line &L : T.LINES) {
    OUT.LINES.push_back({{LEFT + L.A.X * SX, TOP + L.A.Y * SY}, {LEFT + L.B.X * SX, TOP + L.B.Y * SY}});
  }
  return OUT;
}

struct Palette {
  Paint LIGHT, BODY, SHADE, RIM, INK, INK_EDGE;
};

Palette palette(Look LOOK) {
  switch (LOOK) {
  case Look::Green:
    return {rgb(0x8ef0b4), rgb(0x2fc84a), rgb(0x128a16), rgb(0x05400c), rgb(0xd8ffe0), rgb(0x04380c)};
  case Look::Red:
    return {rgb(0xffb070), rgb(0xe03c24), rgb(0x9c0a08), rgb(0x4a0404), rgb(0xffe6cc), rgb(0x4c0404)};
  case Look::Blue:
    return {rgb(0x9cd4ff), rgb(0x2f7ce8), rgb(0x1040a8), rgb(0x051c54), rgb(0xe0f2ff), rgb(0x051c58)};
  case Look::Amber:
    return {rgb(0xfff4a0), rgb(0xf0b81c), rgb(0xb87404), rgb(0x4e3000), rgb(0xfffbe0), rgb(0x503000)};
  case Look::Dark:
    return {rgb(0x7c8496), rgb(0x3c414e), rgb(0x20232c), rgb(0x0c0d12), rgb(0xf0f2f6), rgb(0x101218)};
  case Look::Silver:
    break;
  }
  return {rgb(0xffffff), rgb(0xd4d8d8), rgb(0x8c9094), rgb(0x24262a), rgb(0x3c3e44), rgb(0xf4f6f6)};
}

constexpr float OUTLINE = 0.85f;

// what every raised shape has: a shadow to the bottom right, a dark outline, the lit body and a thin light on its top left edge
template <typename Shape>
void raised(Canvas &C, const Shape &SHAPE, Vec CENTRE, float RADIUS, const Palette &P) {
  C.fill(shift(SHAPE, 0.9f, 1.0f), flat(rgb(0x000000, 0.75f)), 0.55f);
  C.fill(SHAPE, flat(P.RIM));
  const auto BODY = grow(SHAPE, -OUTLINE);
  C.fill(BODY, lit(CENTRE, RADIUS, P.LIGHT, P.BODY, P.SHADE));
  const auto EDGE = [=](Vec V) { return std::max(BODY(V), -(grow(SHAPE, -OUTLINE - 0.8f))(V)); };
  const Paint LIGHT = P.LIGHT;
  C.fill(EDGE, [=](Vec V) {
    const float T = -((V.X - CENTRE.X) + (V.Y - CENTRE.Y)) / (RADIUS * 1.4142f);
    Paint OUT = LIGHT;
    OUT.A = std::clamp(T * 1.1f, 0.0f, 0.85f);
    return OUT;
  });
}

void ink(Canvas &C, const Strokes &S, const Palette &P, float EDGE) {
  if (EDGE > 0.0f) C.fill(grow(S, EDGE), flat(P.INK_EDGE));
  C.fill(S, flat(P.INK));
}

Strokes ring(Vec AT, float R, float HALF) {
  Strokes S;
  S.HALF = HALF;
  constexpr int STEPS = 40;
  for (int i = 0; i < STEPS; i++) {
    const float A = i * 6.2831853f / STEPS, B = (i + 1) * 6.2831853f / STEPS;
    S.LINES.push_back({{AT.X + R * std::cos(A), AT.Y + R * std::sin(A)}, {AT.X + R * std::cos(B), AT.Y + R * std::sin(B)}});
  }
  return S;
}

Strokes sign_strokes(Sign SIGN, Vec AT, float R) {
  Strokes S;
  S.HALF = R * 0.17f;
  const auto line = [&](float AX, float AY, float BX, float BY) {
    S.LINES.push_back({{AT.X + AX * R, AT.Y + AY * R}, {AT.X + BX * R, AT.Y + BY * R}});
  };
  switch (SIGN) {
  case Sign::Cross:
    line(-0.72f, -0.72f, 0.72f, 0.72f);
    line(0.72f, -0.72f, -0.72f, 0.72f);
    break;
  case Sign::Circle:
    return ring(AT, R * 0.86f, R * 0.17f);
  case Sign::Square:
    line(-0.74f, -0.74f, 0.74f, -0.74f);
    line(0.74f, -0.74f, 0.74f, 0.74f);
    line(0.74f, 0.74f, -0.74f, 0.74f);
    line(-0.74f, 0.74f, -0.74f, -0.74f);
    break;
  case Sign::Triangle:
    line(0.0f, -0.98f, 0.92f, 0.6f);
    line(0.92f, 0.6f, -0.92f, 0.6f);
    line(-0.92f, 0.6f, 0.0f, -0.98f);
    break;
  case Sign::Options:
  case Sign::Lines:
    line(-0.8f, -0.6f, 0.8f, -0.6f);
    line(-0.8f, 0.0f, 0.8f, 0.0f);
    line(-0.8f, 0.6f, 0.8f, 0.6f);
    break;
  case Sign::Windows:
    S.HALF = R * 0.13f;
    line(-0.85f, -0.75f, 0.35f, -0.75f);
    line(0.35f, -0.75f, 0.35f, -0.35f);
    line(-0.85f, -0.75f, -0.85f, 0.25f);
    line(-0.85f, 0.25f, -0.4f, 0.25f);
    line(-0.35f, -0.3f, 0.85f, -0.3f);
    line(0.85f, -0.3f, 0.85f, 0.75f);
    line(0.85f, 0.75f, -0.35f, 0.75f);
    line(-0.35f, 0.75f, -0.35f, -0.3f);
    break;
  case Sign::Plus:
    S.HALF = R * 0.22f;
    line(-0.75f, 0.0f, 0.75f, 0.0f);
    line(0.0f, -0.75f, 0.0f, 0.75f);
    break;
  case Sign::Minus:
    S.HALF = R * 0.22f;
    line(-0.75f, 0.0f, 0.75f, 0.0f);
    break;
  case Sign::Share:
    line(0.0f, -0.9f, 0.0f, -0.15f);
    line(-0.8f, -0.55f, -0.35f, 0.1f);
    line(0.8f, -0.55f, 0.35f, 0.1f);
    break;
  case Sign::None:
    break;
  }
  return S;
}

Paint sign_colour(Sign SIGN) {
  switch (SIGN) {
  case Sign::Cross:
    return rgb(0x8cbcff);
  case Sign::Circle:
    return rgb(0xff7468);
  case Sign::Square:
    return rgb(0xff9cdc);
  case Sign::Triangle:
    return rgb(0x5ce8b4);
  default:
    return rgb(0xf4f6f8);
  }
}

Polygon arrow(Vec TIP, int DIRECTION, float LONG, float HALF) {
  const float DX = DIRECTION == ARROW_LEFT ? 1.0f : DIRECTION == ARROW_RIGHT ? -1.0f : 0.0f;
  const float DY = DIRECTION == ARROW_UP ? 1.0f : DIRECTION == ARROW_DOWN ? -1.0f : 0.0f;
  const Vec BACK = {TIP.X + DX * LONG, TIP.Y + DY * LONG};
  return {{TIP, {BACK.X + DY * HALF, BACK.Y + DX * HALF}, {BACK.X - DY * HALF, BACK.Y - DX * HALF}}};
}

constexpr int DIRECTIONS[] = {ARROW_UP, ARROW_DOWN, ARROW_LEFT, ARROW_RIGHT};
const Vec STEP[] = {{0.0f, -1.0f}, {0.0f, 1.0f}, {-1.0f, 0.0f}, {1.0f, 0.0f}};

const Paint LIT = rgb(0xfff030);

void draw_face(Canvas &C, const Icon &I, Vec AT, float R) {
  const Palette P = palette(I.LOOK);
  raised(C, disc(AT, R), AT, R, P);
  if (I.SIGN != Sign::None) {
    const Strokes S = sign_strokes(I.SIGN, {AT.X, AT.Y + (I.SIGN == Sign::Triangle ? R * 0.05f : 0.0f)}, R * 0.56f);
    C.fill(grow(S, R * 0.07f), flat(rgb(0x0c0e14)));
    C.fill(S, flat(sign_colour(I.SIGN)));
    return;
  }
  const bool SILVER = I.LOOK == Look::Silver;
  const size_t COUNT = decode(I.TEXT).size();
  const float HIGH = R * (COUNT > 1 ? 0.92f : 1.24f);
  ink(C, write(I.TEXT, AT, HIGH, R * 1.42f, SILVER ? 0.19f : 0.17f), P, SILVER ? 0.0f : R * 0.105f);
}

void draw_shoulder(Canvas &C, const Icon &I, Vec AT, float WIDE) {
  const Palette P = palette(Look::Silver);
  const float W = WIDE * 0.5f;
  const float LEFT = AT.X - W, RIGHT = AT.X + W;
  const bool TRIGGER = I.KIND == Kind::Trigger;
  const float TOP = AT.Y - (TRIGGER ? 10.2f : 7.6f), BOTTOM = AT.Y + (TRIGGER ? 8.6f : 7.0f);
  const float BIG = TRIGGER ? std::min(10.5f, W * 1.05f) : 7.0f, TIP = 2.2f, FOOT = TRIGGER ? 4.2f : 2.6f;
  // a trigger is taller than a bumper with a round back, both slope to the outer side
  const auto SHAPE = box(LEFT, TOP, RIGHT, BOTTOM, I.RIGHT ? TIP + 1.0f : BIG, I.RIGHT ? BIG : TIP + 1.0f, FOOT, FOOT);
  raised(C, SHAPE, AT, std::max(W * 0.85f, 9.0f), P);
  const float HIGH = WIDE > 26.0f ? 10.6f : 9.2f;
  ink(C, write(I.TEXT, {AT.X, (TOP + BOTTOM) * 0.5f + (TRIGGER ? 0.8f : 0.0f)}, HIGH, WIDE - 6.0f, 0.19f), P, 0.0f);
}

void draw_small(Canvas &C, const Icon &I, Vec AT, float R) {
  Palette P = palette(I.LOOK);
  const float S = R * 0.84f;
  if (I.SIGN == Sign::Options) {
    const float W = R * 1.02f, H = R * 0.72f;
    raised(C, box(AT.X - W, AT.Y - H, AT.X + W, AT.Y + H, H), AT, S, P);
    C.fill(sign_strokes(I.SIGN, AT, S * 0.52f), flat(P.INK));
    return;
  }
  raised(C, disc(AT, S), AT, S, P);
  C.fill(sign_strokes(I.SIGN, AT, S * 0.58f), flat(P.INK));
}

// the game's own stick is a dark collar with a silver cap in rings and yellow arrows on the collar
void draw_stick(Canvas &C, const Icon &I, Vec AT, float R) {
  Palette COLLAR = palette(Look::Silver);
  COLLAR.LIGHT = rgb(0xa8acae);
  COLLAR.BODY = rgb(0x74787a);
  COLLAR.SHADE = rgb(0x46494c);
  raised(C, disc(AT, R), AT, R, COLLAR);
  const bool ARROWED = (I.ARROWS & 15) != 0;
  const float CAP = R * (ARROWED ? 0.62f : 0.72f);
  C.fill(disc(AT, CAP + 0.7f), flat(rgb(0x2a2c30)));
  C.fill(disc(AT, CAP), lit(AT, CAP, rgb(0xffffff), rgb(0xccd2d2), rgb(0x94999c)));
  if (!I.TEXT.empty()) {
    C.fill(write(I.TEXT, AT, CAP * 1.18f, CAP * 1.4f, 0.21f), flat(rgb(0x34363c)));
  } else {
    C.fill(ring(AT, CAP * 0.55f, 0.35f), flat(rgb(0x6c7074)));
  }
  for (int i = 0; i < 4; i++) {
    if (!(I.ARROWS & DIRECTIONS[i])) continue;
    const Polygon A = arrow({AT.X + STEP[i].X * (R + 0.7f), AT.Y + STEP[i].Y * (R + 0.7f)}, DIRECTIONS[i], R * 0.34f, R * 0.36f);
    C.fill(grow(A, R * 0.09f), flat(rgb(0x18191c)));
    C.fill(A, flat(LIT));
  }
}

void draw_dpad(Canvas &C, const Icon &I, Vec AT, float R) {
  const Palette P = palette(Look::Silver);
  const float ARM = R * 0.36f, OUT = R * 1.02f;
  const auto WIDE = box(AT.X - OUT, AT.Y - ARM, AT.X + OUT, AT.Y + ARM, R * 0.12f);
  const auto TALL = box(AT.X - ARM, AT.Y - OUT, AT.X + ARM, AT.Y + OUT, R * 0.12f);
  const auto CROSS = [=](Vec V) { return std::min(WIDE(V), TALL(V)); };
  raised(C, CROSS, AT, R, P);
  const bool SOME = I.ARROWS != 0 && I.ARROWS != 15;
  for (int i = 0; i < 4; i++) {
    const bool ON = SOME && (I.ARROWS & DIRECTIONS[i]);
    const Polygon A = arrow({AT.X + STEP[i].X * R * 0.82f, AT.Y + STEP[i].Y * R * 0.82f}, DIRECTIONS[i], R * 0.34f, R * 0.2f);
    if (ON) {
      C.fill(grow(A, R * 0.08f), flat(rgb(0x18191c)));
      C.fill(A, flat(LIT));
    } else {
      C.fill(A, flat(rgb(0x55585e)));
    }
  }
}

void draw_key(Canvas &C, const Icon &I, Vec AT, float W, float H) {
  // the skirt of the cap, and the lighter top face a little above its middle
  Palette P = palette(Look::Silver);
  P.LIGHT = rgb(0xc8c6be);
  P.BODY = rgb(0xa29f96);
  P.SHADE = rgb(0x6e6b64);
  const float ROUND = H * 0.17f, SIDE = H * 0.095f;
  raised(C, box(AT.X - W * 0.5f, AT.Y - H * 0.5f, AT.X + W * 0.5f, AT.Y + H * 0.5f, ROUND), AT, H * 0.6f, P);
  const float X0 = AT.X - W * 0.5f + OUTLINE + SIDE, X1 = AT.X + W * 0.5f - OUTLINE - SIDE;
  const float Y0 = AT.Y - H * 0.5f + OUTLINE + SIDE * 0.35f, Y1 = AT.Y + H * 0.5f - OUTLINE - SIDE * 1.7f;
  const Vec MID = {(X0 + X1) * 0.5f, (Y0 + Y1) * 0.5f};
  C.fill(box(X0, Y0, X1, Y1, ROUND * 0.8f), lit(MID, H * 0.5f, rgb(0xffffff), rgb(0xf3f1ea), rgb(0xd6d3c8)));
  const Paint DARK = rgb(0x26272c);
  if (I.ARROWS) {
    // several arrows share the cap: a small picture shows them instead of four caps
    const bool ONE = (I.ARROWS & (I.ARROWS - 1)) == 0;
    for (int i = 0; i < 4; i++) {
      if (!(I.ARROWS & DIRECTIONS[i])) continue;
      if (!ONE) {
        const float OUT = H * 0.3f;
        C.fill(arrow({MID.X + STEP[i].X * OUT, MID.Y + STEP[i].Y * OUT}, DIRECTIONS[i], H * 0.18f, H * 0.14f), flat(DARK));
        continue;
      }
      const float L = H * 0.36f;
      const Polygon A = arrow({MID.X + STEP[i].X * L * 0.5f, MID.Y + STEP[i].Y * L * 0.5f}, DIRECTIONS[i], L, H * 0.24f);
      C.fill(grow(A, H * 0.02f), flat(DARK));
    }
    return;
  }
  const float ROOM = X1 - X0 - H * 0.03f, FACE = Y1 - Y0;
  const size_t BREAK = I.TEXT.find('\n');
  if (BREAK != std::string::npos) {
    const float HIGH = FACE * 0.38f;
    C.fill(write(I.TEXT.substr(0, BREAK), {MID.X, MID.Y - FACE * 0.225f}, HIGH, ROOM, 0.17f), flat(DARK));
    C.fill(write(I.TEXT.substr(BREAK + 1), {MID.X, MID.Y + FACE * 0.225f}, HIGH, ROOM, 0.17f), flat(DARK));
    return;
  }
  const size_t COUNT = decode(I.TEXT).size();
  const float HIGH = FACE * (COUNT <= 1 ? 0.68f : COUNT <= 3 ? 0.52f : 0.5f);
  C.fill(write(I.TEXT, MID, HIGH, ROOM, COUNT <= 1 ? 0.18f : 0.17f), flat(DARK));
}

void draw_mouse(Canvas &C, const Icon &I, Vec AT, float R) {
  const Palette P = palette(Look::Silver);
  const float W = R * 0.72f;
  const auto BODY = box(AT.X - W, AT.Y - R, AT.X + W, AT.Y + R, W * 0.98f);
  raised(C, BODY, AT, R, P);
  const float SPLIT = AT.Y - R * 0.12f;
  const auto half = [&](bool RIGHT) {
    return [=](Vec V) {
      return std::max({grow(BODY, -OUTLINE)(V), V.Y - SPLIT, RIGHT ? AT.X - V.X : V.X - AT.X});
    };
  };
  const Paint ON = rgb(0xffa81c);
  if (I.ARROWS == 1) C.fill(half(false), flat(ON));
  if (I.ARROWS == 3) C.fill(half(true), flat(ON));
  Strokes LINES;
  LINES.HALF = 0.4f;
  LINES.LINES = {{{AT.X, AT.Y - R + OUTLINE}, {AT.X, SPLIT}}, {{AT.X - W + OUTLINE, SPLIT}, {AT.X + W - OUTLINE, SPLIT}}};
  C.fill(LINES, flat(P.RIM));
  const auto WHEEL = box(AT.X - 1.5f, AT.Y - R * 0.72f, AT.X + 1.5f, AT.Y - R * 0.26f, 1.4f);
  C.fill(grow(WHEEL, 0.5f), flat(P.RIM));
  C.fill(WHEEL, flat(I.ARROWS == 2 ? ON : rgb(0xf4f6f6)));
  if (I.ARROWS >= 4) C.fill(write(I.ARROWS == 4 ? "4" : "5", {AT.X, AT.Y + R * 0.42f}, R * 0.72f, W, 0.18f), flat(P.INK));
}

void draw_plate(Canvas &C, const Icon &I, Vec AT, float W) {
  const Palette P = palette(Look::Silver);
  raised(C, box(AT.X - W * 0.5f, AT.Y - 7.5f, AT.X + W * 0.5f, AT.Y + 7.5f, 5.0f), AT, 10.0f, P);
  ink(C, write(I.TEXT, AT, 9.0f, W - 5.0f, 0.18f), P, 0.0f);
}

void draw_icon(Canvas &C, const Icon &I, Vec AT, float R, int CELLS) {
  const bool FULL = R > 8.0f;
  const float WIDE = FULL && CELLS == 2 ? 39.0f : R * 2.12f;
  switch (I.KIND) {
  case Kind::None:
    break;
  case Kind::Face:
    draw_face(C, I, AT, R);
    break;
  case Kind::Bumper:
  case Kind::Trigger:
    if (FULL) {
      draw_shoulder(C, I, AT, WIDE);
    } else {
      draw_face(C, {Kind::Face, Look::Silver, Sign::None, I.TEXT}, AT, R);
    }
    break;
  case Kind::Small:
    draw_small(C, I, AT, R);
    break;
  case Kind::Stick:
    draw_stick(C, I, AT, R);
    break;
  case Kind::Dpad:
    draw_dpad(C, I, AT, R);
    break;
  case Kind::Key: {
    // a name of one letter keeps the square cap in a wide slot
    const bool LONG = CELLS == 2 && FULL && !I.ARROWS && decode(I.TEXT).size() > 2;
    draw_key(C, I, AT, LONG ? 34.0f : R * 2.06f, R * 2.0f);
    break;
  }
  case Kind::Mouse:
    draw_mouse(C, I, AT, R);
    break;
  case Kind::Plate:
    draw_plate(C, I, AT, WIDE);
    break;
  }
}

Picture finish(const Canvas &C) {
  Picture OUT;
  OUT.WIDTH = C.WIDTH;
  OUT.HEIGHT = C.HEIGHT;
  OUT.PIXELS.resize(C.PIXELS.size());
  const auto byte = [](float V) { return static_cast<unsigned char>(std::clamp(V, 0.0f, 1.0f) * 255.0f + 0.5f); };
  for (size_t i = 0; i < C.PIXELS.size(); i++) {
    const Paint &P = C.PIXELS[i];
    if (P.A <= 0.0f) continue;
    OUT.PIXELS[i] = {byte(P.R / P.A), byte(P.G / P.A), byte(P.B / P.A), byte(P.A)};
  }
  return OUT;
}

// --- the title's lettering ---

// strokes of a broad pen: as wide across as THIN / SQUEEZE and THIN high. the lines are kept in a space squeezed in x, where the
// pen is round
struct Pen {
  Strokes LINES;
  float SQUEEZE = 1.0f;
  float squeezed(Vec P) const { return LINES({P.X * SQUEEZE, P.Y}); }
  float operator()(Vec P) const {
    const float D = squeezed(P);
    if (SQUEEZE == 1.0f) return D;
    constexpr float H = 0.05f;
    const float GX = (squeezed({P.X + H, P.Y}) - D) / H, GY = (squeezed({P.X, P.Y + H}) - D) / H;
    return D / std::clamp(length({GX, GY}), SQUEEZE, 1.0f);
  }
  void line(Vec A, Vec B) { LINES.LINES.push_back({{A.X * SQUEEZE, A.Y}, {B.X * SQUEEZE, B.Y}}); }
};

Pen pen(TitleStyle STYLE, float THIN) {
  Pen OUT;
  OUT.SQUEEZE = STYLE == TitleStyle::Pen ? 0.52f : 1.0f;
  OUT.LINES.HALF = (STYLE == TitleStyle::Pen ? THIN : THIN * 1.35f) * 0.5f;
  return OUT;
}

void add_lines(Pen &TO, const Strokes &FROM) {
  for (const Strokes::Line &L : FROM.LINES) TO.line(L.A, L.B);
}

// a word between TOP and BOTTOM from X on. the open ends of straight strokes get the short feet the title's letters have
float add_word(Pen &TO, const std::string &TEXT, float X, float TOP, float BOTTOM, float NARROW, bool FEET) {
  const Text T = layout(TEXT, FEET ? 50.0f : 30.0f);
  const float INSET = TO.LINES.HALF, SY = (BOTTOM - TOP - 2.0f * INSET) / 100.0f, SX = SY * NARROW;
  const auto place = [&](Vec P) { return Vec{X + P.X * SX, TOP + INSET + P.Y * SY}; };
  for (const Strokes::Line &L : T.LINES) TO.line(place(L.A), place(L.B));
  if (!FEET) return X + T.WIDTH * SX;
  const float FOOT = 1.9f;
  for (const Strokes::Line &L : T.LINES) {
    for (int i = 0; i < 2; i++) {
      const Vec END = i ? L.B : L.A, OTHER = i ? L.A : L.B;
      int USES = 0;
      for (const Strokes::Line &M : T.LINES) {
        for (const Vec &V : {M.A, M.B}) USES += std::fabs(V.X - END.X) < 0.5f && std::fabs(V.Y - END.Y) < 0.5f;
      }
      if (USES != 1) continue;
      const Vec AT = place(END);
      const float DX = std::fabs(OTHER.X - END.X), DY = std::fabs(OTHER.Y - END.Y);
      if (DY > DX * 1.5f && (END.Y < 2.0f || END.Y > 98.0f)) {
        TO.line({AT.X - FOOT, AT.Y}, {AT.X + FOOT, AT.Y});
      } else if (DX > DY * 4.0f && END.Y < 2.0f) {
        TO.line(AT, {AT.X, AT.Y + FOOT});
      } else if (DX > DY * 4.0f && END.Y > 98.0f) {
        TO.line(AT, {AT.X, AT.Y - FOOT});
      }
    }
  }
  return X + T.WIDTH * SX;
}

} // namespace

const TitleInk &title_ink(int LANGUAGE) {
  static const TitleInk INKS[] = {
      {{{0.0f, {123, 222, 208, 255}}, {0.25f, {220, 245, 238, 255}}, {0.6f, {139, 209, 224, 255}}, {0.8f, {72, 170, 230, 255}}, {1.0f, {98, 182, 224, 255}}},
       8.0f, 30.0f, 30.5f, 87, 91},
      {{{0.0f, {180, 255, 246, 255}}, {0.42f, {255, 255, 255, 255}}, {0.58f, {235, 248, 255, 255}}, {0.68f, {140, 218, 255, 255}}, {0.9f, {65, 172, 246, 255}}},
       9.0f, 31.0f, 31.0f, 111, 120},
      {{{0.0f, {164, 255, 246, 255}}, {0.55f, {246, 255, 255, 255}}, {0.64f, {165, 222, 246, 255}}, {0.75f, {90, 172, 224, 255}}, {1.0f, {80, 165, 222, 255}}},
       8.0f, 30.0f, 29.4f, 179, 183},
      {{{0.0f, {185, 255, 246, 255}}, {0.3f, {255, 255, 255, 255}}, {0.48f, {182, 230, 255, 255}}, {0.66f, {148, 222, 255, 255}}, {0.86f, {65, 172, 246, 255}}},
       9.0f, 31.0f, 32.0f, 81, 90},
      {{{0.0f, {200, 255, 246, 255}}, {0.22f, {246, 255, 255, 255}}, {0.5f, {156, 230, 255, 255}}, {0.72f, {123, 213, 255, 255}}, {0.88f, {60, 174, 246, 255}}},
       9.0f, 31.0f, 31.4f, 86, 91},
  };
  return INKS[std::clamp(LANGUAGE, 0, 4)];
}

Picture draw_title(const Icon &ICON, TitleStyle STYLE, const TitleInk &INK, int SCALE) {
  constexpr float SIDE = TITLE_SIDE;
  const float CAP_TOP = INK.TOP, BASE_LINE = INK.BASE;
  const float HIGH = BASE_LINE - CAP_TOP, R = HIGH * 0.5f;
  const bool WORD = ICON.KIND == Kind::Key || (ICON.SIGN == Sign::None && ICON.KIND != Kind::Dpad);
  Pen SIGN = pen(STYLE, 2.1f);
  float WIDTH = HIGH;
  std::function<float(Vec)> BODY;
  // the gradient goes down with a button that stands lower than the capitals
  const float DOWN = WORD ? 0.0f : INK.LINE + 0.7f - BASE_LINE;
  if (WORD) {
    // the word alone in the letters' pen, or smaller in the outline of a key
    std::string TEXT = ICON.TEXT;
    std::replace(TEXT.begin(), TEXT.end(), '\n', ' ');
    if (STYLE == TitleStyle::Pen) {
      WIDTH = add_word(SIGN, TEXT, SIDE + 2.0f, CAP_TOP, BASE_LINE, 0.86f, true) - SIDE + 3.0f;
    } else {
      SIGN.LINES.HALF = 1.15f;
      const float END = add_word(SIGN, TEXT, SIDE + 6.6f, CAP_TOP + 5.0f, BASE_LINE - 5.0f, 0.92f, false);
      WIDTH = std::max(END + 6.6f - SIDE, HIGH);
      const auto KEY = box(SIDE, CAP_TOP, SIDE + WIDTH, BASE_LINE, 4.4f);
      if (STYLE == TitleStyle::Solid) BODY = KEY;
      else BODY = [=](Vec P) { return std::fabs(KEY(P) + 1.0f) - 1.0f; };
    }
  } else {
    const bool OBLONG = ICON.SIGN == Sign::Options;
    const float RX = OBLONG ? R * 1.32f : R, RY = OBLONG ? R * 0.92f : R;
    WIDTH = RX * 2.0f;
    // a round goes a little below the line, or it would look as if it floated
    const Vec AT = {SIDE + RX, INK.LINE + 0.7f - RY};
    const auto EDGE = box(AT.X - RX, AT.Y - RY, AT.X + RX, AT.Y + RY, RY);
    if (STYLE == TitleStyle::Solid) {
      BODY = EDGE;
    } else if (STYLE == TitleStyle::Even) {
      BODY = [=](Vec P) { return std::fabs(EDGE(P) + 1.4f) - 1.4f; };
    } else {
      // thick at the sides and thin at the top and bottom, as the letters' own rounds
      const auto HOLE = box(AT.X - RX + 3.5f, AT.Y - RY + 1.7f, AT.X + RX - 3.5f, AT.Y + RY - 1.7f, std::min(RX - 3.5f, RY - 1.7f));
      BODY = [=](Vec P) { return std::max(EDGE(P), -HOLE(P)); };
    }
    add_lines(SIGN, sign_strokes(ICON.SIGN, AT, R * (STYLE == TitleStyle::Solid ? 0.6f : 0.5f)));
    SIGN.SQUEEZE = 1.0f;
    SIGN.LINES.HALF = STYLE == TitleStyle::Pen ? 1.0f : 1.15f;
    if (STYLE == TitleStyle::Pen) {
      // bars with a foot at each end, the plus with a thicker stem
      SIGN.LINES.LINES.clear();
      const float W = R * 0.44f;
      const auto bar = [&](float Y) {
        SIGN.line({AT.X - W, AT.Y + Y}, {AT.X + W, AT.Y + Y});
      };
      if (ICON.SIGN == Sign::Plus || ICON.SIGN == Sign::Minus) {
        bar(0.0f);
        if (ICON.SIGN == Sign::Plus) {
          for (const float X : {-0.55f, 0.55f}) SIGN.line({AT.X + X, AT.Y - R * 0.52f}, {AT.X + X, AT.Y + R * 0.52f});
        }
      } else if (ICON.SIGN == Sign::Lines || ICON.SIGN == Sign::Options) {
        for (const float Y : {-4.0f, 0.0f, 4.0f}) bar(Y);
      } else {
        add_lines(SIGN, sign_strokes(ICON.SIGN, AT, R * 0.5f));
      }
    }
  }
  const auto ALL = [&](Vec P) {
    float D = BODY ? BODY(P) : 1e9f;
    if (STYLE != TitleStyle::Solid || !BODY) D = std::min(D, SIGN(P));
    return D;
  };
  const auto GRADIENT = [&](Vec P) {
    const float T = std::clamp((P.Y - CAP_TOP - DOWN) / (BASE_LINE - CAP_TOP), 0.0f, 1.0f);
    const auto stop = [&](int i) {
      const Colour &C = INK.STOPS[i].COLOUR;
      return Paint{C.R / 255.0f, C.G / 255.0f, C.B / 255.0f, 1.0f};
    };
    int i = 0;
    while (i < 3 && T > INK.STOPS[i + 1].AT) i++;
    return mix(stop(i), stop(i + 1), (T - INK.STOPS[i].AT) / (INK.STOPS[i + 1].AT - INK.STOPS[i].AT));
  };
  Canvas C(static_cast<int>(std::ceil(WIDTH + 2.0f * SIDE)), TITLE_HEIGHT, SCALE);
  C.fill(grow(ALL, 2.0f), flat(rgb(0x04141f, 0.9f)), 1.1f);
  // the letters' edges are a little deeper than their middle, and the disc's picture is soft
  C.fill(ALL, [&](Vec P) { return mix(GRADIENT(P), rgb(0x0c3450), 0.35f); }, 0.45f);
  C.fill(grow(ALL, -0.35f), GRADIENT, 0.35f);
  if (STYLE == TitleStyle::Solid && BODY) C.fill(SIGN, flat(rgb(0x06202f)), 0.35f);
  return finish(C);
}

bool has_shapes(const std::string &TEXT) {
  for (const char32_t C : decode(TEXT)) {
    if (C != U' ' && C != U'\n' && !letters().count(C) && !marked().count(C)) return false;
  }
  return true;
}

Picture draw(const Prompt &PROMPT, int CELLS, int SCALE) {
  Canvas C(CELL * CELLS, CELL, SCALE);
  const Vec MID = {CELL * CELLS * 0.5f - 0.4f, CELL * 0.5f - 0.5f};
  const size_t COUNT = PROMPT.ICONS.size();
  if (COUNT == 1) {
    draw_icon(C, PROMPT.ICONS[0], MID, 10.6f, CELLS);
  } else if (COUNT == 2) {
    // up and down, or left and right when the caller asked for those
    const bool SIDE = PROMPT.ICONS[0].RIGHT != PROMPT.ICONS[1].RIGHT;
    for (int i = 0; i < 2; i++) {
      const float D = i ? 5.8f : -5.8f;
      draw_icon(C, PROMPT.ICONS[i], SIDE ? Vec{MID.X + D, MID.Y} : Vec{MID.X, MID.Y + D}, 5.5f, 1);
    }
  } else if (COUNT == 4) {
    // four keys sit as on the keyboard, one above three
    const bool KEYS = std::all_of(PROMPT.ICONS.begin(), PROMPT.ICONS.end(), [](const Icon &I) { return I.KIND == Kind::Key; });
    const Vec KEY_AT[] = {{0.0f, -4.4f}, {0.0f, 4.4f}, {-7.5f, 4.4f}, {7.5f, 4.4f}};
    const Vec CROSS_AT[] = {{0.0f, -7.2f}, {0.0f, 7.2f}, {-7.2f, 0.0f}, {7.2f, 0.0f}};
    for (int i = 0; i < 4; i++) {
      const Vec D = KEYS ? KEY_AT[i] : CROSS_AT[i];
      draw_icon(C, PROMPT.ICONS[i], {MID.X + D.X, MID.Y + D.Y}, KEYS ? 3.9f : 4.4f, 1);
    }
  }
  return finish(C);
}

Picture halve(const Picture &FROM) {
  Picture OUT;
  OUT.WIDTH = std::max(1, FROM.WIDTH / 2);
  OUT.HEIGHT = std::max(1, FROM.HEIGHT / 2);
  OUT.PIXELS.resize(static_cast<size_t>(OUT.WIDTH) * OUT.HEIGHT);
  for (int y = 0; y < OUT.HEIGHT; y++) {
    for (int x = 0; x < OUT.WIDTH; x++) {
      int R = 0, G = 0, B = 0, A = 0;
      for (int i = 0; i < 4; i++) {
        const int X = std::min(x * 2 + i % 2, FROM.WIDTH - 1), Y = std::min(y * 2 + i / 2, FROM.HEIGHT - 1);
        const Colour &C = FROM.PIXELS[static_cast<size_t>(Y) * FROM.WIDTH + X];
        R += C.R * C.A;
        G += C.G * C.A;
        B += C.B * C.A;
        A += C.A;
      }
      if (!A) continue;
      const auto part = [A](int V) { return static_cast<unsigned char>((V + A / 2) / A); };
      OUT.PIXELS[static_cast<size_t>(y) * OUT.WIDTH + x] = {part(R), part(G), part(B), static_cast<unsigned char>((A + 2) / 4)};
    }
  }
  return OUT;
}

} // namespace fepor_art
