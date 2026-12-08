#include "common.h"
/** BorgTube_UpdateSweepBeams @ 0x800D03D4 (GAME.OVL) [confirmed]
 * Two beams (Beam_FireFromShip 0x18) rotated around the drone's axis: length +0x5dc/-0xfa in element+0x5c within
 * 200000 of the player, returns 1 if the player is in the sector between the two beams; sole caller UpdateDrone.
 */

typedef struct Vec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4;

typedef struct SweepParams {
    u8 unused0[2];
    s16 f2;
    u8 unused1[2];
    s16 f6;
    u8 unused2[2];
    u16 range;
} SweepParams;

typedef struct Beam {
    s32 alive;
    u8 unused0[4];
    s32 flags;
    u8 unused1[0xBC];
    s32 f_C8;
    u8 unused2[4];
    s32 f_D0;
    s32 f_D4;
} Beam;

typedef struct SweepState {
    u8 unused0[0x50];
    s16 angle;
    s16 delta;
    u8 unused1[4];
    s32 index;
    u8 unused2[4];
    Beam *beamA;
    Beam *beamB;
    SweepParams *params;
} SweepState;

typedef struct Ship {
    u8 unused0[0x14];
    s32 x;
    s32 y;
    s32 z;
} Ship;

typedef struct SweepShip {
    u8 unused[0x160];
    s16 type;
} SweepShip;

typedef struct SweepTube {
    SweepShip *ship;
    u8 *entry;
} SweepTube;

typedef struct SweepObj {
    u8 unused0[0x14];
    s32 x;
    s32 y;
    s32 z;
    u8 unused1[0x34];
    SweepTube *tube;
    SweepState *state;
    s32 power;
    s32 timer;
} SweepObj;

typedef struct SweepConfig {
    u8 unused0[0x2C];
    u8 enabled;
    u8 mode;
} SweepConfig;

extern Vec4 D_8006CC78;
extern Ship *D_80115ED4;
extern u8 *D_80117144;
extern u8 *D_8005C9C8[];

s32 Math_ApproxDistance3(s32, s32, s32);
void Beam_Kill(Beam *);
void Math_EulerToMatrix(void *, s32, s32, s32);
void Math_RotateMatrixY(void *, void *, s32);
void Math_RotateMatrixZ(void *, void *, s32);
s32 Math_RandRange(s32, s32);
void ApplyMatrixLV(void *, void *, void *);
void Ship_LocalToWorldScaled(SweepObj *, Vec4 *, Vec4 *, s32);
void Math_NormalizeVector(void *, void *);
s32 Math_DotProduct(void *, void *);
void Vec3_Sub(void *, void *, void *);
void Vec3_AddInPlace(void *, void *);
Beam *Beam_FireAtPoint(SweepObj *, Vec4 *, Vec4 *, s32, s32, s32, s32);
void Beam_SetTargetPoint(Beam *, Vec4 *);
void Fx_DrawBeamFan(SweepObj *, Vec4 *, Vec4 *, Vec4 *);

s32 BorgTube_UpdateSweepBeams(SweepObj *obj, SweepConfig *cfg) {
    Vec4 origin;
    Vec4 dirA;
    Vec4 dirB;
    Vec4 nA;
    Vec4 nB;
    Vec4 tmp;
    Vec4 world;
    u8 mat[0x20];
    SweepState *state;
    s32 dist;
    s32 result;
    s32 dot;
    s32 angle;
    Ship *player;
    SweepShip *ship;
    u8 *entry;

    player = D_80115ED4;
    origin = D_8006CC78;
    dirA.x = player->x - obj->x;
    dirA.y = player->y - obj->y;
    dirA.z = player->z - obj->z;
    ship = obj->tube->ship;
    state = obj->state;
    result = 0;
    dist = Math_ApproxDistance3(dirA.x, dirA.y, dirA.z);

    if (dist > 0x30D40 || cfg->enabled != 0) {
        if (obj->power > 0) obj->power -= 250;
    } else {
        if (obj->power < state->params->range) obj->power += 0x5DC;
    }
    if (obj->power <= 0) {
        if (state->beamA != 0) {
            if (state->beamA->alive != 0) Beam_Kill(state->beamA);
            state->beamA = 0;
        }
        if (state->beamB != 0) {
            if (state->beamB->alive != 0) Beam_Kill(state->beamB);
            state->beamB = 0;
        }
        return 0;
    }

    entry = D_8005C9C8[ship->type * 25] + state->index * 0x30;
    Math_EulerToMatrix(D_80117144 + 0x59C, *(s16 *) (entry + 0x18), *(s16 *) (entry + 0x1A), *(s16 *) (entry + 0x1C));

    switch (cfg->mode & 0xF) {
    case 0:
        if (state->delta >= 0) Math_RotateMatrixZ(D_80117144 + 0x59C, mat, state->angle);
        else Math_RotateMatrixZ(D_80117144 + 0x59C, mat, state->angle + state->params->f6);
        dirA.x = 0;
        dirA.y = -obj->power;
        dirA.z = 0;
        break;
    case 1:
        if (state->delta >= 0) Math_RotateMatrixY(D_80117144 + 0x59C, mat, state->angle);
        else Math_RotateMatrixY(D_80117144 + 0x59C, mat, state->angle + state->params->f6);
        dirA.x = 0;
        dirA.y = (obj->power * state->params->f2) >> 12;
        dirA.z = -obj->power;
        break;
    }
    dirB = dirA;

    if (obj->timer == 0) {
        state->delta = state->delta * -1;
        obj->timer = Math_RandRange(150, 450);
    } else {
        obj->timer--;
    }
    state->angle = state->angle + state->delta;
    ApplyMatrixLV(mat, &dirA, &dirA);

    switch (cfg->mode & 0xF) {
    case 0:
        if (state->delta >= 0) Math_RotateMatrixZ(D_80117144 + 0x59C, mat, state->angle + state->params->f6);
        else Math_RotateMatrixZ(D_80117144 + 0x59C, mat, state->angle);
        break;
    case 1:
        if (state->delta >= 0) Math_RotateMatrixY(D_80117144 + 0x59C, mat, state->angle + state->params->f6);
        else Math_RotateMatrixY(D_80117144 + 0x59C, mat, state->angle);
        break;
    }
    ApplyMatrixLV(mat, &dirB, &dirB);
    Ship_LocalToWorldScaled(obj, &origin, &world, 0);

    if (state->params->range * 2 >= dist) {
        Math_NormalizeVector(&dirA, &nA);
        Math_NormalizeVector(&dirB, &nB);
        dot = Math_DotProduct(&nA, &nB);
        Vec3_Sub(&tmp, &nA, &nB);
        tmp.x >>= 1;
        tmp.y >>= 1;
        tmp.z >>= 1;
        Vec3_AddInPlace(&tmp, &nA);
        Vec3_Sub(&nB, (u8 *) D_80115ED4 + 0x14, &world);
        Math_NormalizeVector(&nB, &nB);
        if (Math_DotProduct(&nA, &nB) >= dot) result = 1;
    }

    dirA.x += obj->x;
    dirA.y += obj->y;
    dirA.z += obj->z;
    dirB.x += obj->x;
    dirB.y += obj->y;
    dirB.z += obj->z;

    if (state->beamA == 0) {
        state->beamA = Beam_FireAtPoint(obj, &origin, &dirA, -1, 0x18, 0, 0);
        state->beamB = Beam_FireAtPoint(obj, &origin, &dirB, -1, 0x18, 0, 0);
        state->beamA->f_C8 = 0x1100;
        state->beamB->f_C8 = 0x1100;
        state->beamA->f_D0 = 0x2200;
        state->beamB->f_D0 = 0x2200;
        state->beamA->f_D4 = 0x80;
        state->beamB->f_D4 = 0x80;
        state->beamA->flags &= ~0x200;
        state->beamB->flags &= ~0x200;
        state->beamA->flags |= 0x400;
        state->beamB->flags |= 0x400;
        state->beamA->flags |= 0x800;
        state->beamB->flags |= 0x800;
    } else {
        Beam_SetTargetPoint(state->beamA, &dirA);
        Beam_SetTargetPoint(state->beamB, &dirB);
    }
    Fx_DrawBeamFan(obj, &world, &dirA, &dirB);
    return result;
}
