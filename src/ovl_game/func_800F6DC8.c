/** Pickup_ApplyCloak @ 0x800F6DC8 (GAME.OVL) [confirmed]
 * Effect (entry+0xC) of entry 2 of table 80119568 (TRK 169, message 80 PICKUP: CLOAK): Weapon_BuildSecondaryList
 * with mask 0x8000000 (bit 27 CLOAKING DEVICE, or ammo if already owned) and Ship_ScanHardpointsForWeapon.
 */
#include "common.h"

extern s32 Weapon_BuildSecondaryList(s32, void *, s32, void *);
extern s32 Ship_ScanHardpointsNoOp(void **, s32, s32);
typedef struct { u8 data[0x2C]; } CloakEntry;
typedef struct { CloakEntry entries[15]; } CloakRow;
extern CloakRow D_8011AC28[];
extern s32 g_ShipTypes;

void Pickup_ApplyCloak(void **arg0, void *arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_a1;
    s32 temp_v0;
    s32 flag;
    s16 w;

    flag = 0x08000000;
    temp_v0 = arg2 * 0x294;
    w = *(s16 *)((u8 *)arg1 + 0x8C);
    temp_a1 = (s32)&D_8011AC28[arg2].entries[w];
    temp_s0 = g_ShipTypes + (*(u8 *)(*(u8 **)((u8 *)*arg0 + 0x50) + 0x1A) * 0x44);
    Weapon_BuildSecondaryList(temp_s0, (void *)temp_a1, flag, arg1);
    Ship_ScanHardpointsNoOp(arg0, temp_s0, flag);
}
