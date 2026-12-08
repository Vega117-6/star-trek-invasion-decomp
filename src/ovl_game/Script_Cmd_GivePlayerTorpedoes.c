#include "common.h"
/** Script_Cmd_GivePlayerTorpedoes @ 0x800A3658 (GAME.OVL) [confirmed]
 * Cmd 71, 1 arg: 0x80058e02=a0 (ammo of the TORPEDO slot 0x40000000, read by Weapon_BuildSecondaryList line
 * 236), rebuilds the player's slots and loads Trk_LoadByIndex(0xd6). 1 use (MISS10B, 5).
 */

extern s16 Trk_LoadByIndex(s32, s32);
extern s32 Weapon_BuildSecondaryList(s32, void *, s32, s32 *);
extern s16 D_80058E02;
extern s32 D_8005BDA8;
extern struct { s16 pad; s16 index; } D_8005BE32;
extern void **g_PlayerShips;
extern s16 D_8011A196;
extern s32 D_8011AC28;
extern s32 g_ShipTypes;
s32 Script_Cmd_GivePlayerTorpedoes(s32 arg0, s32 *arg1) {
    s32 index;
    void *list;
    arg0 = *arg1;
    index = D_8005BE32.index;
    list = index * 0x2C + (u8 *)&D_8011AC28;
    D_80058E02 = arg0;
    Weapon_BuildSecondaryList(g_ShipTypes + (*(u8 *)(*(u8 **)((u8 *)*g_PlayerShips + 0x50) + 0x1A) * 0x44), list, 0x40000000, &D_8005BDA8);
    D_8011A196 = Trk_LoadByIndex(0xD6, 1);
    return 1;
}
