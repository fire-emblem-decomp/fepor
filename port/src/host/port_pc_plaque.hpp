#ifndef FEPOR_PORT_PC_PLAQUE_HPP
#define FEPOR_PORT_PC_PLAQUE_HPP

#include <vector>

// the title plaque of the Options screen without its word. the word is part of the picture, but the disc has one picture per
// language and the wood's pattern is symmetric, so every pixel is clear of letters somewhere. no game or aurora calls here
namespace fepor_pc {

constexpr int PLAQUE_WIDTH = 200;
constexpr int PLAQUE_HEIGHT = 88;

struct Pixel {
  unsigned char R = 0, G = 0, B = 0, A = 0;
  bool operator==(const Pixel &OTHER) const { return R == OTHER.R && G == OTHER.G && B == OTHER.B && A == OTHER.A; }
};
using Pixels = std::vector<Pixel>;

// a picture of the plaque's size in gx's compressed format
Pixels decode_plaque(const unsigned char *DATA);
// the plaque from its language versions, the first is the one that gives the frame
Pixels blank_plaque(const std::vector<Pixels> &PICTURES);
// as gx's 32-bit texture data
std::vector<unsigned char> tile_plaque(const Pixels &PLAQUE);

} // namespace fepor_pc

#endif
