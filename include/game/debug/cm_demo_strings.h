#ifndef GAME_CM_DEMO_STRINGS_H
#define GAME_CM_DEMO_STRINGS_H

// one string pool for mwcc, split on the host, where the texts below are in lbl_80279265
PORT_C_BEGIN
#ifdef __MWERKS__
extern char lbl_80279248[];
#define STRING_AT_80279248(N) (lbl_80279248 + (N))
#else
extern char lbl_80279248[0x1d];
extern char lbl_80279265[];
#define STRING_AT_80279248(N) (lbl_80279265 + ((N) - 0x1D))
#endif
PORT_C_END

#define STR_DEMO_SCRIPT STRING_AT_80279248(0x26) // "scripts/demo.cmb"
#define STR_DEMO_MAIN STRING_AT_80279248(0x37) // "ScriptDemoMain"

#endif
