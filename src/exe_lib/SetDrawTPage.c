/** SetDrawTPage @ 0x80010AD4 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { unsigned long tag; unsigned long code[1]; } DR_TPAGE_;
extern int GetGraphType(void);
void SetDrawTPage(DR_TPAGE_ *p, int dfe, int dtd, int tpage)
{
    ((unsigned char *)p)[3] = 1;
    p->code[0] = (GetGraphType() == 1 || GetGraphType() == 2)
        ? (0xe1000000 | (dtd ? 0x800 : 0) | (dfe ? 0x1000 : 0) | (tpage & 0x27ff))
        : (0xe1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9ff));
}
