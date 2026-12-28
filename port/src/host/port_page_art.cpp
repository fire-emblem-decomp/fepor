#include "port_page_art.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>

namespace fepor_page {
namespace {

constexpr unsigned MAGIC = 0x0020AF30;
constexpr int FORMAT_I4 = 0;
constexpr int FORMAT_RGBA8 = 6;
constexpr int FORMAT_C8 = 9;
constexpr int FORMAT_CMPR = 14;
constexpr int PALETTE_RGB565 = 1;
constexpr int PALETTE_RGB5A3 = 2;

// reads past the end give 0, so a damaged file makes a wrong picture and nothing worse
unsigned byte(const File &D, size_t AT) { return AT < D.size() ? D[AT] : 0; }
unsigned be16(const File &D, size_t AT) { return byte(D, AT) << 8 | byte(D, AT + 1); }
unsigned be32(const File &D, size_t AT) { return be16(D, AT) << 16 | be16(D, AT + 2); }

Pixel pixel(unsigned R, unsigned G, unsigned B, unsigned A) {
  Pixel P;
  P.R = static_cast<unsigned char>(R);
  P.G = static_cast<unsigned char>(G);
  P.B = static_cast<unsigned char>(B);
  P.A = static_cast<unsigned char>(A);
  return P;
}

Pixel from_565(unsigned V) { return pixel((V >> 11 & 31) * 255 / 31, (V >> 5 & 63) * 255 / 63, (V & 31) * 255 / 31, 255); }

Pixel from_5a3(unsigned V) {
  if (V & 0x8000) return pixel((V >> 10 & 31) * 255 / 31, (V >> 5 & 31) * 255 / 31, (V & 31) * 255 / 31, 255);
  return pixel((V >> 8 & 15) * 17, (V >> 4 & 15) * 17, (V & 15) * 17, (V >> 12 & 7) * 255 / 7);
}

Pixel mix(const Pixel &A, const Pixel &B, int WEIGHT_A, int WEIGHT_B) {
  const int SUM = WEIGHT_A + WEIGHT_B;
  return pixel((A.R * WEIGHT_A + B.R * WEIGHT_B) / SUM, (A.G * WEIGHT_A + B.G * WEIGHT_B) / SUM,
               (A.B * WEIGHT_A + B.B * WEIGHT_B) / SUM, 255);
}

void put(Picture &P, int X, int Y, const Pixel &C) {
  if (X < P.WIDTH && Y < P.HEIGHT) P.PIXELS[static_cast<size_t>(Y) * P.WIDTH + X] = C;
}

void tile_cmpr(Picture &P, const File &D, size_t AT, int LEFT, int TOP) {
  for (int BLOCK = 0; BLOCK < 4; BLOCK++, AT += 8) {
    const unsigned FIRST = be16(D, AT), SECOND = be16(D, AT + 2);
    const Pixel A = from_565(FIRST), B = from_565(SECOND);
    const bool FOUR = FIRST > SECOND;
    const std::array<Pixel, 4> CHOICES = {A, B, FOUR ? mix(A, B, 2, 1) : mix(A, B, 1, 1), FOUR ? mix(A, B, 1, 2) : Pixel()};
    for (int i = 0; i < 16; i++) {
      put(P, LEFT + BLOCK % 2 * 4 + i % 4, TOP + BLOCK / 2 * 4 + i / 4, CHOICES[byte(D, AT + 4 + i / 4) >> (6 - i % 4 * 2) & 3]);
    }
  }
}

Picture blank(int WIDTH, int HEIGHT) {
  Picture P;
  P.WIDTH = WIDTH;
  P.HEIGHT = HEIGHT;
  P.PIXELS.resize(static_cast<size_t>(WIDTH) * HEIGHT);
  return P;
}

// white with the intensity as its cover, as the page's highlight and script lines are drawn
Picture decode_i4(const File &D, size_t AT, int WIDTH, int HEIGHT) {
  Picture P = blank(WIDTH, HEIGHT);
  for (int y = 0; y < HEIGHT; y += 8) {
    for (int x = 0; x < WIDTH; x += 8, AT += 32) {
      for (int i = 0; i < 64; i++) {
        const unsigned V = byte(D, AT + i / 2) >> (i % 2 ? 0 : 4) & 15;
        put(P, x + i % 8, y + i / 8, pixel(255, 255, 255, V * 17));
      }
    }
  }
  return P;
}

// the third of four samples' weights between them, a cubic that keeps edges crisp
float cubic(float A, float B, float C, float D, float T) {
  return B + 0.5f * T * (C - A + T * (2.0f * A - 5.0f * B + 4.0f * C - D + T * (3.0f * (B - C) + D - A)));
}

} // namespace

Picture decode_texture(const File &FILE, int INDEX) {
  if (be32(FILE, 0) != MAGIC || INDEX < 0 || static_cast<unsigned>(INDEX) >= be32(FILE, 4)) return Picture();
  const size_t PAIR = be32(FILE, 8) + static_cast<size_t>(INDEX) * 8;
  const size_t HEAD = be32(FILE, PAIR), COLOURS = be32(FILE, PAIR + 4);
  const int HEIGHT = static_cast<int>(be16(FILE, HEAD)), WIDTH = static_cast<int>(be16(FILE, HEAD + 2));
  const int FORMAT = static_cast<int>(be32(FILE, HEAD + 4));
  size_t AT = be32(FILE, HEAD + 8);
  if (WIDTH <= 0 || HEIGHT <= 0 || WIDTH > 1024 || HEIGHT > 1024 || AT >= FILE.size()) return Picture();
  if (FORMAT == FORMAT_I4) return decode_i4(FILE, AT, WIDTH, HEIGHT);
  Picture P = blank(WIDTH, HEIGHT);
  if (FORMAT == FORMAT_CMPR) {
    for (int y = 0; y < HEIGHT; y += 8) {
      for (int x = 0; x < WIDTH; x += 8, AT += 32) tile_cmpr(P, FILE, AT, x, y);
    }
    return P;
  }
  if (FORMAT == FORMAT_RGBA8) {
    for (int y = 0; y < HEIGHT; y += 4) {
      for (int x = 0; x < WIDTH; x += 4, AT += 64) {
        for (int i = 0; i < 16; i++) {
          const size_t AR = AT + i * 2, GB = AR + 32;
          put(P, x + i % 4, y + i / 4, pixel(byte(FILE, AR + 1), byte(FILE, GB), byte(FILE, GB + 1), byte(FILE, AR)));
        }
      }
    }
    return P;
  }
  if (FORMAT == FORMAT_C8 && COLOURS) {
    const unsigned KIND = be32(FILE, COLOURS + 4);
    const size_t FROM = be32(FILE, COLOURS + 8);
    if (KIND != PALETTE_RGB565 && KIND != PALETTE_RGB5A3) return Picture();
    std::array<Pixel, 256> PALETTE;
    for (unsigned i = 0; i < 256 && i < be16(FILE, COLOURS); i++) {
      const unsigned V = be16(FILE, FROM + i * 2);
      PALETTE[i] = KIND == PALETTE_RGB565 ? from_565(V) : from_5a3(V);
    }
    for (int y = 0; y < HEIGHT; y += 4) {
      for (int x = 0; x < WIDTH; x += 8, AT += 32) {
        for (int i = 0; i < 32; i++) put(P, x + i % 8, y + i / 8, PALETTE[byte(FILE, AT + i)]);
      }
    }
    return P;
  }
  return Picture();
}

Picture cut(const Picture &FROM, int X, int Y, int WIDTH, int HEIGHT) {
  if (X < 0 || Y < 0 || X + WIDTH > FROM.WIDTH || Y + HEIGHT > FROM.HEIGHT) return Picture();
  Picture P = blank(WIDTH, HEIGHT);
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) put(P, x, y, FROM.at(X + x, Y + y));
  }
  return P;
}

int Font::width(const std::string &TEXT) const {
  int SUM = 0;
  for (const unsigned char C : TEXT) SUM += GLYPHS[C].ADVANCE;
  return SUM;
}

Font decode_font(const File &FILE) {
  Font FONT;
  const size_t GLYPHS = be16(FILE, 0x22), PAGES = be32(FILE, 0x24), PAGE_SIZE = be32(FILE, 0x14);
  const int WIDTH = static_cast<int>(be16(FILE, 0x1E)), HEIGHT = static_cast<int>(be16(FILE, 0x20));
  if (GLYPHS < 0x30 || PAGES <= GLYPHS || PAGES >= FILE.size() || be16(FILE, 0x18) != FORMAT_I4 || WIDTH != 256 || HEIGHT != 256) {
    return FONT;
  }
  std::vector<Picture> SHEETS(be16(FILE, 0x1A));
  for (size_t AT = GLYPHS; AT + 16 <= PAGES; AT += 16) {
    const unsigned CODE = be16(FILE, AT), PAGE = be16(FILE, AT + 2);
    if (!CODE || CODE > 0xFF || PAGE >= SHEETS.size()) continue;
    Glyph &G = FONT.GLYPHS[CODE];
    G.KNOWN = true;
    G.WIDTH = static_cast<int>(byte(FILE, AT + 8));
    G.HEIGHT = static_cast<int>(byte(FILE, AT + 9));
    G.LEFT = static_cast<signed char>(byte(FILE, AT + 10));
    G.TOP = static_cast<signed char>(byte(FILE, AT + 11));
    G.ADVANCE = static_cast<signed char>(byte(FILE, AT + 12));
    if (SHEETS[PAGE].empty()) SHEETS[PAGE] = decode_i4(FILE, PAGES + PAGE * PAGE_SIZE, WIDTH, HEIGHT);
    const Picture INK = cut(SHEETS[PAGE], static_cast<int>(be16(FILE, AT + 4)), static_cast<int>(be16(FILE, AT + 6)), G.WIDTH, G.HEIGHT);
    for (const Pixel &P : INK.PIXELS) G.INK.push_back(P.A);
    if (INK.empty()) G.WIDTH = G.HEIGHT = 0;
  }
  FONT.ASCENT = static_cast<int>(be16(FILE, 8));
  return FONT;
}

Picture enlarge(const Glyph &GLYPH, int SCALE) {
  if (GLYPH.INK.empty()) return Picture();
  const auto ink = [&](int X, int Y) {
    return X < 0 || Y < 0 || X >= GLYPH.WIDTH || Y >= GLYPH.HEIGHT ? 0.0f : GLYPH.INK[static_cast<size_t>(Y) * GLYPH.WIDTH + X] / 255.0f;
  };
  Picture P = blank((GLYPH.WIDTH + 2) * SCALE, (GLYPH.HEIGHT + 2) * SCALE);
  // the ramp of the disc's edge is made narrower, but not to a hard cut at its middle: the thin strokes at the top of a round letter
  // never reach full cover and would break up
  const float SHARP = 1.0f + (SCALE - 1) * 0.45f;
  constexpr float MIDDLE = 0.42f;
  for (int y = 0; y < P.HEIGHT; y++) {
    const float V = (y + 0.5f) / SCALE - 1.5f;
    const int Y = static_cast<int>(std::floor(V));
    for (int x = 0; x < P.WIDTH; x++) {
      const float U = (x + 0.5f) / SCALE - 1.5f;
      const int X = static_cast<int>(std::floor(U));
      std::array<float, 4> LINES;
      for (int i = 0; i < 4; i++) {
        LINES[i] = cubic(ink(X - 1, Y - 1 + i), ink(X, Y - 1 + i), ink(X + 1, Y - 1 + i), ink(X + 2, Y - 1 + i), U - X);
      }
      const float COVER = cubic(LINES[0], LINES[1], LINES[2], LINES[3], V - Y);
      const float EDGE = SCALE == 1 ? COVER : (COVER - MIDDLE) * SHARP + 0.5f;
      put(P, x, y, pixel(255, 255, 255, static_cast<unsigned>(std::clamp(EDGE, 0.0f, 1.0f) * 255.0f + 0.5f)));
    }
  }
  return P;
}

Atlas pack(const std::vector<Picture> &PICTURES, bool EDGE) {
  Atlas OUT;
  OUT.PLACES.resize(PICTURES.size());
  std::vector<size_t> ORDER(PICTURES.size());
  std::iota(ORDER.begin(), ORDER.end(), size_t(0));
  // shelves of falling height
  std::stable_sort(ORDER.begin(), ORDER.end(), [&](size_t A, size_t B) { return PICTURES[A].HEIGHT > PICTURES[B].HEIGHT; });
  const int BORDER = EDGE ? 1 : 0;
  int WIDTH = 1024;
  for (const Picture &P : PICTURES) WIDTH = std::max(WIDTH, P.WIDTH + 2 * BORDER);
  int X = 0, Y = 0, SHELF = 0;
  for (const size_t i : ORDER) {
    const Picture &P = PICTURES[i];
    if (P.empty()) continue;
    if (X + P.WIDTH + 2 * BORDER > WIDTH) {
      X = 0;
      Y += SHELF;
      SHELF = 0;
    }
    OUT.PLACES[i] = {X + BORDER, Y + BORDER, P.WIDTH, P.HEIGHT};
    X += P.WIDTH + 2 * BORDER;
    SHELF = std::max(SHELF, P.HEIGHT + 2 * BORDER);
  }
  if (Y + SHELF == 0) return OUT;
  OUT.SHEET = blank(WIDTH, Y + SHELF);
  for (size_t i = 0; i < PICTURES.size(); i++) {
    const Picture &P = PICTURES[i];
    if (P.empty()) continue;
    const Atlas::Place &AT = OUT.PLACES[i];
    for (int y = -BORDER; y < P.HEIGHT + BORDER; y++) {
      for (int x = -BORDER; x < P.WIDTH + BORDER; x++) {
        put(OUT.SHEET, AT.X + x, AT.Y + y, P.at(std::clamp(x, 0, P.WIDTH - 1), std::clamp(y, 0, P.HEIGHT - 1)));
      }
    }
  }
  return OUT;
}

} // namespace fepor_page
