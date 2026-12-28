#ifndef FEPOR_PORT_PC_TEXT_HPP
#define FEPOR_PORT_PC_TEXT_HPP

#include "port_pc_rows.hpp"

#include <functional>
#include <string>
#include <string_view>
#include <vector>

// the words of the PC Settings page in the five languages of the game, and where the pieces of a row go. anything the game
// already names comes from its messages through a Lookup, the rest is written here. no game calls, so a test can measure
// every line with the disc's font
namespace fepor_pc {

enum class Lang { English, German, French, Spanish, Italian };

// the game's language byte, 0 and 1 are english
Lang language(int GAME_LANGUAGE);

// the text of a message key in the game's codes
using Lookup = std::function<std::string(const char *KEY)>;
// the width of a string in the game's codes, in the page's font at scale 1
using Measure = std::function<int(const std::string &TEXT)>;

// utf-8 to the codes of the game's fonts, a character the fonts have no place for becomes '?'
std::string encode(std::string_view UTF8);

// the Options list row, the File Menu entry and the page's plaque
std::string title(Lang LANG);
std::string map_menu_name(Lang LANG);
std::string title_help(Lang LANG);
std::string restart_note(Lang LANG);
std::string name(int ROW, Lang LANG, const Lookup &LOOKUP);
std::string help(int ROW, Lang LANG);
std::string label(int ROW, int CHOICE, Lang LANG, const Lookup &LOOKUP);

enum class Tone { Plain, Chosen, Note };
struct Piece {
  int X;
  Tone TONE;
  std::string TEXT;
};
struct RowLayout {
  std::vector<Piece> PIECES;
  // the x of the two arrows of a cycle row, 0 for the others
  int ARROW_LEFT = 0;
  int ARROW_RIGHT = 0;
  // the furthest pixel
  int RIGHT = 0;
};

// X is the row's left edge. a slider row is only its name, the game draws the bar
RowLayout layout(int ROW, int X, Lang LANG, const Lookup &LOOKUP, const Measure &MEASURE);

// the row's offsets from its left edge
constexpr int NAME_X = 18;
constexpr int VALUE_X = 238;
// the title plaque's word is centred and shrinks to fit the wood
constexpr float TITLE_SCALE = 1.16f;
constexpr int TITLE_ROOM = 168;
float title_scale(int WIDTH);

} // namespace fepor_pc

#endif
