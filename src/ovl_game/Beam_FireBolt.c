#include "common.h"
/** Beam_FireBolt @ 0x800ECD70 (GAME.OVL) [confirmed]
 * Allocates a type 3 bolt (Beam_Alloc(ship,3,3)), direction +0x40 normalized toward target pos*16-prec*15
 * (lead), +0xB0=36000 maximum length, +0xB4=ushort(8011C308+0xA0)>>1 speed, +0xB8=0; only caller Fx_DrawRift.
 */

typedef struct Vec4 { s32 x, y, z, w; } Vec4;
typedef struct Sub { u8 pad[0x1A]; u8 idx; } Sub;
typedef struct ShipDef { u8 pad[0x50]; Sub *sub; } ShipDef;
typedef struct Ship {
    ShipDef *def;
    u8 pad04[9];
    s8 scale;
    u8 pad0E[6];
    s32 pos[3];
    s32 prev[3];
    u8 pad2C[0xE0];
    u8 m[1];
} Ship;
typedef struct TypeRow { u8 pad[0x2D]; u8 kind; u8 pad2[0x44 - 0x2E]; } TypeRow;
typedef struct BeamCfg { s32 a; s32 b; s32 k; s32 c; s32 d; s32 e; } BeamCfg;
typedef struct Cam { u8 pad[0xA0]; u16 fov; } Cam;
typedef struct Trio { s32 a, b, c; } Trio;
typedef struct Beam {
    u8 pad00[8];
    u32 flags;
    u8 pad0C[4];
    s16 s10;
    s16 s12;
    u8 pad14[4];
    void *mat;
    s32 v[3];
    u8 pad28[0x18];
    s32 dir[3];
    u8 pad4C[0x94 - 0x4C];
    s32 f94;
    s32 f98;
    s32 f9C;
    u8 padA0[0x10];
    s32 fB0[3];
    u8 padBC[0xC];
    s32 fC8;
} Beam;

extern TypeRow *D_8011C2FC;
extern BeamCfg D_80118888[];
extern Cam *D_8011C308;
Beam *Beam_Alloc(Ship *ship, s32 a, s32 b);
void ApplyMatrixLV(void *m, s32 *in, s32 *out);
void Math_NormalizeVector(s32 *in, s32 *out);
void VectorNormal(s32 *in, s32 *out);

Beam *Beam_FireBolt(Ship *s1, s32 *p1, Ship *s2, s32 *p2, s32 arg4, s32 arg5, s32 arg6, s32 kind) {
    Vec4 tgt;
    Vec4 src;
    BeamCfg *cfg;
    Beam *beam;
    Trio *pb;
    s32 *dir;
    s32 m;
    s32 n;

    if (kind == -1) {
        if (s1->def == 0 || s1->def->sub == 0) {
            return 0;
        }
        kind = D_8011C2FC[s1->def->sub->idx].kind;
    }
    cfg = &D_80118888[kind];
    beam = Beam_Alloc(s1, 3, 3);
    if (beam != 0) {
        beam->mat = s1->m;
        beam->flags |= 1;
        pb = (Trio *)beam->fB0;
        if (s1->scale < 0) {
            beam->v[0] = p1[0] >> -s1->scale;
            beam->v[1] = p1[1] >> -s1->scale;
            beam->v[2] = p1[2] >> -s1->scale;
        } else {
            beam->v[0] = p1[0] << s1->scale;
            beam->v[1] = p1[1] << s1->scale;
            beam->v[2] = p1[2] << s1->scale;
        }
        ApplyMatrixLV(s1->m, beam->v, &src.x);
        src.x += s1->pos[0];
        src.y += s1->pos[1];
        src.z += s1->pos[2];
        if (s2->scale < 0) {
            tgt.x = p2[0] >> -s2->scale;
            tgt.y = p2[1] >> -s2->scale;
            tgt.z = p2[2] >> -s2->scale;
        } else {
            tgt.x = p2[0] << s2->scale;
            tgt.y = p2[1] << s2->scale;
            tgt.z = p2[2] << s2->scale;
        }
        ApplyMatrixLV(s2->m, &tgt.x, &tgt.x);
        tgt.x += s2->pos[0] + (s2->pos[0] - s2->prev[0]) * 15;
        tgt.y += s2->pos[1] + (s2->pos[1] - s2->prev[1]) * 15;
        tgt.z += s2->pos[2] + (s2->pos[2] - s2->prev[2]) * 15;
        beam->dir[0] = tgt.x - src.x;
        beam->dir[1] = tgt.y - src.y;
        beam->dir[2] = tgt.z - src.z;
        n = 0;
        m = __builtin_abs(beam->dir[0]) | __builtin_abs(beam->dir[1]) | __builtin_abs(beam->dir[2]);
        while (m >= 0x2000) {
            m >>= 1;
            n++;
        }
        beam->dir[0] >>= n;
        beam->dir[1] >>= n;
        beam->dir[2] >>= n;
        dir = beam->dir;
        Math_NormalizeVector(dir, dir);
        VectorNormal(dir, dir);
        beam->f98 = 0;
        beam->f94 = 0;
        beam->fC8 = cfg->a;
        beam->f9C = arg4;
        pb->a = 0x8CA0;
        pb->b = D_8011C308->fov >> 1;
        pb->c = 0;
        beam->s10 = arg5;
        beam->s12 = arg6;
    }
    return beam;
}
