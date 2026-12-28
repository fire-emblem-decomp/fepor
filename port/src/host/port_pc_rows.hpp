#ifndef FEPOR_PORT_PC_ROWS_HPP
#define FEPOR_PORT_PC_ROWS_HPP

#include "port_options.hpp"

// the rows of the PC Settings page in the game's own menus (port_pc_settings.cpp draws them). every option that is saved has
// one row, so a new option needs one here
namespace fepor_pc {

// up to three choices side by side, one choice between two arrows, or the game's slider
enum class Show { Inline, Cycle, Slider };

// english, german, french, spanish and italian, the game's own order
constexpr int LANGUAGES = 5;
struct Words {
  // utf-8
  const char *IN[LANGUAGES];
};

struct Row {
  FeporOption ID;
  Words NAME;
  // a message key of the game that names the same thing, or null
  const char *KEY;
  // one line in the banner, without the game's text codes
  Words HELP;
  Show SHOW;
  // the row is grey unless option PARENT has the value PARENT_ON, -1 for none
  int PARENT;
  int PARENT_ON;
};

constexpr int ROWS = 27;

const Row &row(int INDEX);
// false for an overridden option or one whose parent is off
bool enabled(int INDEX);
// the change counts from the next start
bool restart(int INDEX);
// the choices in the order they are drawn. a switch lists On first, as the game's options do. choice is the english label
int count(int INDEX);
std::string choice(int INDEX, int CHOICE);
int active(int INDEX);
// one choice to the left (-1) or right (1), true when the value changed
bool step(int INDEX, int DIRECTION);

} // namespace fepor_pc

#endif
