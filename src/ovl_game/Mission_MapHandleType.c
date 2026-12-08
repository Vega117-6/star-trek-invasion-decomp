#include "common.h"
/** Mission_MapHandleType @ 0x80096154 (GAME.OVL) [confirmed]
 * Translates the type code (0, 1, 0x16 -> 2); for unknown values prints 'oh dear dear' and returns 0xffff.
 */

extern void Debug_Print(char *message);
extern char D_8006C630[];
s32 Mission_MapHandleType(s32 handle) {
    handle &= 0xFFFF;
    if (handle == 0x16) goto two;
    if (handle < 0x17) {
        if (handle == 0) goto zero;
        if (handle == 1) return 1;
    }
    goto invalid;
zero:
    return 0;
two:
    return 2;
invalid:
    Debug_Print(D_8006C630);
    return 0xFFFF;
}
