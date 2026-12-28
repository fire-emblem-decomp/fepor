#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/map/snowflake.h"

// a new snowflake
void SnowflakeInit(void *FLAKE) {
  ((Snowflake *)FLAKE)->next = NULL;
  ((Snowflake *)FLAKE)->prev = NULL;
}
