#ifndef FEPOR_PORT_CONTROLS_HPP
#define FEPOR_PORT_CONTROLS_HPP

#include "port_button_art.hpp"
#include "port_pc_text.hpp"

#include <aurora/binding.hpp>

#include <string>
#include <vector>

// what the other host files need from the controls code
namespace fepor_controls {

// opens and closes the port's page, Back by default. it is in the pad's conflict group, so an input bound to a pad control is taken
// off it and the other way round
aurora::binding::ControlId menu_control();
// whether the game reads the control. aurora gives every button a control of its own as well, which the game never asks for
bool game_control(aurora::binding::ControlId ID);

// writes the layout of an Xbox or Nintendo pad into its profile, both by the label on the button as the game's own prompts
// name it. false for any other pad, which keeps Aurora's layout. a fresh pad gets it when it connects, and Reset controller
// calls it after pad::reset_to_defaults
bool seed_controller(aurora::input::SourceId SOURCE);

// what is bound to a slot ("a", "l", "stick_up" and so on, see build_slots) on the keyboard or on the
// controller of port 1
std::vector<aurora::binding::Binding> slot_bindings(const char *SLOT, bool KEYBOARD);
// the controller of port 1, or null
SDL_Gamepad *port_gamepad();

// the Controls page (port_page.cpp). a slot is one thing the game reads, bound once per column in an Aurora
// profile. the menu slot's key is always F1
enum class Column { Keyboard, Controller };

// one input of a slot: its icon (fepor_icons::input_icon), or its name in the codes of the game's font for an input without one
struct Label {
  fepor_art::Icon ICON;
  std::string TEXT;
};

int slot_count();
const char *slot_key(int SLOT);
int menu_slot();
std::vector<Label> labels(int SLOT, Column COLUMN, fepor_pc::Lang LANG);

// the next key, mouse button, controller button or stick direction is bound to the slot
bool wait_for_input(int SLOT, Column COLUMN);
void stop_waiting();
bool waiting(int SLOT, Column COLUMN);
bool waiting();
// what the last wait ran into: a key the port needs itself, or an input that can't be bound there
enum class Notice { None, Taken, Refused };
Notice notice();

// false when the controller in play, or the keyboard without one, has nothing that confirms, which the game can't do without
bool can_confirm();

void clear(int SLOT, Column COLUMN);
void clear_all(Column COLUMN);
void reset_all(Column COLUMN);

// the controller on port 1: 0 is the first one that connects, 1 none, then every connected one by name. the name at 0 is the
// one Auto found, or empty
bool controller_connected();
std::vector<std::string> ports(int *NOW);
void choose_port(int CHOICE);

struct Settings {
  float STICK;
  float CAMERA;
  float TRIGGER;
};
// false without a controller. a change counts at once and is written by save_settings
bool read_settings(Settings *OUT);
void change_settings(const Settings &NEW);
void save_settings();

// once per drawn frame of the page
void page_frame();

} // namespace fepor_controls

#endif
