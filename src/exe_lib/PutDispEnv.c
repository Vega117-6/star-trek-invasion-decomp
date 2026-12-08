#include "common.h"
/** PutDispEnv @ 0x80011C44 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
typedef struct { RECT_ disp; RECT_ screen; unsigned char isinter, isrgb24, pad0, pad1; } DISPENV_;
typedef struct { int (*f0)(); int (*f4)(); int (*addque2)(); int (*fc)(); int (*ctl)(); } GPUFN_;
extern char D_800102A0[];
extern GPUFN_ *D_80013F94;
extern int (*D_80013F98)();
extern unsigned char D_80013F9C, D_80013F9E, D_80013F9F;
extern DISPENV_ D_80014008_;
extern volatile unsigned short D_80014008, D_8001400A, D_8001400C, D_8001400E;
extern volatile long D_80014018;
extern volatile unsigned short D_80014010, D_80014012, D_80014014, D_80014016;
#define ADDR(T, G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
extern int get_dx(DISPENV_ *);
extern int GetVideoMode(void);
extern void *memcpy(void *, const void *, int);
DISPENV_ *PutDispEnv(DISPENV_ *env)
{
    int h0, v0, h1, v1, t;
    unsigned long mode = 0x08000000;
    if (D_80013F9E >= 2) D_80013F98(D_800102A0, env);
    D_80013F94->ctl(((D_80013F9C == 1 || D_80013F9C == 2) ? (((env->disp.y & 0xFFF) << 12) | (get_dx(env) & 0xFFF)) : (((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF))) | 0x05000000);
    if ((short)*ADDR(volatile unsigned short, D_80014010) != env->screen.x || (short)D_80014012 != env->screen.y ||
        (short)D_80014014 != env->screen.w || (short)D_80014016 != env->screen.h) {
        env->pad0 = GetVideoMode();
        { int u = env->screen.x; h0 = u * 10 + 0x260; }
        t = env->screen.y; v0 = env->pad0 ? t + 0x13 : t + 0x10;
        h1 = env->screen.w ? h0 + env->screen.w * 10 : h0 + 0xA00;
        v1 = env->screen.h ? v0 + env->screen.h : v0 + 0xF0;
        h0 = h0 < 0x1F4 ? 0x1F4 : (h0 > 0xCDA ? 0xCDA : h0);
        h1 = h1 < h0 + 0x50 ? h0 + 0x50 : (h1 > 0xCDA ? 0xCDA : h1);
        v0 = v0 < 0x10 ? 0x10 : (v0 > (env->pad0 ? 0x136 : 0x100) ? (env->pad0 ? 0x136 : 0x100) : v0);
        v1 = v1 < v0 + 2 ? v0 + 2 : (v1 > (env->pad0 ? 0x138 : 0x102) ? (env->pad0 ? 0x138 : 0x102) : v1);
        D_80013F94->ctl(0x06000000 | ((h1 & 0xFFF) << 12) | (h0 & 0xFFF));
        D_80013F94->ctl(0x07000000 | ((v1 & 0x3FF) << 10) | (v0 & 0x3FF));
    }
    if (D_80014018 != *(long *)&env->isinter ||
        (short)D_80014008 != env->disp.x || (short)D_8001400A != env->disp.y ||
        (short)D_8001400C != env->disp.w || (short)D_8001400E != env->disp.h) {
        env->pad0 = GetVideoMode();
        if (env->pad0 == 1) mode |= 0x08;
        if (env->isrgb24) mode |= 0x10;
        if (env->isinter) mode |= 0x20;
        if (D_80013F9F) mode |= 0x80;
        if (env->disp.w > 0x118) {
            if (env->disp.w <= 0x160) mode |= 0x01;
            else if (env->disp.w <= 0x190) mode |= 0x40;
            else if (env->disp.w <= 0x230) mode |= 0x02;
            else mode |= 0x03;
        }
        { int h = env->disp.h; int c; if (env->pad0) c = h < 0x121; else c = h < 0x101; if (c == 0) mode |= 0x24; }
        D_80013F94->ctl(mode);
    }
    memcpy((void *)&D_80014008, env, sizeof(DISPENV_));
    return env;
}
