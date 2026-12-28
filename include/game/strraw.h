// the 12 byte string object (size, capacity, data). the original source's string class is not recovered,
// so files that only pass these by pointer or fill the fields use this plain struct
// (the c++ class with constructors is Str in str.h)
#ifndef GAME_STRRAW_H
#define GAME_STRRAW_H
typedef struct StrRaw {
  u32 size;
  u32 cap;
  char *data;
} StrRaw;

// same object where the code treats the buffer as bytes
typedef struct StrBytes {
  u32 size;
  u32 cap;
  u8 *data;
} StrBytes;

PORT_LAYOUT(StrRawSizeCheck, sizeof(StrRaw) == 0xC)
PORT_LAYOUT(StrBytesSizeCheck, sizeof(StrBytes) == 0xC)
PORT_LAYOUT(StrRawDataCheck, PORT_OFFSET(StrRaw, data) == 8)
PORT_LAYOUT(StrBytesDataCheck, PORT_OFFSET(StrBytes, data) == 8)

#ifndef __MWERKS__
PORT_C_BEGIN
s32 StrFindChars(const StrRaw *STRING, const char *NEEDLE, u32 START, u32 LENGTH);
void StrSubstring(StrRaw *RESULT, const StrRaw *SOURCE, u32 START, u32 LENGTH);
StrRaw *port_str_init(StrRaw *STRING, const char *TEXT);
StrRaw *port_str_destroy(StrRaw *STRING, s16 FLAGS);
PORT_C_END
#endif
#endif
