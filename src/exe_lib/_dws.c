#include "common.h"
/** _dws @ 0x80012E48 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
extern short D_80013FA0, D_80013FA2;
extern volatile unsigned long *D_8001406C, *D_80014070, *D_80014074, *D_80014078, *D_8001407C;
extern int set_alarm(void);
extern int get_alarm(void);
int _dws(RECT_ *rect, unsigned long *p)
{
    int size, n, mode, i, num;
    mode = 0;
    set_alarm();
    rect->w = rect->w < 0 ? 0 : (rect->w > D_80013FA0 ? D_80013FA0 : rect->w);
    rect->h = rect->h < 0 ? 0 : (rect->h > D_80013FA2 ? D_80013FA2 : rect->h);
    num = rect->w * rect->h + 1; num += (unsigned int)num >> 31; size = num >> 1;
    i = num >> 5;
    if (size <= 0) return -1;
    { int u = i; i = size - (u << 4); n = u; }
    while (!(*D_80014070 & 0x4000000)) {
        if (get_alarm()) return -1;
    }
    *D_80014070 = 0x4000000;
    *D_8001406C = 0x1000000;
    *D_8001406C = mode ? 0xB0000000 : 0xA0000000;
    *D_8001406C = *(unsigned long *)&rect->x;
    *D_8001406C = *(unsigned long *)&rect->w;
    for (i--; i != -1; i--) { num = *p++; *D_8001406C = num; }
    if (n) {
        *D_80014070 = 0x4000002;
        *D_80014074 = (unsigned long)p;
        *D_80014078 = (n << 16) | 0x10;
        *D_8001407C = 0x1000201;
    }
    return 0;
}
