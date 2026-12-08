#include "common.h"
/** SetDrawLoad @ 0x80010BE8 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
typedef struct { unsigned long tag; unsigned long code[16]; } DR_LOAD_;
void SetDrawLoad(DR_LOAD_ *p, RECT_ *rect)
{
    int n = (rect->w * rect->h + 1) / 2;
    int len = n + 4;
    if ((unsigned)n >= 13) len = 0;
    ((unsigned char *)p)[3] = len;
    p->code[0] = 0xA0000000;
    p->code[1] = *(long *)&rect->x;
    p->code[2] = *(long *)&rect->w;
    p->code[len - 1] = 0x01000000;
}
