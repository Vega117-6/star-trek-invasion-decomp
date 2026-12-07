/** Obj_SpinSubMeshes @ 0x800DDCB8 (GAME.OVL) [confirmed]
 * r=(obj+0x54 + obj+0x58)&0xFFF saved in +0x54, for 5 entries of table 80118860 (indices into the obj+0x144
 * parts array, stride 0x10) sets flag 0x10, identity and RotMatrixZ(r) with r alternating r / 0x1000-r (opposite
 * directions); only direct caller Obj_ResetSpinSubMeshes.
 */
#include "common.h"

void Math_SetIdentityMatrix(void *);
void RotMatrixZ(s32, void *);
extern s32 D_80118860[];

typedef struct SubMesh { s32 *hdr; s32 *mat; u8 pad[8]; } SubMesh;
typedef struct Obj { u8 pad0[0x54]; s32 angle; s32 speed; u8 pad1[0x144 - 0x5C]; SubMesh *subs; } Obj;

void Obj_SpinSubMeshes(Obj *obj) {
    s32 i;
    s32 angle;
    SubMesh *sub;

    obj->angle = (obj->angle + obj->speed) & 0xFFF;
    angle = obj->angle;
    for (i = 0; i < 5; i++) {
        sub = &obj->subs[D_80118860[i]];
        sub->mat[0] = 0x10;
        Math_SetIdentityMatrix(sub->mat + 4);
        RotMatrixZ(angle, sub->mat + 4);
        angle = 0x1000 - angle;
    }
}
