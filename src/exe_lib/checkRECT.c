#include "common.h"
/** checkRECT @ 0x800113E4 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
extern int (*D_80013F98)();
extern unsigned char D_80013F9E;
extern short D_80013FA0, D_80013FA2;
extern char D_800101D4[], D_800101E0[], D_800101F4[];
void checkRECT(char *s, RECT_ *r)
{
    switch (D_80013F9E) {
    case 1:
        if (r->w > D_80013FA0 || r->w + r->x > D_80013FA0 ||
            r->y > D_80013FA2 || r->y + r->h > D_80013FA2 ||
            r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            D_80013F98(D_800101D4, s);
            D_80013F98(D_800101E0, r->x, r->y, r->w, r->h);
        }
        break;
    case 2:
        D_80013F98(D_800101F4, s);
        D_80013F98(D_800101E0, r->x, r->y, r->w, r->h);
        break;
    }
}
