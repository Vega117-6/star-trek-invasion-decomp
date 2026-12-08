#include "common.h"
/** Tractor_CreateShipLink @ 0x8008BCE4 (GAME.OVL) [confirmed]
 * Object type 0x69 with +0x48 update, +0x40 draw, +0x4c destroy; +0x54 source, +0x58 captured; saves callbacks
 * +0x48/+0x40 into +0x5c/+0x60 of the ship and replaces them with rest ones, flag +0xfc|=0x2001000, speed +0x2c;
 * distances/3000 if target is the player (width 0x398, 7 strips), otherwise /6000 (0xaf0, 8 strips); color
 * 0x600060 (0x53900 if hostile source 0x4000).
 */

typedef struct ShipModel {
    u8 pad0[0x28];
    s32 field28;
    s32 field2C;
    u8 pad30[0x20];
    s32 field50;
} ShipModel;

typedef struct ShipObj {
    ShipModel *model;
    u8 pad4[0x34];
    s32 field38;
    s32 count3C;
    void (*draw)(void);
    u8 pad44[4];
    void (*update)(void);
    u8 pad4C[0xB0];
    u32 flags;
} ShipObj;

typedef struct ShipLink {
    ShipObj *owner;
    ShipObj *target;
    void (*savedUpdate)(void);
    void (*savedDraw)(void);
    u32 f10;
    s32 arr14[12];
    s16 s44[8];
    s16 s54[8];
    s16 s64[8];
    u16 s74;
    u16 s76;
    s16 pad78;
    s16 s7A;
    s16 s7C;
    s16 s7E;
    s16 s80;
    s16 s82;
    s16 pad84;
    s16 count86;
    s16 s88;
    s16 s8A;
    s16 s8C;
    s16 s8E;
    s32 s90;
    s32 s94;
} ShipLink;

extern s32 D_80116B10[];
extern s32 D_80116B20[];
extern u16 D_8011D748[];
extern u16 D_8011D74A;
extern u8 Tractor_DestroyShipLink[];
extern u8 Tractor_DrawShipLink[];
extern u8 Tractor_UpdateShipLink[];
extern u8 Callback_Nop[];

typedef struct SndCameraRef {
    s32 pad0;
    ShipObj *ship;
} SndCameraRef;
extern SndCameraRef *g_CurrentCamera;

s32 Math_RandRange(s32 lo, s32 hi);
s32 Math_RandRangeSigned(s32 lo, s32 hi);
u8 *Obj_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 Obj_GetSpeed(void *obj);
void Ship_GetHullPointToward(ShipObj *ship, void *pos, s32 *out, s32 a, s32 b);
void Tractor_ReleasePlayerHoldOn(ShipObj *ship);

void Tractor_CreateShipLink(ShipObj *owner, ShipObj *target, s32 arg2) {
    s32 vec[3];
    s32 idx;
    s32 lim38;
    s32 lim40;
    s32 lim48;
    s32 n;
    s32 *p4;
    s32 *p2;
    u8 *pa;
    u8 *ps;
    s32 v;
    s32 a;
    s32 lo;
    s16 r;
    u8 *obj;
    ShipLink *link;
    s32 *baseA;
    s32 *baseB;

    Tractor_ReleasePlayerHoldOn(target);
    if (!(target->flags & 0x10) && target->count3C > 0) {
        obj = Obj_Create(0, 0, 0, 0, 1);
        *(void **)(obj + 0x48) = Tractor_UpdateShipLink;
        *(void **)(obj + 0x40) = Tractor_DrawShipLink;
        *(void **)(obj + 0x4C) = Tractor_DestroyShipLink;
        *(s8 *)(obj + 0xC) = 0x69;
        *(ShipObj **)(obj + 0x54) = owner;
        *(ShipObj **)(obj + 0x58) = target;
        *(s16 *)(obj + 0xCC) = 0x64;
        link = (ShipLink *)(obj + 0x54);
        idx = 0;
        if (g_CurrentCamera->ship == target) {
            lim38 = 0x25;
            lim40 = 0x1B;
            lim48 = 0x4F;
            *(s16 *)(obj + 0xCE) = 0x398;
            *(s16 *)(obj + 0xD8) = 5;
            *(s16 *)(obj + 0xDA) = 7;
            *(s16 *)(obj + 0xD6) = arg2 / 3000;
        } else {
            lim38 = 0xC8;
            lim40 = 0x37;
            lim48 = 0x9E;
            *(s16 *)(obj + 0xCE) = 0xAF0;
            *(s16 *)(obj + 0xD8) = 2;
            *(s16 *)(obj + 0xDA) = 8;
            *(s16 *)(obj + 0xD6) = arg2 / 6000;
        }
        if (link->s82 < 2) {
            link->s82 = 2;
        }
        if (owner->flags & 0x100) {
            Ship_GetHullPointToward(owner, (u8 *)target + 0x14, vec, 0, 0);
        } else {
            vec[2] = 0;
            vec[1] = 0;
            vec[0] = 0;
        }
        link->s74 = D_8011D74A;
        link->s76 = D_8011D748[0];
        if (owner->flags & 0x4000) {
            link->f10 = 0x53900;
        } else {
            link->f10 = 0x600060;
        }
        link->s7E = 7;
        link->s8A = 0x32;
        link->s7C = 0;
        link->s80 = 0;
        link->s88 = 0;
        link->s8C = 5;
        link->s8E = 0;
        baseA = D_80116B10;
        baseB = D_80116B20;
        n = 0;
        if (n < link->count86) {
            pa = (u8 *)link;
            p4 = (s32 *)(idx * 4 + (s32)baseA);
            p2 = (s32 *)(idx * 4);
            p2 = (s32 *)((s32)p2 + (s32)baseB);
            do {
            lo = lim38 + Math_RandRange(-lim38 >> 1, lim38 * 8);
            a = link->s7A;
            r = Math_RandRange(-a, a - lo);
            link->s44[n] = r;
            link->s54[n] = r + lo;
            link->s64[n] = Math_RandRangeSigned(lim40, lim48);
            if (owner->flags & 0x4000) {
                v = *p2;
            } else {
                v = *p4;
            }
            p4++;
            p2++;
            idx++;
            if (idx >= 4) {
                p4 = baseA;
                p2 = baseB;
                idx = 0;
            }
            *(s32 *)(pa + 0x14) = v;
            pa += 4;
            n++;
            } while (n < link->count86);
        }
        target->model->field2C = Obj_GetSpeed(obj) << 8;
        target->model->field28 = 0;
        link->savedUpdate = target->update;
        link->savedDraw = target->draw;
        link->s90 = owner->model->field50;
        link->s94 = target->model->field50;
        target->update = (void (*)(void))Callback_Nop;
        target->draw = (void (*)(void))Callback_Nop;
        target->flags |= 0x02001000;
    }
}
