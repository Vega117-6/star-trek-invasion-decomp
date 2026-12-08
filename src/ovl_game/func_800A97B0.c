#include "common.h"
/** Ai_OrderFlyStraight @ 0x800A97B0 (GAME.OVL) [confirmed]
 * Order 14: ext+0x2C = type+0x10*arg1/100 (also for the player, bit mask 0); for other ships obj+0x54 = duration
 * arg2*30 (0 = infinite 9999999), obj+0x58 = deceleration arg3, obj+0x48 = Ai_UpdateFlyStraight (no
 * Ai_FinishOrder: the order stays active).
 */

typedef struct ShipType { u8 pad0[0x10]; s32 hp; u8 pad1[0x44-0x14]; } ShipType;
typedef struct Inst { u8 pad0[0x2C]; s32 hp; u8 pad1[0xC8-0x30]; s16 type; } Inst;
typedef struct Ship { Inst *inst; u8 pad[0x48-4]; void *update; u8 pad2[0x54-0x4C]; s32 a; s32 b; } Ship;
typedef struct Obj { u8 pad[0x1C]; Ship *ship; } Obj;
typedef struct Ord { u8 pad[4]; Obj *obj; s32 pct; s32 count; s32 speed; } Ord;
extern s32 Ai_IsPlacedObjectAlive(void *);
extern s32 Ai_UpdateFlyStraight;
extern s32 D_80115ED8;
extern s32 D_80115ED4;
extern ShipType *D_8011C2FC;void Ai_OrderFlyStraight(Ord *o) {
    s32 count = o->count;
    Obj *obj = o->obj;
    s32 pct = o->pct;
    s32 speed = o->speed;
    if (count == 0) count = 0x98967F;
    if (Ai_IsPlacedObjectAlive(obj) != 0) {
        Ship *ship = obj->ship;
        Inst *inst = ship->inst;
        s16 type = inst->type;
        ShipType *t = D_8011C2FC + type; inst->hp = (t->hp * pct) / 100;
        if (ship != (Ship *)D_80115ED4 && ship != (Ship *)D_80115ED8) {
            ship->a = count * 0x1E;
            ship->b = speed;
            ship->update = &Ai_UpdateFlyStraight;
        }
    }
}
