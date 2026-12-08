#include "common.h"
/** SetDrawEnv2 @ 0x800124F4 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
typedef struct { unsigned long tag; unsigned long code[15]; } DR_ENV_;
typedef struct { RECT_ clip; short ofs[2]; RECT_ tw; unsigned short tpage; unsigned char dtd, dfe, isbg, r0, g0, b0; DR_ENV_ dr_env; } DRAWENV_;
extern unsigned long get_cs(short, short);
extern unsigned long get_ce(short, short);
extern unsigned long get_ofs(short, short);
extern unsigned long get_mode(int, int, unsigned short);
extern unsigned long get_tw(RECT_ *);
extern short D_80013FA0, D_80013FA2;
void SetDrawEnv2(DR_ENV_ *dr_env, DRAWENV_ *env)
{
    unsigned long *p = (unsigned long *)dr_env;
    RECT_ rect;
    int n;
    dr_env->code[0] = get_cs(env->clip.x, env->clip.y);
    dr_env->code[1] = get_ce(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    dr_env->code[2] = get_ofs(env->ofs[0], env->ofs[1]);
    dr_env->code[3] = get_mode(env->dfe, env->dtd, env->tpage);
    dr_env->code[4] = get_tw(&env->tw);
    dr_env->code[5] = 0xE6000000;
    n = 7;
    if (env->isbg) {
        rect.x = env->clip.x;
        rect.y = env->clip.y;
        rect.w = env->clip.w;
        rect.h = env->clip.h;
        rect.w = rect.w < 0 ? 0 : (rect.w > D_80013FA0 - 1 ? D_80013FA0 - 1 : rect.w);
        rect.h = rect.h < 0 ? 0 : (rect.h > D_80013FA2 - 1 ? D_80013FA2 - 1 : rect.h);
        if ((rect.x & 0x3F) || (rect.w & 0x3F)) {
            rect.x -= env->ofs[0];
            rect.y -= env->ofs[1];
            p[n++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            p[n++] = *(long *)&rect.x;
            p[n++] = *(long *)&rect.w;
            rect.x += env->ofs[0];
            rect.y += env->ofs[1];
        } else {
            p[n++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            p[n++] = *(long *)&rect.x;
            p[n++] = *(long *)&rect.w;
        }
    }
    ((unsigned char *)p)[3] = n - 1;
}
