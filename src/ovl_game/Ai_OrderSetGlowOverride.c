#include "common.h"
/** Ai_OrderSetGlowOverride @ 0x800ABC04 (GAME.OVL) [confirmed]
 * Order 45 (F039): obj+0x100 bit 0x4000000 = arg1 != 0 and copies the 6 levels ext+0x08..0x12 into
 * ext+0x18..0x22; colour levels of the model, not directional shields.
 */

extern s32 Ai_IsPlacedObjectAlive(void *);
extern void Ai_FinishOrder(void *);

void Ai_OrderSetGlowOverride(void *arg0) {
    void *obj;
    void *inst;

    obj = ((void **)arg0)[1];
    if (Ai_IsPlacedObjectAlive(obj) != 0) {
        inst = ((void **)obj)[7];
        if (((s32 *)arg0)[2] != 0) {
            *(s32 *)((u8 *)inst + 0x100) = *(s32 *)((u8 *)inst + 0x100) | 0x04000000;
        } else {
            *(s32 *)((u8 *)inst + 0x100) = *(s32 *)((u8 *)inst + 0x100) & 0xFBFFFFFF;
        }
        *(u16 *)(*(u8 **)inst + 0x18) = *(u16 *)(*(u8 **)inst + 0x8);
        *(u16 *)(*(u8 **)inst + 0x1A) = *(u16 *)(*(u8 **)inst + 0xA);
        *(u16 *)(*(u8 **)inst + 0x1C) = *(u16 *)(*(u8 **)inst + 0xC);
        *(u16 *)(*(u8 **)inst + 0x1E) = *(u16 *)(*(u8 **)inst + 0xE);
        *(u16 *)(*(u8 **)inst + 0x20) = *(u16 *)(*(u8 **)inst + 0x10);
        *(u16 *)(*(u8 **)inst + 0x22) = *(u16 *)(*(u8 **)inst + 0x12);
        Ai_FinishOrder(inst);
    }
}
