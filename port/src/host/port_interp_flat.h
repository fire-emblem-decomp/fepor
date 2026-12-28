#ifndef FEPOR_PORT_INTERP_FLAT_H
#define FEPOR_PORT_INTERP_FLAT_H

// the draws of the orthographic passes (windows, text, plates, bars, digits) in the extra frames of port_interp.cpp. each draw with
// its corners in the stream is an element, paired with the element that drew the same thing in the last tick
#include <cstdint>
#include <vector>

struct FlatElement {
  // the first vertex in the list, and where a vertex holds its position and its texture coordinates (-1 without a texture)
  uint32_t VERTICES;
  uint16_t COUNT;
  uint16_t STRIDE;
  int16_t POSITION;
  int16_t TEXCOORD;
  // SHEET names the texture, the shape and the projection, KEY the texture coordinates as well
  uint64_t SHEET;
  uint64_t KEY;
  // red, green and blue of the first corner
  uint8_t COLOR[3];
  // the matrix's upper left part, which takes a step on the screen back to the vertices
  float LINEAR[4];
  // the size of its texture, and where a corner holds its colour (-1 without one). SHORT corners are whole pixels in 16 bits
  uint16_t WIDTH;
  uint16_t HEIGHT;
  int16_t TINT_AT;
  bool SHORT;
  // the index of its first corner in FlatTick::CORNERS
  uint32_t CORNER;
  // the element of the last tick, -1 without one. STEP is the longest way a corner went since then
  int BEFORE;
  float STEP[2];
  // drawn between the two ticks, and its texture coordinates too (a bar that is cut shorter)
  bool MOVES;
  bool CROPS;
  // a fade, with the largest colour step since the last tick, and a picture that moves inside a rect that stands still
  bool TINTS;
  bool SCROLLS;
  int16_t TINT;
  float SCROLL[2];
};

// a corner on the screen and its texture coordinates
struct FlatCorner {
  float X;
  float Y;
  float U;
  float V;
};

struct FlatTick {
  std::vector<FlatElement> ELEMENTS;
  std::vector<FlatCorner> CORNERS;
  void clear() {
    ELEMENTS.clear();
    CORNERS.clear();
  }
};

struct FlatCounts {
  uint32_t PAIRED;
  uint32_t MOVED;
  uint32_t SNAPPED;
  uint32_t FADES;
  uint32_t FADES_SNAPPED;
  uint32_t SCROLLS;
};

// finds each element's partner in the last tick and decides which ones are drawn between the two. the lists hold the colours, which only go
// along with COLORS on, and so do scrolling pictures
FlatCounts flat_pair(FlatTick &NOW, const uint8_t *LIST, const FlatTick &BEFORE, const uint8_t *OLD_LIST, bool COLORS);
// writes the element at step S of the way into a copy of the list
void flat_apply(uint8_t *COPY, const FlatTick &NOW, const uint8_t *LIST, const FlatTick &BEFORE, const uint8_t *OLD_LIST, const FlatElement &E,
                float S);

#endif
