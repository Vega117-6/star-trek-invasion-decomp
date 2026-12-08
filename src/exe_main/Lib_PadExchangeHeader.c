#include "common.h"
/** Lib_PadExchangeHeader @ 0x8004C910 (SLUS_009.24) [confirmed]
 * Read: sends one byte via Lib_PadRecvByte (byte given by the callback 0x80056390), accepts 0x5A or 0, otherwise
 * -9.
 */

s32 Lib_PadRecvByte(void *, s32);
extern s32 (*D_80056390)(void *, s32);
typedef struct { u8 pad[0x36]; u8 f36; u8 pad2[5]; u8 *f3C; } PP;
s32 Lib_PadExchangeHeader(PP *p) {
    s32 r, ret, a;
    a = 0;
    if ((*p->f3C >> 4) == 8) {
        a = p->f36 == 0;
    }
    r = Lib_PadRecvByte(p, D_80056390(p, a) & 0xFF);
    if (r == 0x5A || r == 0 || r < 0) ret = r; else ret = -9;
    return ret;
}
