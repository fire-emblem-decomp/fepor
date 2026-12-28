#include "m2c/m2c_prelude.h"
#include "game/proto/skill_text.h"
#include "game/proto/text_functions.h"
#include "game/system/database_tables.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027CBA0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\203w\203\213\203v\203\201\203b\203Z\201[\203W\202\252\223o\230^\202\263\202\352\202\304\202\242\202\334\202\271\202\361";
  P[5] = "\203X\203L\203\213\226\274\202\252\223o\230^\202\263\202\352\202\304\202\242\202\334\202\271\202\361";
}

// "no help message is registered" and "no skill name is registered"
#define NO_HELP "\203w\203\213\203v\203\201\203b\203Z\201[\203W\202\252\223o\230^\202\263\202\352\202\304\202\242\202\334\202\271\202\361"
#define NO_NAME "\203X\203L\203\213\226\274\202\252\223o\230^\202\263\202\352\202\304\202\242\202\334\202\271\202\361"

// the message of a key, or MISSING when it has none
static inline char *message_or(char *MISSING, char *KEY) {
  char *TEXT;
  if (KEY == NULL) {
    return MISSING;
  }
  TEXT = MessageGet(KEY);
  if (TEXT != NULL) {
    return TEXT;
  }
  return MISSING;
}

#pragma push
#pragma force_active on
// what a skill does, the text of the skill window
char *SkillGetInfo(void *SKILL) {
  char *MISSING = NO_HELP;
  return message_or(MISSING, PORT_BPTR(char, ((Tbl80375488 *)SKILL)->INFO_KEY));
}

// the same as a help text
char *SkillGetHelp(void *SKILL) {
  char *MISSING = NO_HELP;
  return message_or(MISSING, PORT_BPTR(char, ((Tbl80375488 *)SKILL)->HELP_KEY));
}

// the name of a skill
char *SkillGetName(void *SKILL) {
  char *MISSING = NO_NAME;
  return message_or(MISSING, PORT_BPTR(char, ((Tbl80375488 *)SKILL)->NAME_KEY));
}
#pragma pop
