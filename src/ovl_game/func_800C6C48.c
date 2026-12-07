/** NamedObj_SetupSpine @ 0x800C6C48 (GAME.OVL) [confirmed]
 * Handler for the name 'SPINE' (0x80116f38): activates the dome shield (Shield_ActivateDomeScaled), configures
 * the parts +0x144 and creates turrets model 0x6d with update 0x800c6fd8 and destruction 0x800c7778.
 */
#include "common.h"

typedef struct Vec4 {
    s32 x, y, z, w;
} Vec4;

typedef struct Vec8 {
    Vec4 v[2];
} Vec8;

typedef struct Slots {
    u8 pad0[0x10];
    u32 f10;
    u8 pad1[4];
    u16 v18;
    u8 pad2[2];
    s16 s1C;
    u8 pad3[2];
    u32 f20;
    u8 pad4[0x30 - 0x24];
    u32 f30;
    u8 pad5[0x40 - 0x34];
    u32 f40;
    u8 pad6[0x60 - 0x44];
    u32 f60;
    u8 pad7[4];
    u16 v68;
    u8 pad8[2];
    s16 s6C;
} Slots;

typedef struct Ship {
    u8 pad[0x3C];
    u16 hp;
    u8 pad1[0x44 - 0x3E];
} Ship;

typedef struct Obj {
    u8 pad0[0xC];
    s8 hpPct;
    s8 b0D;
    u8 pad1[0x3C - 0xE];
    s32 w3C;
    u8 pad2[0x48 - 0x40];
    void *w48;
    u8 pad3[0x50 - 0x4C];
    void *w50;
    u8 pad4[0x90 - 0x54];
    s16 h90, h92, h94, h96, h98, h9A, h9C, h9E, hA0, hA2;
    u8 pad5[0xD0 - 0xA4];
    struct Obj *parent;
    u8 pad6[0xF8 - 0xD4];
    s32 wF8;
    u32 wFC;
    u32 w100;
    u8 pad7[0x10C - 0x104];
    u8 mat[0x144 - 0x10C];
    Slots *slots;
} Obj;

typedef struct NamedObj {
    u8 pad0[0x1A];
    u8 type;
    u8 pad1;
    Obj *obj;
} NamedObj;

extern Vec8 D_8006CBB8;
extern Vec8 D_8006CBD8;
extern Vec8 D_8006CBF8;
extern Ship *D_8011C2FC;
extern s16 D_8011A19C;
void Shield_ActivateDomeScaled(Obj *obj);
s32 Trk_LoadByIndex(s32 index, s32 flag);
Obj *Obj_Create(s32 type, s32 a, s32 b, s32 c, s32 d);
void Math_CopyMatrixRot(void *src, void *dst);
void Math_CopyVector(void *src, void *dst);
void Spine_UpdateTurret(void);
void Spine_OnTurretDestroyed(void);

void NamedObj_SetupSpine(NamedObj *self) {
    Vec8 a = D_8006CBB8;
    Vec8 b = D_8006CBD8;
    Vec8 c = D_8006CBF8;
    Obj *obj = self->obj;
    Obj *turret;
    s32 track;    s32 flags;
    u32 wfc;
    s32 i;

    Shield_ActivateDomeScaled(obj);
    obj->hpPct = 100;
    obj->slots->f20 &= ~1;
    obj->slots->f20 &= ~2;
    obj->slots->f30 &= ~1;
    obj->slots->f30 &= ~2;
    obj->slots->f40 &= ~1;
    obj->slots->f40 &= ~2;
    obj->w100 &= ~2;
    obj->slots->f60 |= 8;
    obj->slots->v68 = D_8011C2FC[self->type].hp;
    obj->slots->s6C = 2;
    obj->slots->f10 |= 8;
    obj->slots->v18 = D_8011C2FC[self->type].hp;
    obj->slots->s1C = 3;
    track = Trk_LoadByIndex(0x6D, 1);
    D_8011A19C = Trk_LoadByIndex(0x17E, 1);
    i = 0;
    do {
        s32 off;
        Vec4 *src;
        Vec4 *vec;
        turret = Obj_Create(track, 0, 0, 0, 2);
        turret->w48 = Spine_UpdateTurret;
        turret->w50 = Spine_OnTurretDestroyed;
        turret->wF8 = 3000;
        turret->w3C = 400;
        turret->b0D = 0;
        wfc = turret->wFC;
        flags = turret->w100;
        wfc |= 0x10000;
        flags |= 0x8000000;
        turret->wFC = wfc;
        turret->w100 = flags;
        Math_CopyMatrixRot(obj->mat, turret->mat);
        off = i * 16;
        src = (Vec4 *)((u8 *)&c + off);
        turret->parent = obj;
        turret->h96 = 0;
        turret->h90 = src->x;
        turret->h92 = src->y;
        turret->h94 = src->z;
        i += 1;
        vec = (Vec4 *)((u8 *)&a + off);
        turret->h9A = 0;
        turret->h9C = 0;
        turret->h9E = 0;
        turret->hA0 = 0;
        turret->hA2 = 0;
        turret->h96 = 0;
        turret->h98 = 30;
        Math_CopyVector(vec, (u8 *)turret + 0x54);
        Math_CopyVector((u8 *)&b + off, (u8 *)turret + 0x60);
        Math_CopyVector(vec, (u8 *)turret + 0x78);
    } while (i < 2);
}
