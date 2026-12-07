/** Script_Cmd_FadeVortexColors @ 0x800A3D7C (GAME.OVL) [confirmed]
 * Cmd 94, 5 args: on the object 0x80058db4 (vortex) duration +0x96=a4*30, starting RGB colours (a0,a2) in
 * +0x98..+0xac and 16-bit steps toward a1/a3 in +0xb0..+0xba. 1 use (MISS13A, 90).
 */
#include "common.h"

typedef struct Vortex {
    u8 pad[0x96];
    volatile u16 duration;
    volatile s32 r0;
    volatile s32 g0;
    volatile s32 b0;
    volatile s32 r1;
    volatile s32 g1;
    volatile s32 b1;
    s16 dr0;
    s16 dg0;
    s16 db0;
    s16 dr1;
    s16 dg1;
    s16 db1;
} Vortex;

extern Vortex *D_80058DB4;

s32 Script_Cmd_FadeVortexColors(void *ctx, s32 *args) {
    s32 c0, c1, c2, c3, t, b;
    s32 q0, q1, q2, q3, q4, q5;
    Vortex *v;
    s32 g1;
    u16 d;

    c0 = *args;
    args++;
    c1 = *args;
    args++;
    c2 = *args;
    do { v = D_80058DB4; } while (0);
    args++;
    c3 = *args;
    t = args[1];
    do { do { g1 = c1 & 0xFF00; } while (0); } while (0);
    if (v != 0) {
        v->duration = t * 30;
        v->r0 = (c0 & 0xFF) << 8;
        q0 = v->r0;
        q0 = ((c1 & 0xFF) << 8) - q0;
        q0 = q0 / v->duration;
        v->g0 = c0 & 0xFF00;
        q1 = v->g0;
        q1 = g1 - q1;
        q1 = q1 / v->duration;
        v->b0 = (s32)((u32)(c0 & 0xFF0000) >> 8);
        q2 = v->b0;
        b = (s32)((u32)(c1 & 0xFF0000) >> 8); q2 = b - q2;
        q2 = q2 / v->duration;
        v->r1 = (c2 & 0xFF) << 8;
        q3 = v->r1;
        q3 = ((c3 & 0xFF) << 8) - q3;
        q3 = q3 / v->duration;
        v->g1 = c2 & 0xFF00;
        q4 = v->g1;
        g1 = c3 & 0xFF00; q4 = g1 - q4;
        q4 = q4 / v->duration;
        v->b1 = (s32)((u32)(c2 & 0xFF0000) >> 8);
        q5 = v->b1;
        do { d = v->duration; } while (0);
        b = (s32)((u32)(c3 & 0xFF0000) >> 8); q5 = b - q5;
        q5 = q5 / d;
        v->dr0 = q0;
        v->dg0 = q1;
        v->db0 = q2;
        v->dr1 = q3;
        v->dg1 = q4;
        v->db1 = q5;
    }
    return 1;
}
