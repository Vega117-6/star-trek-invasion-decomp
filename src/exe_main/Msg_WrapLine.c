#include "common.h"
/** Msg_WrapLine @ 0x80033AD4 (SLUS_009.24) [confirmed]
 * Accumulates words (buffer 0x8005AB70, width via Text_GetWidth) while the sum stays below param_2; returns the
 * number of characters that fit. Only caller: Msg_Update.
 */

extern u8 D_8005AB70[];
s32 strlen(u8 *s);
s32 Text_GetWidth(u8 *s);

s32 Msg_WrapLine(u8 *text, s32 maxWidth) {
    s32 count;
    s32 width;
    u8 *cur;
    s32 more;
    s32 len;
    s32 w;
    u8 *src;
    u8 *dst;
    u8 c;
    s32 w2;
    u8 *buf;
    u8 *src2;
    u8 *dst2;

    strlen(text);
    count = 0;
    width = 0;
    cur = text;
    more = 1;
    do {
        buf = D_8005AB70;
        len = 0;
        if (*cur == 0x20) {
            w = 0x20;
            src = cur;
            dst = buf;
            do {
                *dst = *src;
                src++;
                len++;
                dst++;
            } while (*src == w);
        }
        buf[len] = 0;
        if (len != 0) {
            w2 = width + Text_GetWidth(buf);
            if (w2 <= maxWidth) {
                width = w2;
                count += len;
                cur += len;
            } else {
                more = 0;
            }
        }
        if (more) {
            buf = D_8005AB70;
            len = 0;
            dst2 = buf;
            src2 = cur;
            while (1) {
                w = *src2; c = w;
                if (c == 0) {
                    more = 0;
                    break;
                }
                if (c == 0x20) {
                    break;
                }
                src2++;
                *dst2 = c;
                dst2++;
                len++;
            }
            buf[len] = 0;
            w2 = width + Text_GetWidth(buf);
            if (w2 < maxWidth) {
                width = w2;
                count += len;
                cur += len;
            } else {
                more = 0;
            }
        }
    } while (more);
    return count;
}
