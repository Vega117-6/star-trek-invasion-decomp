/** Lib_PadCalcBufSize @ 0x8004BFBC (SLUS_009.24) [confirmed]
 * Read: sums ((+0xE3 +1)>>1)*4 + (+0xE9*5+3 &0xFFC) + 4 + +0xEC; size of the table buffer; only caller
 * Lib_PadQueryResult.
 */
#include "common.h"

typedef struct { u8 pad[0xE3]; u8 e3; u8 pad2[5]; u8 e9; u8 pad3[2]; s32 ec; } Pad;
s32 Lib_PadCalcBufSize(Pad *p) {
    s32 a;
    s32 b;
    a = ((p->e3 + 1) >> 1) * 4;
    b = ((p->e9 * 5 + 3) & ~3) + 4;
    return a + b + p->ec;
}
