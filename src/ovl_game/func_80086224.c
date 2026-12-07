/** Fx_EmitSeamSparks @ 0x80086224 (GAME.OVL) [confirmed]
 * Verified: brings to world coordinates (ApplyMatrixLV with ship matrix +0x10c, shift for byte scale +0xd, +
 * position +0x14) the position [0..2] of the cursor and the normal (polyline+8, index [0xb]); if
 * (DAT_8005c47c>>10)-DAT_80059068 > 0xF emits Fx_SpawnSparkJet(pos,dir,n=2 (1 if DAT_80058dca==2), speed 300,
 * color -1 orange (-3 if ship model +0x6e==7), fade 0x1E, spread 0x80) and on odd frames (DAT_800569bc&1)
 * Fx_SpawnDebris (8010b8d4) with speed x Rand(10,20), color -3, flag Rand(0,2)==0 and Rand(0,5)==0. Position
 * computed by CPU/matrices, no GTE. Called by Debris_DrawChunk and Fx_EmitSeamRandomSpark
 */
#include "common.h"

typedef struct Mdl { u8 pad[0x6E]; s16 kind; } Mdl;
typedef struct Owner {
    Mdl *mdl;
    u8 pad4[0x9];
    s8 shift;
    u8 padE[0x6];
    s32 pos[3];
} Owner;
typedef struct Verts { u8 pad[8]; s16 *v; } Verts;
typedef struct Seam {
    s16 x, y, z;
    u8 pad6[6];
    Verts *verts;
    Owner *owner;
    u8 pad14[2];
    s16 idx;
} Seam;

extern s16 D_80058DCA;
extern s32 D_8005C47C;
extern s32 D_80059068;
extern u32 g_FrameCounter;

void ApplyMatrixLV(void *m, s32 *in, s32 *out);
void Fx_SpawnSparkJet(s32 *a, s32 *b, s32 n, s32 c, s32 d, s32 e, s32 f);
s32 Math_RandRange(s32 lo, s32 hi);
void Fx_SpawnDebris(s32 *a, s32 *b, s32 c, s32 d, s32 e, s32 f, s32 g, void *h);

void Fx_EmitSeamSparks(Seam *s)
{
    s32 a[4];
    s32 b[4];
    s32 n;
    s32 kind;
    s32 dummy;

    a[0] = s->x;
    a[1] = s->y;
    a[2] = s->z;
    ApplyMatrixLV((u8 *)s->owner + 0x10C, a, a);
    if (s->owner->shift >= 0) {
        a[0] <<= s->owner->shift;
        a[1] <<= s->owner->shift;
        a[2] <<= s->owner->shift;
    } else {
        a[0] >>= -s->owner->shift;
        a[1] >>= -s->owner->shift;
        a[2] >>= -s->owner->shift;
    }
    a[0] += s->owner->pos[0];
    a[1] += s->owner->pos[1];
    a[2] += s->owner->pos[2];
    b[0] = s->verts->v[s->idx * 4 + 0];
    b[1] = s->verts->v[s->idx * 4 + 1];
    b[2] = s->verts->v[s->idx * 4 + 2];
    ApplyMatrixLV((u8 *)s->owner + 0x10C, b, b);
    n = 2;
    if (D_80058DCA == 2) {
        n = 1;
    }
    if ((D_8005C47C >> 10) - D_80059068 >= 0x10) {
        kind = -1;
        if (s->owner->mdl->kind == 7) {
            kind = dummy = -3;
        }
        Fx_SpawnSparkJet(a, b, n, 300, kind, 0x1E, 0x80);
        if (g_FrameCounter & 1) {
            dummy = -3;
            b[0] *= Math_RandRange(10, 20);
            b[1] *= Math_RandRange(10, 20);
            b[2] *= Math_RandRange(10, 20);
            Fx_SpawnDebris(a, b, Math_RandRange(0, 2) == 0, Math_RandRange(0, 5) == 0, 0, 0, dummy, s->owner);
        }
    }
}
