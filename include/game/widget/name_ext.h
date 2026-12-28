// 0x20 byte name buffer whose string constructor (__ct__4NameFPCc) each unit defines inline where it uses it. the buffer
// is read as bytes by the constructor and as words by the callers that clear or compare it.
// include after a `#pragma cplusplus on`
#ifndef GAME_NAME_EXT_H
#define GAME_NAME_EXT_H
#ifdef __cplusplus
struct Name {
  union {
    char s[0x20];
    u32 w[8];
  };
  Name() {}
  Name(const char *t);
};
#endif
#endif
