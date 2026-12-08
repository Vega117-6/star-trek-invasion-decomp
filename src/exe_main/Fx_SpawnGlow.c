#include "common.h"
/** Fx_SpawnGlow @ 0x80027188 (SLUS_009.24) [confirmed]
 * takes one of the 10 slots of 0x8005B960 (counter 0x8005BBB8, max 10): direction relative to the camera
 * (ApplyTransposeMatrixLV with DAT_80058c98+0x58, normalised) is compared with the dot product Math_DotProduct
 * with (0,0,0xFFF); if an active slot has a difference <300 and its timer +0x18 is active, it re-arms it to 11
 * and returns; if it is growing, returns; otherwise a new slot: pos +0..8, size 0, step +0x10=0x41A, max
 * +0x14=0x1E00, hold +0x16=11, delay +0x38=15, dot at +0x34, colour Color_InitFade from 0 to 0x40B040
 * (param_2==3, green) or 0xA08080 (bluish) in 0x1E steps; callers Ship_StartWarpIn and Ship_UpdateWarpOut (warp
 * glow).
 */

typedef struct { s32 vx, vy, vz, pad; } Vec4;
typedef struct Cam { u8 pad0[8]; s32 x; s32 y; s32 z; u8 pad1[0x44]; s32 mtx[1]; } Cam;
typedef struct Glow {
    s32 x, y, z;
    s32 f0C;
    s32 f10;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 active;
    s32 color[6];
    s16 dot;
    s16 f36;
    s16 f38;
    s16 pad2;
} Glow;
typedef struct GlowPool {
    Glow g[10];
    s32 count;
} GlowPool;
extern Cam *g_CurrentCamera;
extern GlowPool D_8005B960;
extern s16 D_8005B97A;
void ApplyTransposeMatrixLV(void *m, void *a, void *b);
void Math_NormalizeVector(void *a, void *b);
s32 Math_DotProduct(void *a, void *b);
extern void Color_InitFade(void *, s32, s32, s32, s32);

void Fx_SpawnGlow(s32 *pos, s32 type) {
    Vec4 v;
    Vec4 ref;
    s32 i;
    s32 dot;
    Glow *e;
    Glow *g;
    Cam *c;
    s32 t;

    c = g_CurrentCamera;
    t = type;
    v.vx = pos[0] - c->x;
    v.vy = pos[1] - c->y;
    v.vz = pos[2] - c->z;
    ApplyTransposeMatrixLV((*(Cam * volatile *)&g_CurrentCamera)->mtx, &v, &v);
    e = D_8005B960.g;
    Math_NormalizeVector(&v, &v);
    ref.vx = 0;
    ref.vy = 0;
    ref.vz = 0xFFF;
    dot = Math_DotProduct(&v, &ref);
    for (i = 0; i < 10; e++, i++) {
        if (e->active != 0 && __builtin_abs(e->dot - dot) < 300) {
            if (e->f18 != 0) {
                e->f18 = 0xB;
                return;
            }
            if (e->f10 > 0) {
                return;
            }
        }
    }
    if (D_8005B960.count >= 10) return;
    g = D_8005B960.g;
    D_8005B960.count++;
    while (g->active != 0) g++;
    g->dot = dot;
    g->x = pos[0];
    g->y = pos[1];
    g->z = pos[2];
    g->active = 1;
    g->f10 = 0x41A;
    g->f14 = 0x1E00;
    g->f16 = 0xB;
    g->f38 = 0xF;
    g->f0C = 0;
    g->f18 = 0;
if (t == 3) {
        Color_InitFade(g->color, 0, 0x40B040, 0x1E, 0);
    } else {
        Color_InitFade(g->color, 0, 0xA08080, 0x1E, 0);
    }
    g->f36 = 0x1E;
}
