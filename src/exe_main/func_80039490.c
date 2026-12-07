#include "common.h"

typedef struct { u8 pad[8]; s16 v[6]; s16 pad2[2]; s16 saved[6]; } Gauge;
typedef struct { u8 pad[0x2C]; s32 c2C; s32 c30; s32 pad34; s32 c38; } GaugeColors;
typedef struct { Gauge *gauge; u8 pad[0x50]; GaugeColors *colors; } Turret;
extern s32 g_FrameCounter;
extern s32 D_8005BEC8;
extern s16 D_8011E160;
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);

void func_80039490(Turret *t) {
    Gauge *g = t->gauge;
    GaugeColors *c = t->colors;
    s32 low = D_8005BEC8 < 0x3FC0;
    s16 v;
    s32 i;

    v = 0xDAC - (rsin(g_FrameCounter << 9) >> 4);
    g->v[2] = v * 2 / 3;
    if (low) {
        g->v[3] = rsin(g_FrameCounter << 7) > 0 ? 4000 : 1000;
        *(s32 *)((u8 *)c + 0x38) = 0x2020FF;
        g->v[1] = rsin(g_FrameCounter << 7) > 0 ? 4000 : 1000;
        *(s32 *)((u8 *)c + 0x30) = 0x2020FF;
    } else {
        g->v[3] = rsin(g_FrameCounter << 7) > 0 ? 4000 : 1000;
        *(s32 *)((u8 *)c + 0x38) = 0xA0A0A0;
        v = (rsin(g_FrameCounter << 9) >> 4) + 0xDAC;
        g->v[1] = v * 2 / 3;
        *(s32 *)((u8 *)c + 0x30) = 0x4FA9E8;
    }
    if (D_8011E160 != 0) {
        g->v[0] = rsin(g_FrameCounter << 8) > 0 ? 4000 : 1000;
        *(s32 *)((u8 *)c + 0x2C) = 0x2020FF;
    } else {
        v = (rcos(g_FrameCounter << 9) >> 4) + 0xDAC;
        g->v[0] = v * 2 / 3;
        *(s32 *)((u8 *)c + 0x2C) = 0x4FA9E8;
    }
    for (i = 0; i < 6; i++) g->saved[i] = g->v[i];
}
