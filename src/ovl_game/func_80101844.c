/** Boss_UpdateEnergyNet @ 0x80101844 (GAME.OVL) [confirmed]
 * Switch on net+8: 0 chase, 1 inflate (+0x53/frame up to 0x30D4), 2 approach, 3 capture (player held in
 * position, shaking, Ship_ApplyDamage after 0x30C frames, end at 0x385), 4 deflate, 5 Obj_Destroy and zeroes
 * 80058E00/8011FCCC/8011FC98; draws with Fx_DrawEnergyNet.
 */
#include "common.h"

typedef struct Vec4 { s32 x, y, z, w; } Vec4;

typedef struct Mat {
    s16 r[9];
    s16 pad;
    s32 t[3];
} Mat;

typedef struct Body {
    u8 pad0[0x28];
    s32 thrust;
    s32 speed;
} Body;

typedef struct Obj {
    Body *body;
    u8 pad4[0xE - 4];
    s16 jitterX;
    s16 jitterY;
    u8 pad12[2];
    Vec4 pos;
    u8 pad30[0x10C - 0x24];
    Mat mat;
} Obj;

typedef struct EnergyNet {
    Obj *obj;
    s32 radius;
    u8 phase;
    u8 flag;
    u16 timer;
    s32 speed;
    s32 charge;
} EnergyNet;

extern Obj *D_80115ED4;
extern u8 D_8011FC98;
extern u8 *D_8011FC9C;
extern s32 D_8011B408;
extern s32 D_8005695C;
extern s16 D_80058E00;
extern u8 D_8011FCCC;
extern s16 *D_80058C98;

extern void Vec3_Sub(Vec4 *, void *, void *);
extern void Math_NormalizeVector(Vec4 *, Vec4 *);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void ApplyMatrixLV(void *, void *, Vec4 *);
extern void Math_LookAtMatrix(Vec4 *, Vec4 *, Mat *);
extern void Fx_DrawEnergyNet(void *, void *, Mat *, s32, s32);
extern void Ai_SteerTowards(Obj *, void *, s32, s32, s32);
extern void Ai_MoveShip(Obj *, s32);
extern void Fx_AddScreenFlash(s32, s32, s32);
extern s32 Math_RandRange(s32, s32);
extern void Fx_QueueGlowDisc(Vec4 *, s32, s32, s32);
extern void Boss_CaptureInNet(EnergyNet *);
extern void Vec3_Zero(Vec4 *);
extern void Ship_ApplyDamage(Obj *, s32, void *, Vec4 *, s32, s32, s32);
extern void Cam_StartShake(s32, s32);
extern void Obj_Destroy(Obj *);

void Boss_UpdateEnergyNet(s32 unused, u8 *ctx, EnergyNet *st) {
    Mat m;
    Vec4 dir;
    Vec4 up;
    s32 dist;
    s16 mode;
    u8 *extra;

    Vec3_Sub(&dir, &D_80115ED4->pos, &st->obj->pos);
    Math_NormalizeVector(&dir, &dir);
    dist = Math_ApproxDistance3(D_80115ED4->pos.x - st->obj->pos.x, D_80115ED4->pos.y - st->obj->pos.y,
                                D_80115ED4->pos.z - st->obj->pos.z);
    if (D_8011FC98 == 0) {
        ApplyMatrixLV(D_8011FC9C + 0x998, D_8011FC9C + 0x988, &up);
    } else {
        ApplyMatrixLV(&D_80115ED4->mat, D_8011FC9C + 0x988, &up);
    }
    Math_LookAtMatrix(&dir, &up, &m);
    Fx_DrawEnergyNet(ctx, &st->obj->pos, &m, st->radius, 0xFF);

    switch (st->phase) {
    case 0:
        Ai_SteerTowards(st->obj, &D_80115ED4->pos, 0, 0, 0);
        if (st->flag) {
            dist = 1000;
            st->obj->mat = m;
            st->obj->pos.x += (dir.x * (st->obj->body->speed >> 8)) >> 12;
            st->obj->pos.y += (dir.y * (st->obj->body->speed >> 8)) >> 12;
            st->obj->pos.z += (dir.z * (st->obj->body->speed >> 8)) >> 12;
            if (st->timer++ >= 0xF0) {
                st->phase = 4;
            }
        } else {
            dist = 20000;
            Ai_MoveShip(st->obj, 0);
        }
        if (D_8011B408 <= dist) {
            Fx_AddScreenFlash(0, 0xFF, 0);
            if (st->flag == 0) {
                st->timer = 0;
                st->phase++;
                break;
            }
            Boss_CaptureInNet(st);
        } else {
            s32 r1;
            s32 r2;

            dir = st->obj->pos;
            r1 = Math_RandRange(0x22, 0xFF) << 8;
            r2 = Math_RandRange(0, 0x22) << 8;
            Fx_QueueGlowDisc(&dir, 500, r1, r2);
            st->obj->body->speed = st->speed;
            st->obj->body->thrust = st->speed;
        }
        break;
    case 1:
        if (st->timer++ >= 0x3D) {
            if (st->radius < 0x30D4) {
                st->radius += 0x53;
            }
            if (st->timer >= 0xD2) {
                if (dist > 0x88B8) {
                    st->phase = 4;
                } else {
                    st->phase++;
                }
            } else if (st->radius >= 0x30D4) {
                if (dist < 0x61A8) {
                    st->phase++;
                }
            }
            st->charge = 0;
        }
        break;
    case 2:
        st->obj->mat = m;
        Ai_MoveShip(st->obj, 0);
        if (st->charge <= 0x7A11F) {
            st->charge += 0x3A98;
        }
        st->obj->body->speed = st->charge;
        st->obj->body->thrust = st->charge;
        if (dist >= 0x1389 && st->obj->body->thrust != 0) {
            break;
        }
        Fx_AddScreenFlash(0, 0xFF, 0);
        Boss_CaptureInNet(st);
        break;
    case 3:
        mode = D_80058C98[0x4C];
        if (mode == 0) {
            goto near;
        }
        if (mode != 7) {
            goto far;
        }
    near:
        st->obj->pos.x = D_80115ED4->pos.x + D_80115ED4->mat.r[2];
        st->obj->pos.y = D_80115ED4->pos.y + D_80115ED4->mat.r[5];
        st->obj->pos.z = D_80115ED4->pos.z + D_80115ED4->mat.r[8];
        goto joined;
    far:
        st->obj->pos.x = D_80115ED4->pos.x + (D_80115ED4->mat.r[2] >> 1);
        st->obj->pos.y = D_80115ED4->pos.y + (D_80115ED4->mat.r[5] >> 1);
        st->obj->pos.z = D_80115ED4->pos.z + (D_80115ED4->mat.r[8] >> 1);
    joined:
        if (st->timer++ < 0x385) {
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            D_80115ED4->jitterX = (D_8005695C & 3) - 2;
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            D_80115ED4->jitterY = (D_8005695C & 3) - 2;
            if (st->timer >= 0x30C) {
                Vec3_Zero(&dir);
                Ship_ApplyDamage(D_80115ED4, 0, &D_80115ED4->pos, &dir, 2, 2, 0);
            }
        } else {
            Fx_AddScreenFlash(0x22, 0xBB, 0);
            Cam_StartShake(10, 10);
            st->phase = 5;
        }
        break;
    case 4:
        if (st->radius > 0x3E8) {
            st->radius -= 0x53;
        } else {
            st->phase++;
            Fx_AddScreenFlash(0, 0x22, 0);
        }
        break;
    case 5:
        Obj_Destroy(st->obj);
        D_80058E00 = 0;
        extra = *(u8 **)(ctx + 0x48);
        D_8011FCCC = 0;
        D_8011FC98 = 0;
        *(s16 *)(extra + 0x24) = 0;
        return;
    }
    if (D_8011B408 <= 20000) {
        st->obj->body->speed >>= 1;
        st->obj->body->thrust = 0;
    }
}
