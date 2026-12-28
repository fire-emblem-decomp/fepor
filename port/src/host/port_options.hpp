#ifndef FEPOR_PORT_OPTIONS_HPP
#define FEPOR_PORT_OPTIONS_HPP

#include "game/port_options.h"

#include <string>

// the registry's types, shared by port_options.cpp and the settings window
namespace fepor_options {

enum class Type { Bool, Int, Float, Choice };

// where the current value comes from: the default, options.json, or --set and FEPOR_SET
enum class Layer { Default, Saved, Override };

struct Value {
  int I = 0;
  float F = 0;
  bool operator==(const Value &OTHER) const { return I == OTHER.I && F == OTHER.F; }
};

struct Def {
  FeporOption ID;
  const char *NAME;
  const char *GROUP;
  const char *DESC;
  Type TYPE;
  Value DEFAULT;
  float MIN;
  float MAX;
  // choice labels separated by '|', the choice index is the option's value
  const char *CHOICES;
  // not shown in the settings window and never written to options.json
  bool SESSION;
  // read once at start up, so a change made in the settings window needs a restart
  bool RESTART = false;
  // the choice indexes in the order the menus list them, when that is not the order of CHOICES. the index is what options.json
  // holds, so a list may be sorted but CHOICES never changes its order
  const int *LISTED = nullptr;
};

const Def &def(int ID);
Value value(int ID);
// the value the option had when the game started
Value start_value(int ID);
Layer layer(int ID);
// the effective value as text, a bool as 0 or 1 and a choice as its label
std::string text(int ID);
// sets the saved value, applies it and writes options.json. false when the option is overridden
bool set_saved(int ID, const Value &VALUE);
// sets the saved value for the game's own PC Settings page. it counts at once, aurora hears of it at the next
// fepor_options_commit and options.json at the next save_staged. false for an overridden or a session option
bool stage(int ID, const Value &VALUE);
void save_staged();
// the path of options.json, empty when the run has no user directory
std::string options_file_path();
// drops the saved value
void reset_saved(int ID);
std::string choice_label(const Def &DEF, int INDEX);
int choice_count(const Def &DEF);
// the choice at a place of the list, and the place of a choice
int listed_choice(const Def &DEF, int PLACE);
int listed_place(const Def &DEF, int CHOICE);

} // namespace fepor_options

#endif
