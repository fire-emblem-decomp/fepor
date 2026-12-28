#ifndef FEPOR_PORT_CORNER_HPP
#define FEPOR_PORT_CORNER_HPP

#include "port_button_art.hpp"

#include <array>
#include <vector>

// the button picture in the corner of the map, laid out as the pad in use. the four face buttons stand in their diamond and
// each word stands beside the button that does it. geometry and our own panel only, no game call. all numbers are game pixels in
// the 176 by 112 panel

namespace fepor_corner {

constexpr int WIDTH = 176, HEIGHT = 112;

enum class Place { Top, Left, Right, Bottom, Start, Back, LeftBumper, RightBumper, LeftTrigger, RightTrigger, Dpad, LeftStick, RightStick, Free };

struct Point {
  float X = 0.0f, Y = 0.0f;
};

struct Button {
  Place PLACE = Place::Free;
  // the size of the word that goes with it, 0 for none
  int WORD_WIDTH = 0;
  int WORD_HEIGHT = 0;
  // the same word broken into two lines, 0 when it has no place to break
  int BROKEN_WIDTH = 0;
  int BROKEN_HEIGHT = 0;
  // the word always stands here, so it does not jump when the other words change
  bool FIXED = false;
  Point WORD = {};
  bool BROKEN = false;
};

// the middle of a button, and half of its width and height
struct Spot {
  Point AT;
  float HALF_WIDTH = 0.0f, HALF_HEIGHT = 0.0f;
  // the top left of the word, and whether it is in two lines
  Point WORD;
  bool BROKEN = false;
};

// Beside prefers the words left and right of their buttons, Around puts the top and bottom ones above and below
enum class Manner { Beside, Around };

struct Layout {
  std::vector<Spot> SPOTS;
  // how far the words are from where they would stand best
  float COST = 0.0f;
  // false when a word had to touch something
  bool CLEAN = true;
};

// DIAMOND is the middle of the four face buttons
Layout arrange(const std::vector<Button> &BUTTONS, Manner MANNER, Point DIAMOND);

// the words of window/ctrlinfo.cms, its pictures 8 to 22: where the ink is, and the gap a long one may break at
struct Word {
  short X, Y, W, H;
  short CUT, NEXT;
};
// LANGUAGE is 0 to 4: english, german, french, spanish, italian. null for a picture that is no word
const Word *word(int LANGUAGE, int PICTURE);
// how far the second line of a broken word is below the first
constexpr float LINE = 15.0f;
void set_word(Button &BUTTON, const Word &WORD);

// where the diamond stands and the words of the start and the shoulder button, which are the same in every state of the panel. RIGHT is
// a pad that confirms with its right button (Switch), the others do with the bottom one. chosen so that every
// word of the language has room
struct Fixed {
  Point DIAMOND, START, SHOULDER;
  bool BROKEN;
};
const Fixed &fixed(bool RIGHT, int LANGUAGE);

// how large a button's 24 pixel cell is drawn
constexpr float SCALE = 0.92f;

// the dark panel with its frame, a hollow under every button and the plate under the diamond. black with alpha
fepor_art::Picture draw_panel(const std::vector<Spot> &SPOTS, int SCALE);

} // namespace fepor_corner

#endif
