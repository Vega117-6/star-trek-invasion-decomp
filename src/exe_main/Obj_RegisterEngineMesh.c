#include "common.h"
/** Obj_RegisterEngineMesh @ 0x80038B84 (SLUS_009.24) [confirmed]
 * If the type (0x8005C9B0+type*100) has flag 0x800 and obj+0 is non-null, puts the object in 0x80066988 (max
 * 0x28) and sets the 6 band intensities +8..+0x12 (4000 if +0x6E==0, otherwise 0) and the targets +0x18..+0x22.
 * Called from Ship_Create.
 */

void Obj_UnregisterEngineMesh(void);
s32 D_80056A80;
extern u16 D_8005C370;
extern u32 D_8005C9B0[];
extern void *D_80066988[];

typedef struct Mesh {
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    u16 f10;
    u16 f12;
    u8 pad14[4];
    u16 f18;
    u16 f1A;
    u16 f1C;
    u16 f1E;
    u16 f20;
    u16 f22;
    u16 f24;
    u8 pad26[0x48];
    s16 f6E;
} Mesh;

typedef struct Obj {
    Mesh *mesh;
    u8 pad4[0x15C];
    s16 type;
} Obj;

void Obj_RegisterEngineMesh(Obj *obj) {
    if (D_80056A80 < 0x28 && (D_8005C9B0[obj->type * 25] & 0x800) && obj->mesh != 0) {
        Obj_UnregisterEngineMesh();
        D_80066988[D_80056A80] = obj;
        obj->mesh->f8 = 0;
        obj->mesh->fA = 0;
        obj->mesh->fC = 0;
        D_80056A80 += 1;
        if (obj->mesh->f6E == 0) {
            obj->mesh->fE = 0xFA0;
            obj->mesh->f10 = 0xFA0;
            obj->mesh->f12 = 0xFA0;
        } else {
            obj->mesh->fE = 0;
            obj->mesh->f10 = 0;
            obj->mesh->f12 = 0;
        }
        obj->mesh->f18 = obj->mesh->f8;
        obj->mesh->f1A = obj->mesh->fA;
        obj->mesh->f1C = obj->mesh->fC;
        obj->mesh->f1E = obj->mesh->fE;
        obj->mesh->f20 = obj->mesh->f10;
        obj->mesh->f22 = obj->mesh->f12;
        obj->mesh->f24 = D_8005C370;
    }
}
