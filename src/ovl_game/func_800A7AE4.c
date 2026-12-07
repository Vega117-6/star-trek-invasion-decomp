/** Ai_OrderFaceObject @ 0x800A7AE4 (GAME.OVL) [confirmed]
 * Order 10: slot+8 = object to face, slot+0xC = duration; duration 0 -> Ship_FaceTowards immediately +
 * Ai_FinishOrder, otherwise Ai_StartTimedTurn(ship, target, duration*3 frames). Both objects must be alive.
 */
#include "common.h"

typedef struct ObjectData {
    u8 pad0[0x1C];
    void *data;
} ObjectData;

extern s32 Ai_IsPlacedObjectAlive(ObjectData *obj);
extern void Ai_FinishOrder(void *data);
extern void Ai_StartTimedTurn(void *subjectData, void *targetData, s32 time);
extern void Ship_FaceTowards(void *subjectData, void *targetData);

void Ai_OrderFaceObject(s32 *args) {
    ObjectData *subject = (ObjectData *)args[1];
    ObjectData *target = (ObjectData *)args[2];
    s32 turnTime = args[3];

    if (Ai_IsPlacedObjectAlive(subject) && Ai_IsPlacedObjectAlive(target)) {
        if (turnTime == 0) {
            Ship_FaceTowards(subject->data, target->data);
            Ai_FinishOrder(subject->data);
        } else {
            Ai_StartTimedTurn(subject->data, target->data, turnTime * 3);
        }
    }
}
