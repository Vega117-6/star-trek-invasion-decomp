/** DrawOTagEnv @ 0x80011AF0 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { short x, y, w, h; } RECT_;
typedef struct { unsigned long tag; unsigned long code[15]; } DR_ENV_;
typedef struct { RECT_ clip; short ofs[2]; RECT_ tw; unsigned short tpage; unsigned char dtd, dfe, isbg, r0, g0, b0; DR_ENV_ dr_env; } DRAWENV_;
typedef struct { int (*f0)(); int (*f4)(); int (*addque2)(); int (*fc)(); int (*f10)(); int (*f14)(); int (*cwc)(); } GPUFN_;
extern char D_80010284[];
extern GPUFN_ *D_80013F94;
extern int (*D_80013F98)();
extern unsigned char D_80013F9E[];
extern void SetDrawEnv2(DR_ENV_ *, DRAWENV_ *);
void DrawOTagEnv(unsigned long *p, DRAWENV_ *env)
{
    if (D_80013F9E[0] >= 2) D_80013F98(D_80010284, p, env);
    SetDrawEnv2(&env->dr_env, env);
    env->dr_env.tag = (env->dr_env.tag & 0xFF000000) | ((unsigned long)p & 0xFFFFFF);
    D_80013F94->addque2(D_80013F94->cwc, &env->dr_env, 0x40, 0);
    *(DRAWENV_ *)(D_80013F9E + 0xE) = *env;
}
