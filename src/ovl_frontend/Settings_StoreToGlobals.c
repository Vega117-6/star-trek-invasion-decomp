#include "common.h"
/** Settings_StoreToGlobals @ 0x80076C74 (FRONTEND.OVL) [confirmed]
 * Inverse of Settings_LoadFromGlobals: rewrites the globals and rebuilds the button map 0x8004F4F4-0x8004F52C
 * from table 0x8004F420 (step 0x1E) for each pad's chosen layout
 */

typedef struct { u8 b[28]; s16 h; } Rec;
typedef struct {
    u8 pad0[4]; u8 f4; u8 f5; u8 f6; u8 f7; s8 f8; s8 f9; u16 fA; u16 fC; u16 fE; u16 f10; u16 f12;
    s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; u8 f34; u8 f35; u8 f36;
} Src;
typedef struct { u8 pad0[0x48]; u8 b48; u8 b49; u8 b4A; u8 pad4B; s32 w4C; s32 w50; s32 w54; s32 w58; s32 w5C; s32 w60; s32 w64; u8 pad68[4]; s16 h6C; s16 h6E; s16 h70; s16 h72; u8 pad74[8]; s16 h7C; } Dst;
typedef struct { u8 pad[0x10]; Src *src; } Arg;

extern s16 D_80056B90;
extern s16 D_80056B92;
extern Dst D_8005BCE8;
extern s32 D_8005BD18;
extern s32 D_8005BD1C;
extern s32 D_8005BD20;
extern s16 D_8005BD2C;
extern s16 D_8005BD2E;
extern u16 D_8005BD50;
extern u16 D_8005BD52;
extern Rec D_8004F420[];
extern Rec D_8004F4F4;
extern Rec D_8004F512;

void Settings_StoreToGlobals(Arg *arg) {
    Src *s = arg->src;
    Dst *d = &D_8005BCE8;
    s32 t;
    D_8005BD50 = *(u16 *)((u8 *)s + 0x10);
    D_8005BD52 = *(u16 *)((u8 *)s + 0x12);
    D_8005BD18 = *(u16 *)((u8 *)s + 0xA);
    D_8005BD1C = *(u16 *)((u8 *)s + 0xC);
    D_8005BD20 = *(u16 *)((u8 *)s + 0xE);
    t = s->f8;
    if (D_80056B90 == 7) { if (t < 3) { t += 4; } else goto d1; }
    if (t >= 3) { d1: t -= 1; }
    D_8004F4F4 = D_8004F420[t];
    D_8005BD2C = t;
    t = s->f9;
    if (D_80056B92 == 7) { if (t < 3) { t += 4; } else goto d2; }
    if (t >= 3) { d2: t -= 1; }
    D_8004F512 = D_8004F420[t];
    D_8005BD2E = t;
    d->h72 = (s8)s->f4;
    d->h6C = (s8)s->f6;
    d->h6E = (s8)s->f7;
    d->h70 = (s8)s->f5;
    d->b48 = s->f34;
    d->b49 = s->f35;
    d->b4A = s->f36;
    d->w4C = s->f14;
    d->w50 = s->f18;
    d->w54 = s->f20;
    d->w58 = s->f24;
    d->w5C = s->f28;
    d->w60 = s->f2C;
    d->w64 = s->f30;
    d->h7C = s->f1C;
}
