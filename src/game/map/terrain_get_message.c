#include "m2c/m2c_prelude.h"
#include "game/proto/map_functions.h"
#include "game/proto/text_functions.h"
#include "game/system/database_tables.h"

// the name of a terrain in the language of the game
#ifdef __MWERKS__
char *TerrainGetMessage(void *OBJECT)
#else
char *TerrainGetMessage(const Tbl8037548C *OBJECT)
#endif
{
  const Tbl8037548C *TERRAIN = (const Tbl8037548C *)OBJECT;
  return MessageGet(PORT_BPTR(char, TERRAIN->MNAME));
}
