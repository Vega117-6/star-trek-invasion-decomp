/** Ai_OrderFadeShipColor @ 0x800AB5B8 (GAME.OVL) [confirmed]
 * Order 40: arg1=0 reverses the fade (state ext+0x15C+0x16), otherwise allocates ext+0x15C (0x18) and
 * Color_InitFade from 0x808080 to RGB colour arg2..arg4 over arg5 frames (<<1).
 */
#include "common.h"

s32 Ai_IsPlacedObjectAlive(void *object);
void Ai_FinishOrder(void **ship);
void Color_InitFade(void *fade, s32 targetColor, s32 packedColor, s32 steps, s32 time);
void *Mem_Alloc(s32 size);

void Ai_OrderFadeShipColor(s32 *order)
{
    s32 duration = order[7];
    void *object = (void *)order[1];
    s32 flag = order[2];
    s32 red = order[3];
    s32 green = order[4];
    s32 blue = order[5];
    s32 steps = order[6];
    duration *= 2;

    if (Ai_IsPlacedObjectAlive(object) != 0) {
        void **ship = *(void ***)((u8 *)object + 0x1C);

        if (flag != 0) {
            s32 packedColor = red + (green << 8) + (blue << 16);

            if (*(void **)((u8 *)*ship + 0x15C) == NULL) {
                *(void **)((u8 *)*ship + 0x15C) = Mem_Alloc(0x18);
            }
            Color_InitFade(*(void **)((u8 *)*ship + 0x15C), 0x808080, packedColor, steps, duration);
        } else {
            u8 *fade = *(u8 **)((u8 *)*ship + 0x15C);

            if (fade != NULL) {
                s16 step = *(u16 *)(fade + 0x16);

                *(u16 *)(fade + 0x16) = (step / 2 == step * 2) ? 2 : 1;
            }
        }
        Ai_FinishOrder(ship);
    }
}
