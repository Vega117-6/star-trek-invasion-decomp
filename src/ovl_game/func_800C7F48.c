/** NamedObj_SetupHColB @ 0x800C7F48 (GAME.OVL) [confirmed]
 * Handler for the name 'HCOLB' (0x80116f50): saves the entity in 0x80058dbc and attaches it (Obj_AttachTo) to
 * HCOLA 0x80058db8 with offset 0x8006cc18.
 */
#include "common.h"

typedef struct NamedVec {
    s32 v[4];
} NamedVec;

typedef struct ObjChild {
    u8 unk0[0x10];
    s32 flags10;
} ObjChild;

typedef struct Obj {
    u8 unk0[0x14];
    s32 pos[3];
    u8 unk20[0x48 - 0x20];
    void (*callback)(void);
    u8 unk4C[0x104 - 0x4C];
    s32 flags104;
    u8 unk108[0x144 - 0x108];
    ObjChild *child;
} Obj;

typedef struct NamedObjSlot {
    u8 unk0[0x1C];
    Obj *obj;
} NamedObjSlot;

void ApplyMatrixLV(void *mtx, void *src, void *dst);
void Math_CopyMatrixRot(void *dst, void *src);
void Obj_AttachTo(Obj *obj, Obj *parent, s32 flag);
void Ai_StartCloakAttack(Obj *obj);
void Callback_Nop(void);

extern NamedVec D_8006CC18;
extern Obj *D_80058DB8;
extern Obj *D_80058DBC[];

void NamedObj_SetupHColB(NamedObjSlot *self) {
    NamedVec tmp;
    Obj *shared;
    u8 *sharedMtx;

    tmp = D_8006CC18;
    shared = D_80058DB8;
    D_80058DBC[0] = self->obj;
    sharedMtx = (u8 *)shared + 0x10C;
    ApplyMatrixLV(sharedMtx, &tmp, (u8 *)self->obj + 0x14);
    self->obj->pos[0] += shared->pos[0];
    self->obj->pos[1] += shared->pos[1];
    self->obj->pos[2] += shared->pos[2];
    Math_CopyMatrixRot(sharedMtx, (u8 *)self->obj + 0x10C);
    Obj_AttachTo(self->obj, shared, 1);
    self->obj->flags104 |= 0x800000;
    self->obj->callback = Callback_Nop;
    self->obj->child->flags10 &= ~1;
    self->obj->child->flags10 &= ~2;
    Ai_StartCloakAttack(self->obj);
}
