/** _drs @ 0x80013084 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
extern short D_80013FA0, D_80013FA2;
extern volatile unsigned long *D_8001406C, *D_80014070, *D_80014074, *D_80014078, *D_8001407C;
extern int set_alarm(void);
extern int get_alarm(void);
int _drs(RECT_ *rect, unsigned long *p)
{
    int size, n, i;
    set_alarm();
    rect->w = rect->w < 0 ? 0 : (rect->w > D_80013FA0 ? D_80013FA0 : rect->w);
    rect->h = rect->h < 0 ? 0 : (rect->h > D_80013FA2 ? D_80013FA2 : rect->h);
    size = (rect->w * rect->h + 1) / 2;
    if (size <= 0) return -1;
    i = size >> 4;
    { int t = i; i = size - (t << 4); n = t; }
    while (!(*D_80014070 & 0x4000000)) {
        if (get_alarm()) return -1;
    }
    *D_80014070 = 0x4000000;
    *D_8001406C = 0x1000000;
    *D_8001406C = 0xC0000000;
    *D_8001406C = *(unsigned long *)&rect->x;
    *D_8001406C = *(unsigned long *)&rect->w;
    while (!(*D_80014070 & 0x8000000)) {
        if (get_alarm()) return -1;
    }
    for (i--; i != -1; i--) *p++ = *D_8001406C;
    if (n) {
        *D_80014070 = 0x4000003;
        *D_80014074 = (unsigned long)p;
        *D_80014078 = (n << 16) | 0x10;
        *D_8001407C = 0x1000200;
    }
    return 0;
}
