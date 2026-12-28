#ifndef FEPOR_PORT_BUTTON_ART_HPP
#define FEPOR_PORT_BUTTON_ART_HPP

#include <string>
#include <vector>

// draws the button icons. every shape and letter is made here from lines and circles, so there is no picture or font
// file behind them. it makes no game call and no SDL call, the host test links it alone

namespace fepor_art {

struct Colour {
  unsigned char R = 0, G = 0, B = 0, A = 0;
};

// straight alpha, the colour of a clear pixel is the one of its neighbours so a filter never pulls in black
struct Picture {
  int WIDTH = 0;
  int HEIGHT = 0;
  std::vector<Colour> PIXELS;
};

enum class Kind {
  None,
  // a round button with TEXT, or with SIGN when that is set
  Face,
  // LB, L1 and L (Bumper), LT, L2 and ZL (Trigger)
  Bumper,
  Trigger,
  // menu, view, plus, minus and the like: a smaller round button with SIGN
  Small,
  Stick,
  Dpad,
  // a key cap with TEXT, a line break splits it in two rows
  Key,
  Mouse,
  // anything else, TEXT on a plate
  Plate,
};

enum class Look { Silver, Green, Red, Blue, Amber, Dark };

// Options is Lines on an oblong button
enum class Sign { None, Cross, Circle, Square, Triangle, Lines, Windows, Plus, Minus, Share, Options };

// bits of ARROWS
enum { ARROW_UP = 1, ARROW_DOWN = 2, ARROW_LEFT = 4, ARROW_RIGHT = 8 };

struct Icon {
  Kind KIND = Kind::None;
  Look LOOK = Look::Silver;
  Sign SIGN = Sign::None;
  std::string TEXT;
  // the lit directions of a stick or d-pad, the arrow on a key, the button of a mouse (1 left, 2 middle, 3 right, 4 and 5 side)
  int ARROWS = 0;
  // a shoulder button leans this way, and of two icons in one cell the second one stands at the right
  bool RIGHT = false;

  bool operator==(const Icon &O) const {
    return KIND == O.KIND && LOOK == O.LOOK && SIGN == O.SIGN && TEXT == O.TEXT && ARROWS == O.ARROWS && RIGHT == O.RIGHT;
  }
};

// a direction control made of up to four different inputs draws them in a cross, up down left right
struct Prompt {
  std::vector<Icon> ICONS;
};

// CELL is the game's icon cell, 24 by 24. a prompt is one or two cells wide and drawn at SCALE pixels per game pixel
constexpr int CELL = 24;
Picture draw(const Prompt &PROMPT, int CELLS, int SCALE);

// the title screen's "Press START" with the word START made into a button: line art in the colours of the title's own letters.
// the pen is broad like theirs, thick down and thin across, or even all round, or the button is solid with its sign cut out
enum class TitleStyle { Even, Pen, Solid };
struct TitleInk {
  // the letters' colour from their top (0) to the base line (1)
  struct Stop {
    float AT;
    Colour COLOUR;
  } STOPS[5];
  // the top and the base line of the capitals, and the line the words before them stand on, which a button stands on too
  float TOP, BASE, LINE;
  // where the words before START end in the title's picture, and where START begins
  int WORDS, START;
};
// english, german, french, spanish and italian, whose pictures differ a little
const TitleInk &title_ink(int LANGUAGE);
// 40 high like the title's pictures. what is drawn starts TITLE_SIDE from the left, the width follows the button
constexpr int TITLE_SIDE = 4;
constexpr int TITLE_HEIGHT = 40;
Picture draw_title(const Icon &ICON, TitleStyle STYLE, const TitleInk &INK, int SCALE);

// 1 when every character has a shape
bool has_shapes(const std::string &TEXT);

// the next mip level, the average of four pixels weighed by their alpha
Picture halve(const Picture &FROM);

} // namespace fepor_art

#endif
