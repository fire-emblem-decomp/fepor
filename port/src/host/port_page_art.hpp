#ifndef FEPOR_PORT_PAGE_ART_HPP
#define FEPOR_PORT_PAGE_ART_HPP

#include "port_pc_plaque.hpp"

#include <array>
#include <string>
#include <vector>

// the pictures and the font of the port's own page (port_page.cpp), decoded from the player's disc into host memory. the
// decoders make no game or aurora call
namespace fepor_page {

using fepor_pc::Pixel;

struct Picture {
  int WIDTH = 0;
  int HEIGHT = 0;
  std::vector<Pixel> PIXELS;
  bool empty() const { return PIXELS.empty(); }
  const Pixel &at(int X, int Y) const { return PIXELS[static_cast<size_t>(Y) * WIDTH + X]; }
};

using File = std::vector<unsigned char>;

// picture INDEX of a texture palette file, empty when the file is not one or the format is not used by the page
Picture decode_texture(const File &FILE, int INDEX);
// a part of a picture
Picture cut(const Picture &FROM, int X, int Y, int WIDTH, int HEIGHT);

struct Glyph {
  bool KNOWN = false;
  int WIDTH = 0;
  int HEIGHT = 0;
  int LEFT = 0;
  // from the baseline up
  int TOP = 0;
  int ADVANCE = 0;
  // coverage, 0 to 255
  std::vector<unsigned char> INK;
};

// the menus' font, the codes of one byte. a code is a character of the game's own coding (see fepor_pc::encode)
struct Font {
  int ASCENT = 0;
  std::array<Glyph, 256> GLYPHS;
  bool empty() const { return ASCENT == 0; }
  int width(const std::string &TEXT) const;
};
Font decode_font(const File &FILE);

// a glyph enlarged SCALE times with a clear pixel around it. the disc's font is 24 pixels high, so its smooth edge is made
// one pixel wide again at the larger size
Picture enlarge(const Glyph &GLYPH, int SCALE);

// many pictures in one, each with its edge repeated around it, so a smoothed enlargement never takes a neighbour's pixels
struct Atlas {
  struct Place {
    int X = 0;
    int Y = 0;
    int WIDTH = 0;
    int HEIGHT = 0;
  };
  Picture SHEET;
  std::vector<Place> PLACES;
};
// one place for every picture, empty ones included. EDGE repeats the border, a glyph has a clear one already
Atlas pack(const std::vector<Picture> &PICTURES, bool EDGE);

} // namespace fepor_page

#endif
