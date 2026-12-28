#ifndef GAME_DATABASE_STRINGS_H
#define GAME_DATABASE_STRINGS_H

PORT_C_BEGIN
extern char lbl_80271288[];
PORT_C_END

// the parts of FE8Data.bin
#define STR_DIVINE_DATA (lbl_80271288 + 0x8)
#define STR_KIZNA_DATA (lbl_80271288 + 0x13)
#define STR_GROUP_DATA (lbl_80271288 + 0x1D)
#define STR_CHAPTER_DATA (lbl_80271288 + 0x27)
#define STR_EFFECT_DATA (lbl_80271288 + 0x33)
#define STR_ANIM_DATA (lbl_80271288 + 0x3E)
#define STR_TERRAIN_DATA (lbl_80271288 + 0x47)
#define STR_RELIANCE_DATA (lbl_80271288 + 0x53)
#define STR_SKILL_DATA (lbl_80271288 + 0x60)
#define STR_ITEM_DATA (lbl_80271288 + 0x6A)
#define STR_JOB_DATA (lbl_80271288 + 0x73)
#define STR_PERSON_DATA (lbl_80271288 + 0x89)
#define STR_DATABASE_HEAD (lbl_80271288 + 0x94)
// "/F" is at the end of the ids of classes for women
#define STR_FEMALE_CLASS (lbl_80271288 + 0x7B)
#define STR_SID_FEMALE (lbl_80271288 + 0x7E)
#define STR_FE8ANIM_BIN (lbl_80271288 + 0xCF)
#define STR_FE8EFFECT_BIN (lbl_80271288 + 0xDB)

// what the loader prints: when and by whom the data was made last, a line for each part before it starts and one word behind it
#define STR_DATA_DATE (lbl_80271288 + 0xA1)
#define STR_DATA_AUTHOR (lbl_80271288 + 0xB6)
#define STR_NEW_LINE (lbl_80271288 + 0xCB)
#define STR_SUCCESS (lbl_80271288 + 0x10B)
#define STR_READING_SKILLS (lbl_80271288 + 0xE9)
#define STR_READING_PERSONS (lbl_80271288 + 0x113)
#define STR_READING_CLASSES (lbl_80271288 + 0x139)
#define STR_READING_ITEMS (lbl_80271288 + 0x159)
#define STR_READING_ANIMATIONS (lbl_80271288 + 0x17D)
#define STR_READING_SUPPORTS (lbl_80271288 + 0x1AB)
#define STR_READING_AFFINITIES (lbl_80271288 + 0x1CD)
#define STR_READING_TERRAIN (lbl_80271288 + 0x1F1)
#define STR_READING_EFFECTS (lbl_80271288 + 0x211)
#define STR_READING_CHAPTERS (lbl_80271288 + 0x23B)
#define STR_READING_GROUPS (lbl_80271288 + 0x265)
#define STR_READING_BONDS (lbl_80271288 + 0x287)
#define STR_DATA_DONE (lbl_80271288 + 0x2A3)
#define STR_DATA_LINE (lbl_80271288 + 0x2CD)

#endif
