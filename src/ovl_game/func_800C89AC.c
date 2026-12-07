/** NamedObj_UpdateSteam @ 0x800C89AC (GAME.OVL) [confirmed]
 * Callback created by the STEAM name handler: if the source (obj+0xD0) has +0xC==0 calls the destructor +0x4C,
 * otherwise pushes by vector>>6 the objects of type m within radius +0xF8 (excluding player 8011E1E8 if
 * 8011E22C)
 */
#include "common.h"

#define OBJ_S8(p, off) (*(s8 *)((u8 *)(p) + (off)))
#define OBJ_S16(p, off) (*(s16 *)((u8 *)(p) + (off)))
#define OBJ_S32(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define OBJ_PTR(p, off) (*(void **)((u8 *)(p) + (off)))

extern void *Obj_GetListHead(s32);
extern s32 Math_VectorLength(s32 *);
extern void VectorNormal(s32 *, s32 *);
extern s32 D_8011E1E8[];

void NamedObj_UpdateSteam(void *arg0) {
    void *s1;
    void *s0;
    s32 sp[3];

    s1 = OBJ_PTR(arg0, 0xD0);
    if (OBJ_S8(s1, 0xC) == 0) {
        void (*callback)(void *) = (void (*)(void *))OBJ_PTR(arg0, 0x4C);
        callback(arg0);
        return;
    }
    s0 = Obj_GetListHead(1);
    if (s0 == NULL) {
        return;
    }
    do {
        if (OBJ_S8(s0, 0xC) == 0x6D && (s0 != (void *)D_8011E1E8[0] || OBJ_S16(D_8011E1E8, 0x44) == 0)) {
            sp[0] = OBJ_S32(s0, 0x14) - OBJ_S32(s1, 0x14);
            sp[1] = OBJ_S32(s0, 0x18) - OBJ_S32(s1, 0x18);
            sp[2] = OBJ_S32(s0, 0x1C) - OBJ_S32(s1, 0x1C);
            if (Math_VectorLength(sp) < OBJ_S32(s1, 0xF8)) {
                VectorNormal(sp, sp);
                OBJ_S32(s0, 0x14) += sp[0] >> 6;
                OBJ_S32(s0, 0x18) += sp[1] >> 6;
                OBJ_S32(s0, 0x1C) += sp[2] >> 6;
            }
        }
        s0 = OBJ_PTR(s0, 0x130);
    } while (s0 != NULL);
}
