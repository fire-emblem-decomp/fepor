#ifndef FEPOR_PORT_BUTTON_ICONS_HPP
#define FEPOR_PORT_BUTTON_ICONS_HPP

#include "port_button_art.hpp"
#include "port_corner.hpp"

#include <string>
#include <vector>

namespace aurora::binding {
struct PhysicalInput;
}

// what the other host files need from the button icons
namespace fepor_icons {

enum class Kind { GameCube, Xbox, PlayStation, Switch, Keyboard };

// the set on screen now, from ui.button_icons and the device used last
Kind kind();

// the icon of one key, button or stick direction, for the list of bindings on the Controls page: a key as a cap, anything else in the
// look of the pad on port 1 or of the set the player chose, whichever device was used last. Kind::None when it has no icon
fepor_art::Icon input_icon(const aurora::binding::PhysicalInput &INPUT);
// true while the pad is the device used last
bool pad_in_use();
// a prompt in a word, for the state rows
std::string describe(const fepor_art::Prompt &PROMPT);

// TEXT with the first whole word WORD ("A" or "START") written as the game's code for that button, as long as the icons are not
// the GameCube's. TEXT is in the game's own codes
std::string with_button(const std::string &TEXT, const std::string &WORD, int CODE);

// for port_button_draw.cpp. everything below is made again when GENERATION changes: another device, option or binding, or a window
// that got small or large
unsigned int generation();
// the #P codes 0x27 to 0x38
constexpr int FIRST_CODE = 0x27, LAST_CODE = 0x38;
// what stands for a code now, no icons when the game's own cell stays
const fepor_art::Prompt &code_prompt(int CODE);
// the cell of the game's sheet for a rebound button of a GameCube pad, its first code and its width. false when it is the same one
bool adapter_cell(int CODE, int *CELL, int *CELLS);
// where the button of an action (0 to 5: A B X Y Z Start) is on the pad
fepor_corner::Place action_place(int ACTION);

// the state rows of a replay
struct Row {
  std::string KEY;
  std::string VALUE;
};
std::vector<Row> rows();

} // namespace fepor_icons

#endif
