/** Ship_Create @ 0x8003051C (SLUS_009.24) [confirmed]
 * Obj_Create + Mem_Alloc(0x194) zeroed at +0x00; model from 8005c9f6+type*100 (part count, allocates n*0x2c in
 * ext+4), Obj_RegisterModel, zeroes ext+0x178..182.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern u8 D_8005C9F6[];
void *Obj_Create(s32, s32, s32, s32, s32);
void *Mem_Alloc(s32);
void memset_80042F00(void *, s32, s32);
void Math_SetIdentityMatrix(void *);
void Obj_RegisterEngineMesh(void *);

void *Ship_Create(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *obj;
    void *temp_v0;
    void *ptr;
    void *tail;

    obj = Obj_Create(arg0, arg1, arg2, arg3, arg4);
    temp_v0 = Mem_Alloc(0x194);
    FIELD(obj, void *, 0) = temp_v0;
    memset_80042F00(temp_v0, 0, 0x194);
    if (arg0 == 0) {
        Math_SetIdentityMatrix((u8 *)obj + 0x10C);
        FIELD(obj, s16, 0x162) = 0;
        FIELD(obj, s32, 0xFC) |= 1;
    }
    ptr = FIELD(obj, void *, 0);
    FIELD(ptr, s16, 0x74) = -1;
    ptr = FIELD(obj, void *, 0);
    FIELD(ptr, u16, 0x14) = *(u16 *)(D_8005C9F6 + arg0 * 100);
    ptr = FIELD(obj, void *, 0);
    if (FIELD(ptr, s16, 0x14) != 0) {
        FIELD(FIELD(obj, void *, 0), void *, 4) = Mem_Alloc(FIELD(ptr, s16, 0x14) * 0x2C);
    } else {
        FIELD(ptr, void *, 4) = NULL;
    }
    FIELD(FIELD(obj, void *, 0), s16, 0x16) = 0;
    Obj_RegisterEngineMesh(obj);
    FIELD(FIELD(obj, void *, 0), s16, 0x6E) = 0;
    tail = FIELD(obj, void *, 0);
    FIELD(tail, s16, 0x17C) = 0;
    FIELD(tail, s16, 0x17A) = 0;
    FIELD(tail, s16, 0x178) = 0;
    ptr = FIELD(obj, void *, 0);
    FIELD(ptr, s16, 0x182) = 0;
    FIELD(ptr, s16, 0x180) = 0;
    FIELD(ptr, s16, 0x17E) = 0;
    return obj;
}
