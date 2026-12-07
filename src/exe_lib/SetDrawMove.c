/** SetDrawMove @ 0x80010B88 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
typedef struct { unsigned long tag; unsigned long code[5]; } DR_MOVE_;
void SetDrawMove(DR_MOVE_ *p, RECT_ *rect, int x, int y)
{
    int len = 5;
    if (rect->w == 0 || rect->h == 0) len = 0;
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    ((unsigned char *)p)[3] = len;
    p->code[2] = *(unsigned long *)&rect->x;
    p->code[3] = (y << 16) | (x & 0xffff);
    p->code[4] = *(unsigned long *)&rect->w;
}
