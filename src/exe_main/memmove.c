#include "common.h"
/** memmove @ 0x800437E0 (SLUS_009.24) [confirmed]
 * Classic memmove: copies forward if dst<src, otherwise backward; only caller is the sprintf formatter.
 */

void *memmove(u8 *dest, u8 *src, s32 count) {
    if (dest >= src) {
        if (count-- > 0) {
        back:
            dest[count] = src[count];
            if (count-- > 0) goto back;
        }
    } else {
        if (count-- > 0) {
        fwd:
            *dest++ = *src++;
            if (count-- > 0) goto fwd;
        }
    }
    return dest;
}
