#include "common.h"
/** NamedObj_SetupWarpGate @ 0x800C6B90 (GAME.OVL) [confirmed]
 * Handler for the name 'WGATE' (0x80116f30): Fx_CreateWarpGate at the position and orientation of the object.
 */

extern void Math_CopyMatrixRot(void *, void *);
extern void Math_SetIdentityMatrix(void *);
extern void Fx_CreateWarpGate(void *, void *, void *);
extern s32 Callback_Nop;

void NamedObj_SetupWarpGate(u8 *arg0) {
    s32 pos[3];
    s32 rot[8];
    u8 *obj;

    obj = *(u8 **)(arg0 + 0x1C);
    if (obj != 0) {
        *(s32 *)(obj + 0x40) = (s32)&Callback_Nop;
        *(s32 *)(obj + 0xFC) &= 0xFFFEFFFF;
        pos[0] = *(s32 *)(obj + 0x14);
        pos[1] = *(s32 *)(obj + 0x18);
        pos[2] = *(s32 *)(obj + 0x1C);
        Math_CopyMatrixRot(obj + 0x10C, rot);
    } else {
        pos[0] = *(s32 *)(arg0 + 8);
        pos[1] = *(s32 *)(arg0 + 0xC);
        pos[2] = *(s32 *)(arg0 + 0x10);
        Math_SetIdentityMatrix(rot);
    }
    Fx_CreateWarpGate(pos, rot, obj);
}
