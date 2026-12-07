/** NamedObj_SetupThoop @ 0x800C69F0 (GAME.OVL) [confirmed]
 * Handler for the name 'THOOP' (0x80116fc0): zeroes the directional shields +0x08..+0x22, changes the flags of
 * +0xfc and calls Obj_ResetSpinSubMeshes.
 */
#include "common.h"

typedef struct {
    s16 pad0[4];
    s16 a[8];
    s16 b[6];
} ThoopData;

typedef struct {
    ThoopData *data;
    u8 pad4[0xF8];
    u32 flags;
} ThoopObj;

typedef struct {
    u8 pad0[0x1C];
    ThoopObj *obj;
} NamedObj;

void Obj_ResetSpinSubMeshes(ThoopObj *obj);

void NamedObj_SetupThoop(NamedObj *self) {
    ThoopObj *obj;
    s32 i;

    obj = self->obj;
    obj->flags |= 0x8000;
    obj->flags &= ~0x08000000;
    obj->flags &= ~0x80000000;
    obj->flags &= ~4;
    for (i = 0; i < 6; i++) {
        obj->data->a[i] = 0;
        obj->data->b[i] = 0;
    }
    Obj_ResetSpinSubMeshes(obj);
}
