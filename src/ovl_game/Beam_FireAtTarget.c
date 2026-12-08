#include "common.h"
/** Beam_FireAtTarget @ 0x800EC9A4 (GAME.OVL) [confirmed]
 * Type 4 beam with flag 0x4005: end point = offset param_4 rotated by the target matrix +0x10C plus position
 * plus (pos-prev)*(table 80118890[class*6]+5); delays +0xA0/+0xA4 only if the target is a player; callers
 * Beam_FireBetweenShips, Boss_CreateBeam, Carrier_Update.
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
typedef struct Beam {
    u8 pad00[8];
    u32 flags;
    u8 pad0C[4];
    s16 s10;
    s16 s12;
    u8 pad14[4];
    void *mat;
    s32 v[3];
    u8 pad28[0x28];
    Vec4 target;
    u8 pad60[0x34];
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    u8 padB0[0x18];
    s32 fC8;
    s32 fCC;
    u8 padD0[4];
    s32 fD4;
} Beam;

extern TypeRow *D_8011C2FC;
extern BeamCfg D_80118888[];
extern Ship *D_80115ED4;
extern Ship *D_80115ED8;
Beam *Beam_Alloc(Ship *ship, s32 a, s32 b);
void ApplyMatrixLV(void *m, s32 *in, s32 *out);

Beam *Beam_FireAtTarget(Ship *s1, s32 *p1, Ship *s2, s32 *p2, s32 arg4, s32 arg5, s32 arg6, s32 kind) {
    Vec4 tgt;
    Vec4 src;
    BeamCfg *cfg;
    Beam *beam;
    s32 k;

    if (kind == -1) {
        if (s1->def == 0 || s1->def->sub == 0) {
            return 0;
        }
        kind = D_8011C2FC[s1->def->sub->idx].kind;
    }
    cfg = &D_80118888[kind];
    beam = Beam_Alloc(s1, 4, 0);
    if (beam != 0) {
        beam->mat = s1->m;
        beam->flags |= 0x4005;
        if (s1->scale < 0) {
            beam->v[0] = p1[0] >> -s1->scale;
            beam->v[1] = p1[1] >> -s1->scale;
            beam->v[2] = p1[2] >> -s1->scale;
        } else {
            beam->v[0] = p1[0] << s1->scale;
            beam->v[1] = p1[1] << s1->scale;
            beam->v[2] = p1[2] << s1->scale;
        }
        ApplyMatrixLV(beam->mat, beam->v, &src.x);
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
        k = cfg->k + 5;
        src.x += s1->pos[0] + (s1->pos[0] - s1->prev[0]) * k;
        src.y += s1->pos[1] + (s1->pos[1] - s1->prev[1]) * k;
        src.z += s1->pos[2] + (s1->pos[2] - s1->prev[2]) * k;
        tgt.x += s2->pos[0] + (s2->pos[0] - s2->prev[0]) * k;
        tgt.y += s2->pos[1] + (s2->pos[1] - s2->prev[1]) * k;
        tgt.z += s2->pos[2] + (s2->pos[2] - s2->prev[2]) * k;
        beam->f98 = 0;
        beam->f94 = 0;
        beam->fA8 = 0;
        beam->fAC = 0;
        beam->fC8 = cfg->a;
        beam->fCC = cfg->b;
        beam->f9C = arg4;
        beam->s10 = arg5;
        beam->s12 = arg6;
        beam->target = tgt;
        beam->fD4 = cfg->d;
        if (s2 == D_80115ED4 || s2 == D_80115ED8) {
            beam->fA0 = cfg->k;
            beam->fA4 = cfg->c;
        }
    }
    return beam;
}
