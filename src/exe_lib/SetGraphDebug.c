/** SetGraphDebug @ 0x80011150 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern char D_80010150[];
extern int (*D_80013F98)();
extern unsigned char D_80013F9C, D_80013F9F;
extern unsigned char D_80013F9E[];
int SetGraphDebug(int level)
{
    int old = D_80013F9E[0];
    D_80013F9E[0] = level;
    if ((unsigned char)level) D_80013F98(D_80010150, (unsigned char)level, D_80013F9C, D_80013F9F);
    return old;
}
