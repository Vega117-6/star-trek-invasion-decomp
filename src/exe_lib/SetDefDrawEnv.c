#include "common.h"
/** SetDefDrawEnv @ 0x800104C0 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
typedef struct { unsigned long tag; unsigned long code[15]; } DR_ENV_;
typedef struct { RECT_ clip; short ofs[2]; RECT_ tw; unsigned short tpage; unsigned char dtd, dfe, isbg, r0, g0, b0; DR_ENV_ dr_env; } DRAWENV_;
extern int GetVideoMode(void);
extern int GetGraphType(void);
DRAWENV_ *SetDefDrawEnv(DRAWENV_ *env, int x, int y, int w, int h)
{
    int mode = GetVideoMode();
    env->clip.x = x;
    env->clip.y = y;
    env->clip.w = w;
    env->tw.x = 0;
    env->tw.y = 0;
    env->tw.w = 0;
    env->tw.h = 0;
    env->r0 = 0;
    env->g0 = 0;
    env->b0 = 0;
    env->dtd = 1;
    env->clip.h = h;
    if (mode) env->dfe = h < 289; else env->dfe = h < 257;
    env->ofs[0] = x;
    env->ofs[1] = y;
    if (GetGraphType() != 1) GetGraphType();
    env->tpage = 10;
    env->isbg = 0;
    return env;
}
