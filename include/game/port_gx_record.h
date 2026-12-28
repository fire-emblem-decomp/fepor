#ifndef FEPOR_PORT_GX_RECORD_H
#define FEPOR_PORT_GX_RECORD_H

// a display list that is played as soon as it ends (port/src/aurora/port_gx_record.cpp)
#ifdef __cplusplus
extern "C" {
#endif

// GXBeginDisplayList and GXEndDisplayList, but the gx library goes on from the end of the list
void fepor_gx_record_begin(void *LIST, unsigned int SIZE);
unsigned int fepor_gx_record_end(void);
// the list that ended last is not played after all, so the library goes back to its start
void fepor_gx_record_drop(void);

#ifdef __cplusplus
}
#endif

#endif
