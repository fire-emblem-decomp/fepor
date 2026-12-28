#include <string>
#include <vector>

#include "game/port_text_log.h"
#include "port_text_log.hpp"

namespace {

// both game text routines run on the window thread
std::vector<std::string> DRAWING;
std::vector<std::string> DRAWN;
bool KEEP;

}

extern "C" void port_text_keep(void) {
  KEEP = true;
}

extern "C" void port_text_drawn(const char *TEXT) {
  if (KEEP && TEXT && *TEXT && DRAWING.size() < 2000) DRAWING.emplace_back(TEXT);
}

extern "C" void port_text_frame(void) {
  DRAWN.swap(DRAWING);
  DRAWING.clear();
}

const std::vector<std::string> &port_text_last() {
  return DRAWN;
}
