#include "m2c/m2c_prelude.h"
#include "game/menu/unit_status_strings.h"
#include "game/proto/text_functions_apart.h"
#include "game/save/system_record.h"
#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
#endif

// the path of a file that there is one of for each language: the folder and the file, with D_, F_, S_ or I_ between the two for
// the languages other than english
void LanguagePath(char *PATH, const char *FOLDER, const char *FILE_NAME) {
  char TEXT[0x100];

  strcpy(TEXT, FOLDER);
  switch (SYSTEM_RECORD.lang) {
  case 0:
  case 1:
    break;
  case 2:
    strcat(TEXT, lbl_802756EC + 0x51);
    break;
  case 3:
    strcat(TEXT, lbl_802756EC + 0x54);
    break;
  case 5:
    strcat(TEXT, lbl_802756EC + 0x5A);
    break;
  case 4:
    strcat(TEXT, lbl_802756EC + 0x57);
    break;
  }
  strcat(TEXT, FILE_NAME);
  strcpy(PATH, TEXT);
}
