/** Ai_OrderSetSide @ 0x800A9CD8 (GAME.OVL) [confirmed]
 * Renamed (formerly SetFaction): arg1 != 0 sets bit 0x4000 of obj+0xFC (hostile = side B, used by
 * Ship_FindNearestEnemy and Ai_CountShipsOnSide; 0x4004 for type.category 0xB), arg1 == 0 clears it; bit
 * 0x8000000 is aligned to 0x4000. Does not touch ext+0x6E (true faction).
 */
#include "common.h"

extern s32 Ai_IsPlacedObjectAlive(void *);
extern void Ai_FinishOrder(void *);
extern u8 *D_8011C2FC;

typedef struct AiOrder {
    u8 pad0[4];
    u8 *obj;
    s32 flag;
} AiOrder;
void Ai_OrderSetSide(AiOrder *order) {
    u8 *obj;
    u8 *inst;
    s32 flag;
    u8 *entry;
    s32 flags;
    s32 saved;

    obj = order->obj;
    flag = order->flag;
    if (Ai_IsPlacedObjectAlive(obj) != 0) {
        inst = *(u8 **)(obj + 0x1C);
        entry = D_8011C2FC + *(s16 *)(*(u8 **)inst + 0xC8) * 0x44;
        if (flag != 0) {
            saved = *(s32 *)(inst + 0xFC);
            *(s32 *)(inst + 0xFC) = saved | 0x4000;
            if (*(s16 *)(entry + 0xA) == 0xB) {
                *(s32 *)(inst + 0xFC) = saved | 0x4004;
            }
        } else {
            flags = *(s32 *)(inst + 0xFC);
            if (!(flags & 0x4000)) {
                goto clear;
            }
            *(s32 *)(inst + 0xFC) = flags ^ 0x4000;
        }
        flags = *(s32 *)(inst + 0xFC);
        if (flags & 0x4000) {
            *(s32 *)(inst + 0xFC) = flags | 0x08000000;
        } else {
clear:
            if (flags & 0x08000000) {
                *(s32 *)(inst + 0xFC) = flags ^ 0x08000000;
            }
        }
        Ai_FinishOrder(inst);
    }
}
