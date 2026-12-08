#include "common.h"
/** Text_ReadWord @ 0x800858B0 (FRONTEND.OVL) [confirmed]
 * Copies the next word (up to a space, tab/line break or end) from cursor *param_1 into param_2 and returns its
 * length
 */

s32 Text_ReadWord(u8 **src, u8 *dst) {
    u8 *p;
    s32 n;

    p = *src;
    n = 0;
    if (*(s8 *)p != 0) {
        if (*(s8 *)p != ' ') {
            do {
                u8 c = *p;
                if (c == '\t' || c == '\n') {
                    break;
                }
                *dst++ = c;
                p = ++*src;
                n++;
                if (*(s8 *)p == 0) {
                    break;
                }
            } while (*(s8 *)p != ' ');
        }
    }
    *dst = 0;
    return n;
}
