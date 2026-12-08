#include "common.h"
/** Text_CopyWhitespace @ 0x80085970 (FRONTEND.OVL) [confirmed]
 * Copies spaces, tabs and line breaks from the read cursor to the write cursor, updating the line width
 * (0x800322F8 on the space string); a line break resets the width
 */

extern s32 Text_GetWidth(void *font);
extern u8 D_800740D8;
void Text_CopyWhitespace(s8 **src, u8 **dst, s32 *width) {
    s8 c;
    u8 t;

    while (**src != 0) {
        c = **src;
        if (c != 0x20) {
            t = c - 9;
            if (t >= 2) {
                return;
            }
        } else {
            *width += Text_GetWidth(&D_800740D8);
        }
        if (**src == 0xA) {
            *width = 0;
        }
        **dst = (u8)**src;
        *src += 1;
        *dst += 1;
    }
}
