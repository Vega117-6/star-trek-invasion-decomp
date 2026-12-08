#include "common.h"
/** Ai_OrderSetSpin @ 0x800AA314 (GAME.OVL) [confirmed]
 * Order 26: rotation speeds obj+4/+6/+8 = arg1..arg3 (with arg4 != 0: target angles ext+0x178..0x17C and
 * obj+0x104|=0x1000000); with arg1..3 all zero creates an Ai_UpdateSpinDown object that gradually zeroes them.
 */

typedef struct ShipData ShipData;

typedef struct Unit {
    ShipData *Data;
    s16 SpinX;
    s16 SpinY;
    s16 SpinZ;
    u8 pad1[0x104 - 0xA];
    u32 Flags;
    u8 pad2[0x164 - 0x108];
    s16 Speed;
} Unit;

struct ShipData {
    u8 pad0[0x178];
    s16 SpinX;
    s16 SpinY;
    s16 SpinZ;
};

typedef struct SpinObject {
    u8 pad0[0x48];
    void (*Update)(void);
    u8 pad1[0x54 - 0x4C];
    s32 Field54;
    s32 Field58;
    s32 Field5C;
    s32 Field60;
    u8 pad2[0xD0 - 0x64];
    Unit *Owner;
    s32 OwnerSpeed;
} SpinObject;

typedef struct PlacedObject {
    u8 pad0[0x1C];
    Unit *Unit;
} PlacedObject;

typedef struct SpinOrder {
    u8 pad0[4];
    PlacedObject *Obj;
    s32 X;
    s32 Y;
    s32 Z;
    s32 Mode;
} SpinOrder;

s32 Ai_IsPlacedObjectAlive(PlacedObject *Obj);
void Ai_FinishOrder(Unit *Unit);
SpinObject *Obj_Create(s32, s32, s32, s32, s32);
void Ai_UpdateSpinDown(void);

void Ai_OrderSetSpin(SpinOrder *Order) {
    PlacedObject *Obj = Order->Obj;
    s32 X = Order->X;
    s32 Y = Order->Y;
    s32 Z = Order->Z;
    s32 Mode = Order->Mode;
    Unit *Unit;
    SpinObject *Spin;

    if (Ai_IsPlacedObjectAlive(Obj) != 0) {
        Unit = Obj->Unit;
        if (X != 0) {
            goto Body;
        }
        if (Y != 0) {
            goto Body;
        }
        if (Z != 0) {
            goto Body;
        }
        Spin = Obj_Create(0, 0, 0, 0, 1);
        Spin->Update = Ai_UpdateSpinDown;
        Spin->Owner = Unit;
        Spin->OwnerSpeed = Unit->Speed;
        Spin->Field5C = 0;
        Spin->Field58 = 0;
        Spin->Field54 = 0;
        Spin->Field60 = Mode;
        goto Finish;
    Body:
        if (Mode == 0) {
            Unit->SpinX = X;
            Unit->SpinY = Y;
            Unit->SpinZ = Z;
        } else {
            Unit->Flags |= 0x1000000;
            Unit->Data->SpinX = X;
            Unit->Data->SpinY = Y;
            Unit->Data->SpinZ = Z;
        }
    Finish:
        Ai_FinishOrder(Unit);
    }
}
