/** Text_ReadLine @ 0x800AECD8 (GAME.OVL) [confirmed]
 * Copies characters up to NUL, 0x1a, LF or CR and terminates the string.
 */
#include "common.h"

u8 *Text_ReadLine(u8 *src, u8 *dst) {
    u8 *p = src;
    u32 c;
    for (;;) {
        c = *p++;
        *dst = c;
        if (c == 0) goto end;
        if (c == 0x1A) goto end;
        if (c == 0xA) goto end;
        if (c == 0xD) {
    end:
            *dst = 0;
            break;
        }
        dst++;
    }
    return p;
}
