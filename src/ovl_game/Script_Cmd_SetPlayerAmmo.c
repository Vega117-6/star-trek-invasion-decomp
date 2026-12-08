#include "common.h"
/** Script_Cmd_SetPlayerAmmo @ 0x800A2E3C (GAME.OVL) [confirmed]
 * Cmd 57, 3 args: player index 0 if Obj+0x1c of a0 == 0x80115ed4, otherwise 1; secondary slot (0x8011ac28, step
 * 0x2c, +0x8 = weapon id as in Weapon_BuildSecondaryList) with id a1 -> +0x10 (ammo) = a2. 0 uses in the DSMs.
 */

typedef struct Weapon {
    u8 pad0[8];
    s32 type;
    u8 pad1[4];
    s16 ammo;
    u8 pad2[0x2C - 0x12];
} Weapon;

typedef struct ShipWeapons {
    Weapon slots[15];
} ShipWeapons;

typedef struct Ship {
    u8 pad0[0x8C];
    s16 weaponCount;
    u8 pad1[0x1C0 - 0x8E];
} Ship;

typedef struct ScriptObj {
    u8 pad0[0x1C];
    s32 owner;
} ScriptObj;

extern Ship D_8005BDA8[];
extern ShipWeapons D_8011AC28[];
extern s32 g_PlayerShips;

s32 Script_Cmd_SetPlayerAmmo(void *ctx, s32 *args) {
    ScriptObj *obj;
    s32 type;
    s32 ammo;
    s32 index;
    Ship *ship;
    Weapon *slot;
    s32 i;

    obj = (ScriptObj *)*args;
    args++;
    type = *args;
    args++;
    ammo = *args;
    index = obj->owner != g_PlayerShips;
    ship = &D_8005BDA8[index];
    slot = D_8011AC28[index].slots;
    for (i = 0; i < ship->weaponCount; i++, slot++) {
        if (slot->type == type) {
            slot->ammo = ammo;
            break;
        }
    }
    return 1;
}
