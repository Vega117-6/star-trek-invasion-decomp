#include "common.h"
/** Ship_EndWarpIn @ 0x800A67A8 (GAME.OVL) [confirmed]
 * Read: clears 0x40000 of +0x104, 0x2000000 of +0xfc, 0x400000 of +0x100, Trail_FreeAll, Ai_DispatchOrders or
 * rest 80030514, Script_RaiseEventType4; callers Ship_UpdateWarpIn, Script_ForceSpawnNow.
 */

struct ShipDesc {
    u8 pad0[0x4C];
    s32 field4C;
    s32 field50;
    s32 field54;
    u8 pad1[0x70 - 0x58];
    s16 orderCount;
    s16 pad2;
    s16 orderIndex;
};

struct Ship {
    struct ShipDesc *desc;
    u8 pad04[0x40 - 4];
    s32 field40;
    s32 field44;
    void *callback48;
    u8 pad4C[0xFC - 0x4C];
    s32 flagsFC;
    s32 flags100;
    s32 flags104;
};

struct Camera {
    s32 pad0;
    struct Ship *target;
};

extern struct Camera *g_CurrentCamera;
extern void Callback_Nop(void);
extern void Trail_FreeAll(void);
extern void Ai_DispatchOrders(struct Ship *ship);
extern void Script_RaiseShipReached(s32 a, s32 b);

void Ship_EndWarpIn(struct Ship *ship) {
    s32 field54;
    s32 flags;

    field54 = ship->desc->field54;
    if (ship->desc->field4C != 0) {
        Trail_FreeAll();
    }
    flags = ship->flags104;
    if (flags & 0x40000) {
        ship->flags104 = flags ^ 0x40000;
    }
    if (ship == g_CurrentCamera->target) {
        ship->callback48 = Callback_Nop;
        ship->field40 = ship->field44;
    } else {
        flags = ship->flagsFC;
        if (flags & 0x2000000) {
            flags ^= 0x2000000;
            ship->flagsFC = flags;
            if (flags & 0x200000) {
                ship->flagsFC = flags ^ 0x200000;
            }
        }
        if (ship->desc->orderCount != 0) {
            Ai_DispatchOrders(ship);
            ship->desc->orderIndex = -1;
        } else {
            ship->callback48 = Callback_Nop;
        }
    }
    flags = ship->flags100;
    if (flags & 0x400000) {
        ship->flags100 = flags ^ 0x400000;
    }
    Script_RaiseShipReached(ship->desc->field50, field54);
}
