#include "common.h"
/** Weapon_InitMineEntity @ 0x800AF70C (GAME.OVL) [confirmed]
 * Sets update +0x48=800afd9c, draw +0x40=800b0288, detonation +0x50=800b039c, weapon id +0x168, +0xF8 from table
 * 8011C308 (+0x0A, or +0x24 if 0x80000), state +0x166 (0 moving, 1 stopped), life +0x60 default 0x708, flashing
 * lights unless model 8011A18A; callers: Weapon_SpawnProjectileEntity and NamedObj_SetupPMine.
 */

typedef struct MineOwner {
    void **vtbl;            /* 0x00 */
    u8 pad04[0xF8];
    s32 field_FC;           /* 0xFC */
    s32 flags;              /* 0x100 */
    u8 pad104[8];
    u8 matrix[0x50];        /* 0x10C */
    u8 pad15C[8];
    s16 id;                 /* 0x164 */
} MineOwner;

typedef struct MineEnt {
    u8 pad00[0x0D];
    s8 field_0D;
    u8 pad0E[0x2A];
    s32 field_38;
    s32 field_3C;
    void *drawFn;           /* 0x40 */
    u8 pad44[4];
    void *updateFn;         /* 0x48 */
    u8 pad4C[4];
    void *detonateFn;       /* 0x50 */
    s32 field_54;
    u8 pad58[8];
    s32 timer;              /* 0x60 */
    u8 pad64[0x14];
    void *parent;           /* 0x78 */
    u8 pad7C[0x30];
    s32 posX;               /* 0xAC */
    s32 posY;
    s32 posZ;
    u8 padB8[0x18];
    MineOwner *owner;       /* 0xD0 */
    s32 ownerId;            /* 0xD4 */
    void *target;           /* 0xD8 */
    s32 targetId;           /* 0xDC */
    u8 padE0[0x18];
    s32 field_F8;
    s32 flagsA;             /* 0xFC */
    s32 flags;              /* 0x100 */
    u8 pad104[4];
    s32 field_108;
    u8 matrix[0x50];        /* 0x10C */
    u8 pad15C[4];
    s16 id;                 /* 0x160 */
    u8 pad162[4];
    s8 field_166;
    u8 pad167;
    s8 type;                /* 0x168 */
} MineEnt;

extern s16 D_80058DCC;
extern u8 D_8005BDC4[];
extern u8 D_8005C9DA[];
extern s16 D_8011A18A;
extern u8 *D_8011C308;
extern void Weapon_DrawMineEntity();
extern void Weapon_StartEntityDetonation();
extern void Weapon_UpdateMineEntity();
extern struct { u8 **p; } D_80058C98;

void Math_CopyMatrixRot(void *, void *);
s32 Math_RandRangeSigned(s32, s32);
void Obj_AddBlinkLight(void *, s32, s32, s32, s32);

void Weapon_InitMineEntity(MineEnt *e, MineOwner *owner, s32 *pos, s32 type, s32 timer) {
    u8 *src;
    u8 *tbl;
    u8 *base;
    s32 fl;

    if (timer == 0) {
        timer = 0x708;
    }
    src = owner->matrix;
    if (owner->field_FC & 0x60000) {
        src = D_8005BDC4 + D_80058DCC * 0x1C0;
    }
    base = D_8011C308;
    e->updateFn = Weapon_UpdateMineEntity;
    e->drawFn = Weapon_DrawMineEntity;
    e->detonateFn = Weapon_StartEntityDetonation;
    e->type = type;
    fl = e->flags;
    *(s32 *)((u8 *)e + 0x108) = *(s32 *)((u8 *)owner->vtbl + 0x50);
    tbl = base + type * 0x34;
    if (fl & 0x80000) {
        e->field_F8 = *(u16 *)(tbl + 0x24);
    } else {
        e->field_F8 = *(u16 *)(tbl + 0xA);
    }
    e->flagsA |= 0x2200;
    e->flags |= 0x1000;
    e->field_F8 = *(s16 *)(D_8005C9DA + e->id * 0x64);
    e->owner = owner;
    e->ownerId = owner->id;
    if (owner == (MineOwner *)D_80058C98.p[1]) {
        e->target = 0;
        e->targetId = 0;
    } else {
        e->target = owner;
        e->targetId = owner->id;
    }
    Math_CopyMatrixRot(src, e->matrix);
    e->field_0D = -2;
    e->field_38 = 0;
    e->field_3C = 1;
    if (pos != 0) {
        e->field_166 = 0;
        e->field_54 = Math_RandRangeSigned(0x19, 0x32);
        e->posX = pos[0];
        e->posY = pos[1];
        e->posZ = pos[2];
    } else {
        e->field_166 = 1;
        e->flagsA |= 0x10000;
    }
    *(volatile s32 *)&e->timer = timer;
    if (e->id != D_8011A18A) {
        Obj_AddBlinkLight(e, 0xC03030, 0, 0x1F, 0xA);
        Obj_AddBlinkLight(e, 0xC03030, 0, 0x21, 0xA);
        Obj_AddBlinkLight(e, 0xC03030, 0, 0x22, 0xA);
    }
    e->parent = owner;
    e->flags |= owner->flags & 0x02040000;
}
