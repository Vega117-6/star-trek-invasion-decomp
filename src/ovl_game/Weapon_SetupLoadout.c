#include "common.h"
/** Weapon_SetupLoadout @ 0x8007BE50 (GAME.OVL) [confirmed]
 * Read: weapon mask = ship type 8011C2FC+class*0x44 +0x24 (0xFFFFFFFF for AI loadout 2; OR with 8005BD84[p] in
 * missions 0xD9..0xF6), then ClearSlots, BuildPrimaryList, BuildSecondaryList, ApplyFireRates, sets
 * 8005BF04/08/0C and hardpoint position 8005BF10.
 */

typedef struct ShipInfo {
    u8 pad00[0x1A];
    u8 typeIndex;           /* 0x1A */
} ShipInfo;

typedef struct ShipHull {
    u8 pad00[0x50];
    ShipInfo *info;         /* 0x50 */
} ShipHull;

typedef struct ShipObj {
    ShipHull *hull;         /* 0x00 */
} ShipObj;

typedef struct ShipType {
    u8 pad00[0x24];
    s32 mask;               /* 0x24 */
    s32 groupMask;          /* 0x28 */
    u8 pad2C[0x18];
} ShipType;                 /* 0x44 */

typedef struct Loadout {
    u8 pad00[0x15C];
    s32 primary;            /* 0x15C */
    s32 secondary;          /* 0x160 */
    s32 count;              /* 0x164 */
    s32 hardpoint[3];       /* 0x168 */
    u8 pad174[0x4C];
} Loadout;                  /* 0x1C0 */

extern s32 D_8005BCF8[];
extern s16 D_8005BD94;
extern Loadout D_8005BDA8[];
extern ShipObj *g_PlayerShips;
extern ShipObj *D_80115ED8;
typedef struct { s32 vx, vy, vz; } Vec3W;
extern Vec3W D_80115EF8;
extern u8 D_8011A5E0[];
extern s32 D_8011AC18;
extern s32 D_8011AC1C;
extern u8 D_8011AC28[];
extern ShipType *g_ShipTypes;

void Ship_GetHardpointPos(ShipObj *, s32, s32 *);
void Weapon_ApplyFireRates(s32);
void Weapon_BuildPrimaryList(ShipType *, void *, s32, Loadout *);
void Weapon_BuildSecondaryList(ShipType *, void *, s32, Loadout *);
void Weapon_ClearSlots(s32);
void Weapon_ComputeGroupMaskFlags(s32, s32);

void Weapon_SetupLoadout(s32 slot) {
    ShipObj *ship;
    s32 n;
    s32 *hp;
    ShipType *type;
    Loadout *lo;
    s32 mask;
    u8 *pl = D_8011A5E0 + slot * 0x1E0;
    u8 *sl = D_8011AC28 + slot * 0x294;

    D_8005BD94 = 0;
    if (slot != 1) {
        do { type = 0; } while (0);
        if (slot >= 2) goto def;
        if (slot != 0) goto def;
        ship = g_PlayerShips;
    } else {
        ship = D_80115ED8;
    }
    do { type = &g_ShipTypes[ship->hull->info->typeIndex]; } while (0);
    do { mask = type->mask; } while (0);
    goto rest;
def:
    mask = -1;
rest:
    lo = &D_8005BDA8[slot];
    Weapon_ClearSlots(slot);
    if ((u32)(D_8005BCF8[0] - 0xD9) < 0x1E) {
        mask |= D_8005BCF8[slot + 35];
    }
    Weapon_BuildPrimaryList(type, pl, mask, lo);
    do { Weapon_BuildSecondaryList(type, sl, mask, lo); } while (0);
    if (type != 0) {
        Weapon_ApplyFireRates(slot);
        do { Weapon_ComputeGroupMaskFlags(1, type->groupMask); } while (0);
        if (D_8011AC18 != 0) {
            n = 1;
            lo->secondary = n;
            n = 2;
            lo->primary = 0;
        } else {
            if (D_8011AC1C != 0) {
                n = 1;
                lo->primary = n;
                n = 2;
            } else {
                n = 2;
                lo->primary = n;
                n = 1;
            }
            lo->secondary = 0;
        }
        lo->count = n;
        if (slot == 0) {
            Ship_GetHardpointPos(g_PlayerShips, lo->primary, lo->hardpoint);
        } else if (slot == 1) {
            Ship_GetHardpointPos(D_80115ED8, lo->primary, lo->hardpoint);
        }
        lo->hardpoint[0] = 0;
        lo->hardpoint[1] += D_80115EF8.vy;
        lo->hardpoint[2] += D_80115EF8.vz;
    }
}
