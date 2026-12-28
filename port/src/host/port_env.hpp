#ifndef FEPOR_PORT_ENV_HPP
#define FEPOR_PORT_ENV_HPP

#include <cstdlib>
#include <cstring>

// whether the environment sets NAME to exactly VALUE, how the test runs switch things on and off. it looks at every call, so a
// caller in the game loop keeps the answer in a static
inline bool env_is(const char *NAME, const char *VALUE = "1") {
  const char *TEXT = std::getenv(NAME);
  return TEXT && std::strcmp(TEXT, VALUE) == 0;
}

#endif
