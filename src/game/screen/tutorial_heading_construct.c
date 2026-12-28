#include "m2c/m2c_prelude.h"
#include "game/screen/tutorial_entries.h"
#include "game/proto/screen_functions.h"

// the constructor of a heading in the guide
void TutorialHeadingConstruct(TutorialEntry *ENTRY) {
  ENTRY->LESSON = TUTORIAL_HEADING;
}
