#include "port_pc_plaque.hpp"

#include <algorithm>
#include <array>
#include <cstddef>

namespace fepor_pc {
namespace {

// the wood behind the word, and the sums of its mirrored coordinates
constexpr int LEFT = 18, RIGHT = 174, TOP = 8, BOTTOM = 37;
constexpr int MIRROR_X = 190, MIRROR_Y = 45;
// letters are lighter than any wood
constexpr int LETTER = 105;

int at(int X, int Y) { return Y * PLAQUE_WIDTH + X; }

bool in_wood(int X, int Y) { return X >= LEFT && X < RIGHT && Y >= TOP && Y < BOTTOM; }

Pixel from_565(int V) {
  Pixel P;
  P.R = static_cast<unsigned char>((V >> 11 & 31) * 255 / 31);
  P.G = static_cast<unsigned char>((V >> 5 & 63) * 255 / 63);
  P.B = static_cast<unsigned char>((V & 31) * 255 / 31);
  P.A = 255;
  return P;
}

Pixel mix(const Pixel &A, const Pixel &B, int WEIGHT_A, int WEIGHT_B) {
  const int SUM = WEIGHT_A + WEIGHT_B;
  Pixel P;
  P.R = static_cast<unsigned char>((A.R * WEIGHT_A + B.R * WEIGHT_B) / SUM);
  P.G = static_cast<unsigned char>((A.G * WEIGHT_A + B.G * WEIGHT_B) / SUM);
  P.B = static_cast<unsigned char>((A.B * WEIGHT_A + B.B * WEIGHT_B) / SUM);
  P.A = 255;
  return P;
}

// every pixel of a letter, its edge and its shadow, which falls to the right and down
std::vector<bool> letters(const Pixels &PLAQUE) {
  std::vector<bool> MASK(PLAQUE.size());
  for (int y = TOP; y < BOTTOM; y++) {
    for (int x = LEFT; x < RIGHT; x++) {
      const Pixel &P = PLAQUE[at(x, y)];
      if ((P.R * 3 + P.G * 6 + P.B) / 10 <= LETTER) continue;
      for (int j = y - 1; j <= y + 2; j++) {
        for (int i = x - 1; i <= x + 2; i++) MASK[at(i, j)] = true;
      }
    }
  }
  return MASK;
}

Pixel median(const Pixels &FOUND) {
  Pixel OUT;
  for (unsigned char Pixel::*CHANNEL : {&Pixel::R, &Pixel::G, &Pixel::B, &Pixel::A}) {
    std::vector<unsigned char> V;
    for (const Pixel &P : FOUND) V.push_back(P.*CHANNEL);
    std::sort(V.begin(), V.end());
    OUT.*CHANNEL = V[V.size() / 2];
  }
  return OUT;
}

// what no version shows takes the average of its filled neighbours, from the outside in
void close_holes(Pixels &PLAQUE, std::vector<bool> &HOLE) {
  for (bool CHANGED = true; CHANGED;) {
    CHANGED = false;
    const std::vector<bool> OPEN = HOLE;
    for (int y = TOP; y < BOTTOM; y++) {
      for (int x = LEFT; x < RIGHT; x++) {
        if (!OPEN[at(x, y)]) continue;
        std::array<int, 3> SUM{};
        int N = 0;
        for (const int NEXT : {at(x - 1, y), at(x + 1, y), at(x, y - 1), at(x, y + 1)}) {
          if (OPEN[NEXT]) continue;
          SUM[0] += PLAQUE[NEXT].R;
          SUM[1] += PLAQUE[NEXT].G;
          SUM[2] += PLAQUE[NEXT].B;
          N++;
        }
        if (!N) continue;
        Pixel &P = PLAQUE[at(x, y)];
        P.R = static_cast<unsigned char>(SUM[0] / N);
        P.G = static_cast<unsigned char>(SUM[1] / N);
        P.B = static_cast<unsigned char>(SUM[2] / N);
        HOLE[at(x, y)] = false;
        CHANGED = true;
      }
    }
  }
}

} // namespace

Pixels decode_plaque(const unsigned char *DATA) {
  Pixels OUT(PLAQUE_WIDTH * PLAQUE_HEIGHT);
  // tiles of 8x8, each of four 4x4 blocks with two colours and sixteen 2-bit choices
  for (int BLOCK = 0; BLOCK < PLAQUE_WIDTH * PLAQUE_HEIGHT / 16; BLOCK++, DATA += 8) {
    const int TILE = BLOCK / 4;
    const int X = TILE % (PLAQUE_WIDTH / 8) * 8 + BLOCK % 2 * 4;
    const int Y = TILE / (PLAQUE_WIDTH / 8) * 8 + BLOCK / 2 % 2 * 4;
    const int FIRST = DATA[0] << 8 | DATA[1];
    const int SECOND = DATA[2] << 8 | DATA[3];
    const Pixel A = from_565(FIRST), B = from_565(SECOND);
    const bool FOUR = FIRST > SECOND;
    const std::array<Pixel, 4> CHOICES = {A, B, FOUR ? mix(A, B, 2, 1) : mix(A, B, 1, 1), FOUR ? mix(A, B, 1, 2) : Pixel()};
    for (int i = 0; i < 16; i++) OUT[at(X + i % 4, Y + i / 4)] = CHOICES[DATA[4 + i / 4] >> (6 - i % 4 * 2) & 3];
  }
  return OUT;
}

Pixels blank_plaque(const std::vector<Pixels> &PICTURES) {
  std::vector<std::vector<bool>> MASKS;
  for (const Pixels &PICTURE : PICTURES) MASKS.push_back(letters(PICTURE));
  Pixels OUT = PICTURES[0];
  std::vector<bool> HOLE(OUT.size());
  const auto collect = [&](int X, int Y, Pixels &FOUND) {
    if (!in_wood(X, Y)) return;
    for (size_t i = 0; i < PICTURES.size(); i++) {
      if (!MASKS[i][at(X, Y)]) FOUND.push_back(PICTURES[i][at(X, Y)]);
    }
  };
  for (int y = TOP; y < BOTTOM; y++) {
    for (int x = LEFT; x < RIGHT; x++) {
      Pixels FOUND;
      collect(x, y, FOUND);
      if (FOUND.empty()) {
        collect(MIRROR_X - x, y, FOUND);
        collect(x, MIRROR_Y - y, FOUND);
        collect(MIRROR_X - x, MIRROR_Y - y, FOUND);
      }
      if (FOUND.empty()) {
        HOLE[at(x, y)] = true;
      } else {
        OUT[at(x, y)] = median(FOUND);
      }
    }
  }
  close_holes(OUT, HOLE);
  return OUT;
}

std::vector<unsigned char> tile_plaque(const Pixels &PLAQUE) {
  std::vector<unsigned char> OUT(PLAQUE.size() * 4);
  for (int y = 0; y < PLAQUE_HEIGHT; y++) {
    for (int x = 0; x < PLAQUE_WIDTH; x++) {
      unsigned char *CELL = &OUT[(y / 4 * (PLAQUE_WIDTH / 4) + x / 4) * 64 + (y % 4 * 4 + x % 4) * 2];
      const Pixel &P = PLAQUE[at(x, y)];
      CELL[0] = P.A;
      CELL[1] = P.R;
      CELL[32] = P.G;
      CELL[33] = P.B;
    }
  }
  return OUT;
}

} // namespace fepor_pc
