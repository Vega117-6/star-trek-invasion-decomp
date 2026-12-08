#include "common.h"
/** Lib_PadResolvePort @ 0x8004D35C (SLUS_009.24) [confirmed]
 * Callback registered at 0x8005639C. In the Pad* APIs it uses the high part of the selector to choose the port
 * state: 0x8006C068 for the first, 0x8006C158 for the second.
 */

typedef struct { u8 pad[0xF0]; } Ent;
extern Ent D_8006C068[];
Ent *Lib_PadResolvePort(s32 n) {
    Ent *p;
    p = D_8006C068;
    if (n & 0xF0) {
        p++;
    }
    return p;
}
