#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);
#endif
#include "game/item/item_strings.h"
#include "game/unit/unit_ids.h"

// adds the kind of class a word names to a mask
void ClassKindsAddWord(u16 *KINDS, const char *WORD) {
    if (WORD != 0) {
        if (strcmp(WORD, STR_WORD_MAGE) == 0) {
            *KINDS |= CLASS_IS_MAGE;
            return;
        }
        if (strcmp(WORD, STR_WORD_FLY) == 0) {
            *KINDS |= CLASS_IS_FLIER;
            return;
        }
        if (strcmp(WORD, STR_WORD_KNIGHT) == 0) {
            *KINDS |= CLASS_IS_KNIGHT;
            return;
        }
        if (strcmp(WORD, STR_WORD_ARMOR) == 0) {
            *KINDS |= CLASS_IS_ARMOR;
            return;
        }
        if (strcmp(WORD, STR_WORD_ALIZE) == 0) {
            *KINDS |= CLASS_IS_LAGUZ;
            return;
        }
        if (strcmp(WORD, STR_WORD_HUMAN) == 0) {
            *KINDS |= CLASS_IS_HUMAN;
            return;
        }
        if (strcmp(WORD, STR_WORD_BEAST) == 0) {
            *KINDS |= CLASS_IS_BEAST;
            return;
        }
        if (strcmp(WORD, STR_WORD_DRAGON) == 0) {
            *KINDS |= CLASS_IS_DRAGON;
            return;
        }
        if (strcmp(WORD, STR_WORD_BIRD) == 0) {
            *KINDS |= CLASS_IS_BIRD;
            return;
        }
        if (strcmp(WORD, STR_WORD_FINAL) == 0) {
            *KINDS |= CLASS_IS_FINAL;
            return;
        }
        if (strcmp(WORD, STR_WORD_HERO) == 0) {
            *KINDS |= CLASS_IS_HERO;
            return;
        }
        if (strcmp(WORD, STR_WORD_BOSS) == 0) {
            *KINDS |= CLASS_IS_BOSS;
            return;
        }
        if (strcmp(WORD, STR_WORD_DOORBREAK) == 0) {
            *KINDS |= CLASS_IS_DOOR;
        }
    }
}
