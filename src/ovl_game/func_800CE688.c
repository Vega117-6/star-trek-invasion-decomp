#include "common.h"
/** BorgTube_DeactivateElement @ 0x800CE688 (GAME.OVL) [confirmed]
 * Deactivates slot param_2 of the 15 at tube+0x14: saves the transform and matrix of object +0x5c into the
 * element (Obj_SaveTransform, Model_WorldToNode), destroys the object unless type 0x8000, zeroes +0x5c and the
 * slot, decrements tube+0x10; caller BorgTube_DeactivateElementsOutsideNodes 800d1e40.
 */

s32 Math_CopyMatrixRot(void *, void *);
s32 Model_WorldToNode(void *, void *, s32, void *, void *);
s32 Obj_Destroy(void *);
s32 Obj_SaveTransform(void *, void *, void *, s32);

void BorgTube_DeactivateElement(void *arg0, s32 arg1) {
    void *elem;
    void *obj;

    elem = *(void **)((u8 *)arg0 + arg1 * 4 + 0x14);
    obj = *(void **)((u8 *)elem + 0x5C);
    if (obj != NULL) {
        if (*(s32 *)elem != 0x40) {
            if (*(s32 *)elem == 0x80) {
                Obj_SaveTransform(obj, elem, arg0, 0x4C);
            }
        } else {
            Obj_SaveTransform(obj, elem, arg0, 0x34);
        }
        Math_CopyMatrixRot((u8 *)obj + 0x10C, (u8 *)elem + 4);
        Model_WorldToNode(arg0, elem, *(s32 *)((u8 *)elem + 0x58), (u8 *)obj + 0x14, (u8 *)elem + 0x24);
        *(s32 *)((u8 *)elem + 0x34) = *(s32 *)((u8 *)obj + 0x38);
        *(s32 *)((u8 *)elem + 0x38) = *(s32 *)((u8 *)obj + 0x3C);
        if (*(s32 *)elem != 0x8000) {
            Obj_Destroy(obj);
        }
        *(void **)((u8 *)elem + 0x5C) = NULL;
    }
    *(s32 *)((u8 *)arg0 + 0x10) = *(s32 *)((u8 *)arg0 + 0x10) - 1;
    *(s32 *)((u8 *)arg0 + arg1 * 4 + 0x14) = 0;
}
