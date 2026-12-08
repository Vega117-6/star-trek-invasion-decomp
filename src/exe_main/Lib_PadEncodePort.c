#include "common.h"
/** Lib_PadEncodePort @ 0x8004D324 (SLUS_009.24) [confirmed]
 * Callback registered at 0x80056398. Returns 0x10 for state 0x8006C068, 0x20 for 0x8006C158 and 0xFF for the
 * other pointers.
 */

typedef struct { u8 pad[0xF0]; } Ent;
extern Ent D_8006C068[];
s32 Lib_PadEncodePort(Ent *p) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (p == &D_8006C068[i]) {
            return (i + 1) << 4;
        }
    }
    return 0xFF;
}
