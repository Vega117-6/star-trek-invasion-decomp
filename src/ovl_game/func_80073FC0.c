/** Proj_UpdateClass9 @ 0x80073FC0 (GAME.OVL) [confirmed]
 * Class 9 list (g8011a4c0): byte timer +0x78 (-1 every 2 frames); at zero Trail_Release and, for type +1==0x13,
 * Weapon_ApplyAreaDamage (or zeroes g80116a1c/a20 if the owner has +0xfc&0x20000/0x40000) and for type 6
 * Weapon_SplitClusterMissile, then Proj_Kill; homes on +0x74 (offset +0x88, delay +0x7a, turn +0x7b, speed u16
 * +0x7c up to +0x7e) and draws per type 6/0x10/0x12/0x13/0x15/0x18 with Projectile_DrawModel (descriptors
 * g80118b58..c58).
 */
#include "common.h"

typedef struct Vec4 {
    s32 x, y, z, pad;
} Vec4;

typedef struct Obj {
    u8 pad0[0xC];
    s8 alive;
    u8 padD[0x14 - 0xD];
    s32 px, py, pz;
    u8 pad20[0xFC - 0x20];
    u32 flags;
    u8 pad100[0x10C - 0x100];
    s16 mat[16];
} Obj;

typedef struct Homing {
    Obj *target;
    u8 life;
    u8 mirror;
    u8 timer;
    u8 turn;
    u16 speed;
    u16 maxSpeed;
    u8 delay;
    u8 group;
    u8 padE[2];
    u32 mask;
    Vec4 offset;
} Homing;

typedef struct Proj {
    u8 active;
    u8 type;
    u8 pad2[6];
    u16 flags;
    u8 padA[6];
    Obj *owner;
    u8 pad14[4];
    s16 mat[10];
    s32 px, py, pz;
    u8 pad38[0x44 - 0x38];
    s32 vx, vy, vz;
    u8 pad50[8];
    struct Trail *trail;
    u8 pad5C[4];
    struct Proj *next;
    u8 pad64[8];
    void *model;
    u8 pad70[4];
    Homing h;
} Proj;

typedef struct Trail {
    u8 pad0[4];
    Proj *proj;
} Trail;

typedef struct GroupMask {
    u32 mask;
    u8 pad4[0x28];
} GroupMask;

extern s16 D_80058DCC[];
extern s32 g_FrameCounter;
extern s32 D_80116A1C;
extern s32 D_80116A20;
extern u8 D_80118B58[];
extern u8 D_80118B98[];
extern u8 D_80118BD8[];
extern u8 D_80118C18[];
extern u8 D_80118C58[];
extern GroupMask D_8011A110[];

extern void Trail_Release(Trail *);
extern void Trail_AddPoint(Trail *, Vec4 *, Vec4 *);
extern void Weapon_ApplyAreaDamage(Proj *);
extern void Weapon_SplitClusterMissile(Proj *);
extern void Weapon_AcquireNearestTarget(Proj *);
extern void Proj_Kill(Proj *);
extern void Proj_UnregisterIncoming(Proj *);
extern void ApplyMatrixLV(void *, Vec4 *, Vec4 *);
extern void ApplyTransposeMatrixLV(void *, Vec4 *, Vec4 *);
extern s32 ratan2(s32, s32);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern s32 Math_ClampAbs(s32, s32);
extern void Math_RotateMatrixYXZ(void *, s32, s32, s32);
extern void Projectile_DrawModel(Proj *, s32);
extern s32 Math_RandRange(s32, s32);
extern void Flash_Spawn(void *, s32, s32, s32, s32);

void Proj_UpdateClass9(Proj *p) {
    Vec4 v;
    Vec4 w;
    Vec4 u;
    Homing *h;
    s32 yaw;
    s32 pitch;
    s32 z;
    s32 angle;

    while (p != 0) {
        if (p->active == 0) {
            goto next;
        }
        h = &p->h;
        if (D_80058DCC[0] == 0) {
            p->h.life -= g_FrameCounter & 1;
        }
        if (p->h.life == 0) {
            if (p->trail != 0) {
                Trail_Release(p->trail);
            }
            if (p->type == 0x13) {
                if (p->owner->flags & 0x20000) {
                    D_80116A1C = 0;
                } else if (p->owner->flags & 0x40000) {
                    D_80116A20 = 0;
                } else {
                    Weapon_ApplyAreaDamage(p);
                }
            }
            if (p->type == 6 && !(p->flags & 0x20)) {
                Weapon_SplitClusterMissile(p);
            }
            Proj_Kill(p);
            goto next;
        }
        if (D_80058DCC[0] == 0) {
            if (p->h.delay != 0) {
                p->h.delay--;
            } else {
                p->flags |= 1;
            }
            if (h->speed < h->maxSpeed) {
                if (g_FrameCounter & 1) {
                    h->speed += 1;
                } else {
                    h->speed += 2;
                }
            }
            if (h->maxSpeed - h->speed > 0xFFFA) {
                h->speed += 5;
            }
            if (h->target != 0) {
                if (h->target->alive == 0 || (h->target->flags & 0x10)) {
                    if (p->flags & 8) {
                        Weapon_AcquireNearestTarget(p);
                    } else {
                        h->target = 0;
                        h->life = 0x5A;
                        p->vx = (p->mat[2] * h->speed) >> 12;
                        p->vy = (p->mat[5] * h->speed) >> 12;
                        p->vz = (p->mat[8] * h->speed) >> 12;
                    }
                    if (h->target == 0) {
                        Proj_UnregisterIncoming(p);
                    }
                } else {
                    if (h->timer != 0) {
                        h->timer--;
                    } else {
                        ApplyMatrixLV(h->target->mat, &h->offset, &u);
                        v.x = h->target->px + u.x - p->px;
                        v.y = h->target->py + u.y - p->py;
                        v.z = h->target->pz + u.z - p->pz;
                        ApplyTransposeMatrixLV(p->mat, &v, &v);
                        yaw = ratan2(v.x, v.z);
                        pitch = ratan2(-v.y, __builtin_abs(v.z));
                        yaw = Math_ClampAbs(yaw, h->turn);
                        pitch = Math_ClampAbs(pitch, h->turn);
                        Math_RotateMatrixYXZ(p->mat, yaw, pitch, 0);
                        if (p->owner != 0 && (p->owner->flags & 0x60000)) {
                            h->turn++;
                        }
                    }
                    p->px += (p->mat[2] * h->speed) >> 12;
                    p->py += (p->mat[5] * h->speed) >> 12;
                    p->pz += (p->mat[8] * h->speed) >> 12;
                }
            }
            if (h->target == 0) {
                p->px += p->vx;
                p->py += p->vy;
                p->pz += p->vz;
            }
        }
        switch (p->type) {
        case 21:
            angle = ((h->life << 8) + ((s32)p << 6)) & 0xFFF;
            if (h->mirror != 0) {
                angle = 0x1000 - angle;
            }
            w.x = (rsin(angle) * 50) >> 12;
            w.y = (-rcos(angle) * 50) >> 12;
            w.z = 0;
            ApplyMatrixLV(p->mat, &w, &w);
            p->model = D_80118C18;
            Projectile_DrawModel(p, 0x100);
            break;
        case 18:
            w.x = 0;
            w.y = 0;
            w.z = 0;
            p->model = D_80118B98;
            Projectile_DrawModel(p, 0x100);
            break;
        case 24:
            w.x = 0;
            w.y = 0;
            w.z = 0;
            p->model = D_80118BD8;
            Projectile_DrawModel(p, 0x100);
            break;
        case 19:
            w.x = 0;
            w.y = 0;
            w.z = 0;
            p->model = D_80118B58;
            Projectile_DrawModel(p, 0x100);
            if (p->owner != 0 && (p->owner->flags & 0x60000) && h->group < 2
                && (D_8011A110[h->group].mask & h->mask) && h->timer == 0) {
                Weapon_ApplyAreaDamage(p);
                Proj_Kill(p);
            }
            if (h->timer != 0) {
                h->timer--;
            }
            break;
        case 16:
            if (p->flags & 8) {
                w.x = 0;
                w.y = 0;
                w.z = 0;
                if ((u8)(h->life % 3) == 0) {
                    Flash_Spawn(&p->px, 0xF0B060, 0, 10, 0x9C4);
                }
            } else {
                w.x = Math_RandRange(-50, 50);
                w.y = Math_RandRange(-50, 50);
                w.z = Math_RandRange(-50, 50);
            }
            p->model = D_80118B58;
            Projectile_DrawModel(p, 0x100);
            break;
        case 6:
            w.x = 0;
            w.y = 0;
            w.z = 0;
            p->model = D_80118C58;
            Projectile_DrawModel(p, 0x100);
            break;
        default:
            angle = ((h->life << 10) + ((s32)p << 6)) & 0xFFF;
            if (h->mirror != 0) {
                angle = 0x1000 - angle;
            }
            w.x = (rsin(angle) * 100) >> 12;
            w.y = (-rcos(angle) * 100) >> 12;
            w.z = 0;
            ApplyMatrixLV(p->mat, &w, &w);
            break;
        }
        if (p->trail != 0 && D_80058DCC[0] == 0 && p->trail->proj == p) {
            u.x = p->px - ((p->mat[2] * 512) >> 12);
            u.y = p->py - ((p->mat[5] * 512) >> 12);
            u.z = p->pz - ((p->mat[8] * 512) >> 12);
            Trail_AddPoint(p->trail, &u, &w);
        }
    next:
        p = p->next;
    }
}
