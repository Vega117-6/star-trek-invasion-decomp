/** Ai_OrderSetHealth @ 0x800A9DC4 (GAME.OVL) [confirmed]
 * Order 21: obj+0x38 = type+0xC * arg1 / 100 (shields), obj+0x3C = type+0xE * arg2 / 100 (hull), copied to
 * ext+0x18C/0x190 and obj+0xFC |= 0x80000.
 */
#include "common.h"

typedef struct ShipData {
    u8 pad0[0xC8];
    s16 TypeIndex;
    u8 pad1[0x18C - 0xCA];
    s32 Health18C;
    s32 Shield190;
} ShipData;

typedef struct ShipType {
    u8 pad0[0xC];
    s16 Hull;
    s16 Shield;
    u8 pad1[0x44 - 0x10];
} ShipType;

typedef struct Unit {
    ShipData *Data;
    u8 pad0[0x38 - 0x4];
    s32 Health;
    s32 ShieldValue;
    u8 pad1[0xFC - 0x40];
    u32 Flags;
} Unit;

typedef struct PlacedObject {
    u8 pad0[0x1C];
    Unit *Unit;
} PlacedObject;

typedef struct Order {
    u8 pad0[4];
    PlacedObject *Obj;
    s32 HealthPct;
    s32 ShieldPct;
} Order;

extern ShipType *D_8011C2FC;

s32 Ai_IsPlacedObjectAlive(PlacedObject *Obj);
void Ai_FinishOrder(Unit *Unit);

void Ai_OrderSetHealth(Order *Order) {
    PlacedObject *Obj = Order->Obj;
    s32 HealthPct = Order->HealthPct;
    s32 ShieldPct = Order->ShieldPct;
    Unit *Unit;
    ShipType *Type;

    if ((Ai_IsPlacedObjectAlive(Obj) << 16) != 0) {
        Unit = Obj->Unit;
        Type = D_8011C2FC + Unit->Data->TypeIndex;
        Unit->Health = (Type->Hull * HealthPct) / 100;
        Unit->ShieldValue = (Type->Shield * ShieldPct) / 100;
        Unit->Data->Health18C = Unit->Health;
        Unit->Data->Shield190 = Unit->ShieldValue;
        Unit->Flags |= 0x80000;
        Ai_FinishOrder(Unit);
    }
}
