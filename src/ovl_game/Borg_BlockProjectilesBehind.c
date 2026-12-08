#include "common.h"
/** Borg_BlockProjectilesBehind @ 0x800CE4F8 (GAME.OVL) [confirmed]
 * If the dot product of the axes +0x110/+0x116/+0x11c of the player and the tube is < -999 (>>12, opposite ship)
 * kills the projectiles with local z < -0x898 (SparkBurst 800ae170, ImpactFlash 8010dfc0, Proj_Kill); called by
 * 800ce808 only for tube 8011de08 nodes <3 with flag 80117144+0x5d8.
 */

typedef struct Proj {
    u8 active;
    u8 type;
    u8 pad2[0x2A];
    s32 pos[3];
    u8 pad38[0x30];
    struct Proj *next;
} Proj;

typedef struct {
    u8 pad0[0xC];
    s8 alive;
    u8 padD[7];
    s32 pos[3];
    u8 pad20[0xF0];
    s16 m0;
    u8 pad112[4];
    s16 m1;
    u8 pad118[4];
    s16 m2;
} Ship;

typedef struct { s32 a; s32 b; s32 c; s32 d; } FlashEntry;

extern Ship *D_80115ED4;
extern FlashEntry *D_80116B5C;
extern void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
extern void Fx_SpawnSparkBurst(s32 *pos, s32 n, s32 a, s32 color, s32 b);
extern void Fx_SpawnImpactFlash(s32 *pos, s32 *vel, s32 a, s32 b, s32 c, s32 d);
extern void Proj_Kill(Proj *p);

void Borg_BlockProjectilesBehind(Ship **owner, Proj *arg) {
    s32 v[3];
    Ship *self = *owner;
    Ship *ply = D_80115ED4;
    s32 *pos;
    Proj *p;
    FlashEntry *tbl;

    if (((ply->m0 * self->m0 + ply->m1 * self->m1 + ply->m2 * self->m2) >> 12) < -999) {
        p = arg;
        if (p != 0) {
loop:
            if (self->alive != 0) {
                if (p->active != 0) {
                    v[0] = p->pos[0] - self->pos[0];
                    v[1] = p->pos[1] - self->pos[1];
                    v[2] = p->pos[2] - self->pos[2];
                    ApplyTransposeMatrixLV((u8 *)self + 0x10C, v, v);
                    if (v[2] < -0x898) {
                        pos = p->pos;
                        Fx_SpawnSparkBurst(pos, 0x14, 0, 0xFFFF, 0xF);
                        tbl = D_80116B5C;
                        v[2] = 0;
                        v[1] = 0;
                        v[0] = 0;
                        Fx_SpawnImpactFlash(pos, v, tbl[p->type].b, tbl[p->type].c, 1, 0x14);
                        Proj_Kill(p);
                    }
                }
                p = p->next;
                if (p != 0) goto loop;
            }
        }
    }
}
