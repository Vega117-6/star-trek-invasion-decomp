/** DumpDispEnv @ 0x80010E0C (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
typedef struct { RECT_ disp; RECT_ screen; unsigned char isinter, isrgb24, pad0, pad1; } DISPENV_;
extern int (*D_80013F98)();
extern char D_80010080[], D_8001009C[], D_800100B8[], D_800100C4[];
void DumpDispEnv(DISPENV_ *env)
{
    D_80013F98(D_80010080, env->disp.x, env->disp.y, env->disp.w, env->disp.h);
    D_80013F98(D_8001009C, env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    D_80013F98(D_800100B8, env->isinter);
    D_80013F98(D_800100C4, env->isrgb24);
}
