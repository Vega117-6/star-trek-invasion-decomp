/** Ai_OrderClearEffects @ 0x800ABE8C (GAME.OVL) [confirmed]
 * Order 48: arg1 == 1 closes the class 'e' (0x65) objects linked to the ship (obj+0x54 == object) with their
 * close function +0x4C; arg2 == 1 frees the emitter list ext+0x9C with Mem_Free.
 */
#include "common.h"

typedef struct AiBuffer {
    u8 unk00[0x48];
    struct AiBuffer *next;
} AiBuffer;

typedef struct AiOwner {
    u8 unk00[0x9C];
    AiBuffer *buffer;
} AiOwner;

typedef struct AiEffect {
    u8 unk00[0xC];
    s8 kind;
    u8 unk0D[0x4C - 0xD];
    void (*run)(struct AiEffect *);
} AiEffect;

typedef struct AiLinked {
    u8 unk00[0x1C];
    AiEffect *effect;
} AiLinked;

typedef struct AiOrder {
    AiOwner *owner;
    u8 unk04[0x54 - 0x4];
    AiLinked *target;
} AiOrder;

typedef struct AiPlacedObject {
    u8 unk00[0x1C];
    AiOrder *order;
} AiPlacedObject;

typedef struct AiObjectNode {
    u8 unk00[0xC];
    s8 type;
    u8 unk0D[0x130 - 0xD];
    struct AiObjectNode *next;
} AiObjectNode;

typedef struct AiOrderRequest {
    s32 unk00;
    AiPlacedObject *object;
    s32 modeA;
    s32 modeB;
} AiOrderRequest;

s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
void Ai_FinishOrder(void *);                        /* extern */
void Mem_Free(void *);                              /* extern */
void *Obj_GetListHead(s32);                         /* extern */

void Ai_OrderClearEffects(AiOrderRequest *arg0) {
    AiPlacedObject *object;
    AiOrder *order;
    AiObjectNode *node;
    AiLinked *target;
    AiEffect *effect;
    AiOwner *owner;
    AiBuffer *cursor;
    AiBuffer *freed;
    s32 modeA;
    s32 modeB;

    object = arg0->object;
    modeA = arg0->modeA;
    modeB = arg0->modeB;
    if (Ai_IsPlacedObjectAlive(object) != 0) {
        order = object->order;
        if (modeA == 1) {
            node = Obj_GetListHead(1);
            if (node != NULL) {
                do {
                    if (node->type == 0x65) {
                        target = order->target;
                        effect = target->effect;
                        if (effect != NULL) {
                            if (effect->kind != 0) {
                                if ((void *)target == (void *)object) {
                                    effect->run(effect);
                                }
                            }
                        }
                    }
                    node = node->next;
                } while (node != NULL);
            }
        }
        if (modeB == 1) {
            owner = order->owner;
            if (owner != NULL) {
                if (owner->buffer != NULL) {
                    cursor = owner->buffer->next;
                    if (cursor != NULL) {
                        do {
                            freed = cursor;
                            cursor = cursor->next;
                            Mem_Free(freed);
                        } while (cursor != NULL);
                    }
                    Mem_Free(order->owner->buffer);
                    order->owner->buffer = NULL;
                }
            }
        }
        Ai_FinishOrder(order);
    }
}
