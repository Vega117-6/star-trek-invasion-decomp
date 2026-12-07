/** Obj_DrawSubMesh @ 0x80019B44 (SLUS_009.24) [confirmed]
 * loads SetRotMatrix/SetTransMatrix from 0x8005B430, writes obj[0xA+viewport]=1 (seen), decides subdivision
 * (flag obj+0xFC&0x40, scale obj+0xD<=6, z<threshold 0x80056AF8) and calls Model_DrawMesh(obj+0x10C, mesh,
 * subdiv, obj+0x14); callers Obj_DrawModel and Model_DrawNode.
 */
#include "common.h"

s32 Model_DrawMesh(void *, s32, s32, void *);
s32 SetRotMatrix(s32 *);
s32 SetTransMatrix(s32 *);
s32 D_80056958;
s32 D_80056AF8;
extern s16 D_80058DCC;
extern s32 D_8005B428;
extern s32 D_8005B430;

void Obj_DrawSubMesh(void *arg0, s32 arg1) {
    s32 shifted;
    s32 n;
    s32 *mat;
    mat = &D_8005B430;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    *(s8 *)((u8 *)arg0 + D_80058DCC + 0xA) = 1;
    n = *(s8 *)((u8 *)arg0 + 0xD);
    if (n >= 0) shifted = D_80056958 << n; else shifted = D_80056958 >> ((n >= 0) ? n : -n);
    if ((*(s32 *)((u8 *)arg0 + 0xFC) & 0x40) && (*(s8 *)((u8 *)arg0 + 0xD) < 7) && (D_8005B428 - shifted < D_80056AF8)) {
        Model_DrawMesh((u8 *)arg0 + 0x10C, arg1, 1, (u8 *)arg0 + 0x14);
    } else {
        Model_DrawMesh((u8 *)arg0 + 0x10C, arg1, 0, (u8 *)arg0 + 0x14);
    }
}
