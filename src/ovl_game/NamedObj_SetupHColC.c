#include "common.h"
/** NamedObj_SetupHColC @ 0x800C80B0 (GAME.OVL) [confirmed]
 * Handler for the name 'HCOLC' (0x80116f58): attaches the entity to HCOLA with Obj_AttachTo, like HCOLB.
 */

#define OBJ_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define OBJ_PTR(p, off) (*(void **)((u8 *)(p) + (off)))

typedef struct Matrix16 {
    s32 word[4];
} Matrix16;

extern Matrix16 D_8006CC28;
extern void *D_80058DB8;
extern void *D_80058DC0;
extern void ApplyMatrixLV(void *, s32 *, void *);
extern void Math_CopyMatrixRot(void *, void *);
extern void Obj_AttachTo(void *, void *, s32);
extern void Callback_Nop(void);

void NamedObj_SetupHColC(void *arg0) {
    Matrix16 sp10;
    void *obj;
    void *s1;
    void *s2;

    sp10 = D_8006CC28;
    obj = OBJ_PTR(arg0, 0x1C);
    s1 = D_80058DB8;
    D_80058DC0 = obj;
    s2 = (u8 *)s1 + 0x10C;
    ApplyMatrixLV(s2, sp10.word, (u8 *)OBJ_PTR(arg0, 0x1C) + 0x14);
    OBJ_S32(OBJ_PTR(arg0, 0x1C), 0x14) += OBJ_S32(s1, 0x14);
    OBJ_S32(OBJ_PTR(arg0, 0x1C), 0x18) += OBJ_S32(s1, 0x18);
    OBJ_S32(OBJ_PTR(arg0, 0x1C), 0x1C) += OBJ_S32(s1, 0x1C);
    Math_CopyMatrixRot(s2, (u8 *)OBJ_PTR(arg0, 0x1C) + 0x10C);
    Obj_AttachTo(OBJ_PTR(arg0, 0x1C), s1, 1);
    OBJ_S32(OBJ_PTR(arg0, 0x1C), 0x104) |= 0x800000;
    *(void **)((u8 *)OBJ_PTR(arg0, 0x1C) + 0x48) = (void *)Callback_Nop;
    OBJ_S32(OBJ_PTR(OBJ_PTR(arg0, 0x1C), 0x144), 0x30) &= ~1;
    OBJ_S32(OBJ_PTR(OBJ_PTR(arg0, 0x1C), 0x144), 0x30) &= ~2;
}
