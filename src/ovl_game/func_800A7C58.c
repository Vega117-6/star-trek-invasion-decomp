/** Ai_UpdateTimedTurn @ 0x800A7C58 (GAME.OVL) [confirmed]
 * Adds the 8.8 steps obj+0x54/0x58 to the angles obj+0xE/obj+0x10 (remainder in obj+0x5C/0x60) and closes the
 * order after obj+0x64 frames.
 */
#include "common.h"

typedef struct Order {
    u8 pad0[0xE];
    u16 turnA;
    u16 turnB;
    u8 pad12[0x54 - 0x12];
    s32 stepA;
    s32 stepB;
    s32 accA;
    s32 accB;
    s32 timer;
} Order;
void Ai_FinishOrder(Order *o);

void Ai_UpdateTimedTurn(Order *o) {
    s32 v;
    v = o->accA + o->stepA;
    o->accA = v;
    if (v & ~0xFF) {
        o->turnA += v >> 8;
        o->accA = (u8)o->accA;
    }
    v = o->accB + o->stepB;
    o->accB = v;
    if (v & ~0xFF) {
        o->turnB += v >> 8;
        o->accB = (u8)o->accB;
    }
    o->timer--;
    if (o->timer <= 0) {
        Ai_FinishOrder(o);
    }
}
