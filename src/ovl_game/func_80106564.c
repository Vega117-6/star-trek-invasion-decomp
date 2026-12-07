/** Borg_SpawnSphere @ 0x80106564 (GAME.OVL) [confirmed]
 * Ship_Create of model 80117144+0x5E8 ('bgsphr') at the given point, +0xFC|=0x8010000, shields and hull
 * (+0x38/+0x3C) 300, +0x48=UpdateSphere, +0x50=OnSphereDestroyed, timer +0xB8=90, direction +0xAC = Z axis of
 * the given matrix.
 */
#include "common.h"

typedef struct BorgState {
    u8 pad0[0x5E8];
    s32 field5E8;
    s32 field5EC;
    s32 field5F0;
} BorgState;

typedef struct SphereObj {
    struct SphereObj *parent;
    u8 pad04[0x0D - 0x04];
    s8 field0D;
    u8 pad0E[0x38 - 0x0E];
    s32 field38;
    s32 field3C;
    void (*field40)(void);
    u8 pad44[4];
    void (*field48)(void);
    u8 pad4C[4];
    void (*field50)(void);
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad60[0xAC - 0x60];
    s32 paramA;
    s32 paramB;
    s32 paramC;
    s32 field_B8;
    u8 padBC[0xFC - 0xBC];
    u32 flags;
    u32 flags2;
} SphereObj;

extern SphereObj *Ship_Create(s32, s32, s32, s32, s32);
extern void Borg_OnSphereDestroyed(void);
extern void Borg_UpdateSphere(void);
extern void Obj_DrawModel(void);
extern BorgState *D_80117144;

void Borg_SpawnSphere(s32 *pos, s16 *params) {
    SphereObj *obj;

    obj = Ship_Create(D_80117144->field5E8, pos[0], pos[1], pos[2], 1);
    obj->field0D = (s8)D_80117144->field5EC;
    obj->flags |= 0x10000;
    obj->flags |= 0x08000000;
    obj->flags2 |= 0x2000;
    obj->field50 = Borg_OnSphereDestroyed;
    obj->field48 = Borg_UpdateSphere;
    obj->parent->field50 = (void (*)(void))D_80117144->field5F0;
    obj->field40 = Obj_DrawModel;
    obj->field38 = 0x12C;
    obj->field3C = 0x12C;
    obj->posX = pos[0];
    obj->posY = pos[1];
    obj->posZ = pos[2];
    obj->paramA = params[2];
    obj->paramB = params[5];
    obj->paramC = params[8];
    obj->field_B8 = 0x5A;
}
