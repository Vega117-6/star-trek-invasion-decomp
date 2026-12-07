/** Ai_OrderAddScriptedFire @ 0x800A9ED4 (GAME.OVL) [confirmed]
 * Order 23: allocates an 0x18-byte entry appended to the ext+0x94 list: +0 radius arg1*3000, +4 target set arg5,
 * +0xC active, +0x10 period arg2*30, +0x12 random timer, +0x14/+0x16 variation arg3/arg4; read by
 * Ai_UpdateScriptedFire.
 */
#include "common.h"

typedef struct FireNode {
    s32 timer;
    s32 data;
    struct FireNode *next;
    s16 active;
    u16 padding;
    s16 interval;
    s16 random;
    s16 x;
    s16 y;
} FireNode;

s32 Ai_IsPlacedObjectAlive(void *object);
void Ai_FinishOrder(void **ship);
s16 Math_RandRange(s32 min, s32 max);
void *Mem_Alloc(s32 size);

void Ai_OrderAddScriptedFire(void *arg0)
{
    s32 *order = arg0;
    void *object = (void *)order[1];
    s32 shotIndex = order[2];
    s32 index = order[3];
    s32 interval = index * 0x1E;
    s32 paramX = order[4];
    s32 paramY = order[5];
    s32 paramData = order[6];

    if (Ai_IsPlacedObjectAlive(object) != 0) {
        void **ship = *(void ***)((u8 *)object + 0x1C);
        FireNode *node = Mem_Alloc(0x18);
        FireNode *cursor;

        node->next = NULL;
        cursor = *(FireNode **)(*(u8 **)ship + 0x94);
        if (cursor == NULL) {
            *(FireNode **)(*(u8 **)ship + 0x94) = node;
        } else {
            while (cursor->next != NULL) {
                cursor = cursor->next;
            }
            cursor->next = node;
        }
        node->active = 1;
        node->timer = shotIndex * 0xBB8;
        node->interval = interval;
        node->random = Math_RandRange(0, interval);
        node->x = paramX;
        node->y = paramY;
        node->data = paramData;
        Ai_FinishOrder(ship);
    }
}
