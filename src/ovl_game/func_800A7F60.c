/** Ai_OrderSetTrail @ 0x800A7F60 (GAME.OVL) [confirmed]
 * Order 11: arg1=1 frees any existing trail and creates Trail_Create (length max(arg3,4), colour arg2) in
 * ext+0x4C; arg1=0 Trail_FreeAll; then Ai_FinishOrder.
 */
#include "common.h"

typedef struct TrailOffset {
    u8 bytes[8];
} TrailOffset;

extern TrailOffset D_8006C8A4;

s32 Ai_IsPlacedObjectAlive(void *object);
void Ai_FinishOrder(void **ship);
void *Trail_Create(void **ship, TrailOffset *offset, s32 count, s32 param, s32 zero, s32 width);
void Trail_FreeAll(void **ship);

void Ai_OrderSetTrail(void *arg0)
{
    TrailOffset offset = D_8006C8A4;
    TrailOffset *offsetPtr = &offset;
    s32 *order = arg0;
    void *object = (void *)order[1];
    s32 action = order[2];
    s32 param = order[3];
    s32 count = order[4];

    if (count < 4) {
        count = 4;
    }
    if (Ai_IsPlacedObjectAlive(object) != 0) {
        void **ship = *(void ***)((u8 *)object + 0x1C);

        if (action == 1) {
            if (*(void **)((u8 *)*ship + 0x4C) != NULL) {
                Trail_FreeAll(ship);
            }
            *(void **)((u8 *)*ship + 0x4C) = Trail_Create(ship, offsetPtr, count, param, 0, 8);
        } else if (action == 0 && *(void **)((u8 *)*ship + 0x4C) != NULL) {
            Trail_FreeAll(ship);
        }
        Ai_FinishOrder(*(void ***)((u8 *)object + 0x1C));
    }
}
