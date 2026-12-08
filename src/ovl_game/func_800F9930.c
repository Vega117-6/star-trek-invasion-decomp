#include "common.h"
/** Fx_DrawRift @ 0x800F9930 (GAME.OVL) [confirmed]
 * Callback +0x40 (draw and logic) of the rift: if +0x160 !=0 places the model at camera position +
 * (g8011e880..88 + e8fc..e900)*400 (anchored to the camera), matrix from Math_LookAtMatrix + RotateMatrixYXZ/X/Y
 * and scale (g8011e8f0>>8, grows by g8011e8f4 for g8011e8f8 frames) if g8011e8ec!=0; model size alternates
 * 4000/2500 on even/odd frames; draws with Obj_DrawModel (DAT_80056994=0x20, DAT_80056af4=frame*0x16). Timer
 * +0x60 (short) -1 per frame (if DAT_80058dce==0); at <=0: with probability 1/4 fires 2 rays (hardpoints 1 and
 * 2, limit 4<<15) with Beam_FireBolt(marker,..,0x78,0x32,0x32,6) toward the camera ship, otherwise 1 ray
 * (hardpoint 0, limit 1<<15) with Beam_FireBetweenShips(..,0x1e,0,0x14,0x14,color 5 or 3); for each ray creates
 * a marker (Obj_Create) with +0x48=Fx_UpdateRiftEmitterMarker, life +0xb8=0x96 (150 frames), +0x54 hardpoint,
 * +0x58 limit; the timer restarts from +0x62 + Math_RandRange(+0x62>>2,+0x62>>4). If DAT_800569bc (mission
 * frame) == g8011e8ee (and !=0) calls Mission_Fail(4). Misleading name but kept: it is the +0x40 callback and it
 * also handles the attack and mission timeout.
 */

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct Model {
    s32 shape;
    s32 pad4;
    s16 scale[6];
} Model;

typedef struct RiftTimer {
    s32 rotY;
    s32 rotX;
    u8 pad8[4];
    s16 timer;
    s16 period;
} RiftTimer;

typedef struct Obj {
    Model *model;
    u8 pad4[9];
    u8 kindD;
    u8 padE[6];
    s32 x, y, z;
    u8 pad20[0x28];
    void (*update)(void);
    u8 pad4C[8];
    RiftTimer rift;
    u8 pad64[0x54];
    s32 lifeB8;
    u8 padBC[0x14];
    struct Obj *owner;
    u8 padD4[0x2C];
    s32 flags;
    u8 pad104[8];
    MATRIX mat;
    u8 pad12C[0x34];
    s16 active;
} Obj;

typedef struct Camera {
    u8 pad[4];
    void *ship;
    s32 x, y, z;
} Camera;

typedef struct RiftData {
    s32 x, y, z;
    s32 pad;
    MATRIX mat;
    u8 pad30[0x3C];
    s16 enabled;
    s16 failFrame;
    s32 scale;
    s32 scaleStep;
    s32 scaleSteps;
    s16 dx, dy, dz;
} RiftData;

void Math_SetIdentityMatrix(MATRIX *m);
void MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *out);
void Math_LookAtMatrix(VECTOR *dir, VECTOR *up, MATRIX *m);
void Math_RotateMatrixYXZ(MATRIX *m, s32 y, s32 x, s32 z);
void Math_RotateMatrixX(MATRIX *in, MATRIX *out, s32 angle);
void Math_RotateMatrixY(MATRIX *in, MATRIX *out, s32 angle);
void Math_ScaleMatrixRot(MATRIX *in, MATRIX *out, s32 scale);
void Obj_DrawModel(Obj *obj);
void Ship_GetHardpointPos(Obj *obj, s32 index, VECTOR *out);
void ApplyMatrixLV(MATRIX *m, VECTOR *in, VECTOR *out);
Obj *Obj_Create(s32 type, s32 x, s32 y, s32 z, s32 flags);
void Fx_UpdateRiftEmitterMarker(void);
void Beam_FireBolt(Obj *from, VECTOR *color, void *to, VECTOR *color2, s32 a, s32 b, s32 c, s32 d);
void Beam_FireBetweenShips(Obj *from, void *to, VECTOR *color, VECTOR *color2, s32 a, s32 b, s32 c, s32 d, s32 e);
s32 Math_RandRange(s32 lo, s32 hi);
void Mission_Fail(s32 reason);

extern s32 g_RandomSeed;
extern s32 D_80056994;
extern s32 g_FrameCounter;
extern s32 D_80056AF4;
extern Camera *g_CurrentCamera[];
extern s16 D_80058DCE;
extern VECTOR D_8006CE90;
extern s32 D_80119818;
extern RiftData D_8011E880;

#define NEXT_RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

void Fx_DrawRift(Obj *obj) {
    VECTOR dir;
    VECTOR up;
    VECTOR color;
    MATRIX m;
    VECTOR pos;
    RiftTimer *rift;
    s32 scale;
    s32 i, start, count, size, beams, bolt;
    Obj *o;

    color = D_8006CE90;
    if (obj->active != 0) {
        obj->flags |= 0x4000000;
        rift = &obj->rift;
        obj->model->scale[0] = (g_FrameCounter & 1) ? 2500 : 4000;
        obj->model->scale[1] = obj->model->scale[0];
        obj->model->scale[2] = obj->model->scale[0];
        obj->model->scale[3] = obj->model->scale[0];
        obj->model->scale[4] = obj->model->scale[0];
        obj->model->scale[5] = obj->model->scale[0];
        obj->model->shape = D_80119818;
        obj->kindD = 7;
        obj->x = g_CurrentCamera[0]->x + (D_8011E880.x + D_8011E880.dx) * 400;
        obj->y = g_CurrentCamera[0]->y + (D_8011E880.y + D_8011E880.dy) * 400;
        obj->z = g_CurrentCamera[0]->z + (D_8011E880.z + D_8011E880.dz) * 400;
        Math_SetIdentityMatrix(&m);
        MulMatrix0(&m, &D_8011E880.mat, &m);
        dir.vx = g_CurrentCamera[0]->x - obj->x;
        dir.vy = g_CurrentCamera[0]->y - obj->y;
        dir.vz = g_CurrentCamera[0]->z - obj->z;
        up.vx = 0;
        up.vy = 0xFFF;
        up.vz = 0;
        Math_LookAtMatrix(&dir, &up, &m);
        Math_RotateMatrixYXZ(&m, obj->rift.rotY, obj->rift.rotX, 0);
        Math_RotateMatrixX(&m, &m, 100);
        Math_RotateMatrixY(&m, &obj->mat, 100);
        if (D_8011E880.enabled != 0) {
            scale = D_8011E880.scale >> 8;
            Math_ScaleMatrixRot(&obj->mat, &obj->mat, scale);
            if (D_8011E880.scaleSteps > 0) {
                D_8011E880.scaleSteps--;
                D_8011E880.scale += D_8011E880.scaleStep;
            }
            if (scale != 0) {
                D_80056994 = 0x20;
                D_80056AF4 = g_FrameCounter * 22;
                Obj_DrawModel(obj);
                D_80056994 = 0;
                if (D_80058DCE == 0) {
                    obj->rift.timer--;
                }
                if (obj->rift.timer <= 0) {
                    start = 0;
                    if ((NEXT_RAND() & 3) == 0) {
                        start = 1;
                        count = 3;
                        size = 4;
                        bolt = 0;
                        if (NEXT_RAND() & 1) {
                            beams = 3;
                        } else {
                            beams = 5;
                        }
                    } else {
                        count = 1;
                        size = 1;
                        bolt = 1;
                        beams = 1;
                    }
                    for (i = start; i < count; i++) {
                        Ship_GetHardpointPos(obj, i, &pos);
                        ApplyMatrixLV(&obj->mat, &pos, &pos);
                        pos.vx += obj->x;
                        pos.vy += obj->y;
                        pos.vz += obj->z;
                        pos.vx -= g_CurrentCamera[0]->x;
                        pos.vy -= g_CurrentCamera[0]->y;
                        pos.vz -= g_CurrentCamera[0]->z;
                        while ((size << 15) < pos.vx || (size << 15) < pos.vy || (size << 15) < pos.vz) {
                            pos.vx >>= 1;
                            pos.vy >>= 1;
                            pos.vz >>= 1;
                        }
                        pos.vx += g_CurrentCamera[0]->x;
                        pos.vy += g_CurrentCamera[0]->y;
                        pos.vz += g_CurrentCamera[0]->z;
                        o = Obj_Create(0, pos.vx, pos.vy, pos.vz, 1);
                        o->update = Fx_UpdateRiftEmitterMarker;
                        o->owner = obj;
                        o->lifeB8 = 150;
                        o->rift.rotY = i;
                        o->rift.rotX = size;
                        Math_SetIdentityMatrix(&o->mat);
                        if (bolt == 0) {
                            Beam_FireBolt(o, &color, g_CurrentCamera[0]->ship, &color, 120, 50, 50, 6);
                        } else {
                            Beam_FireBetweenShips(o, g_CurrentCamera[0]->ship, &color, &color, 30, 0, 20, 20, beams);
                        }
                    }
                    rift->timer = rift->period + Math_RandRange(rift->period >> 2, rift->period >> 4);
                }
            }
        }
        if (g_FrameCounter == D_8011E880.failFrame && g_FrameCounter != 0) {
            Mission_Fail(4);
        }
    }
}
