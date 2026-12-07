/** Versus_ResetPlayerShip @ 0x800C99A4 (GAME.OVL) [confirmed]
 * Read: restores hull/shields from the class descriptor (+0xC/+0xE), Player_OnShipDestroyed callback, zeroes the
 * player's statistics (0x8005BE04.. etc.); called by Versus_StartNextRound.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern void *D_8011C2FC;
extern s32 D_8005BDA8;
extern s32 Callback_Nop;
extern s32 Player_OnShipDestroyed;
void Player_CancelManeuvers(s32, s16);
void Weapon_ClearSlots(s32);
void Weapon_SetupLoadout(s32);

void Versus_ResetPlayerShip(void *arg0, s32 arg1) {
    s32 temp_a1;
    u8 *temp_v1;
    u8 *temp_v0;
    void *temp_v0_2;

    temp_v1 = (u8 *)D_8011C2FC + (FIELD(FIELD(FIELD(arg0, void *, 0), void *, 0x50), u8, 0x1A) * 0x44);
    FIELD(arg0, s32, 0x3C) = FIELD(temp_v1, s16, 0xE);
    temp_a1 = FIELD(temp_v1, s16, 0xC);
    FIELD(arg0, s32, 0x48) = (s32) &Callback_Nop;
    FIELD(arg0, s32, 0x50) = (s32) &Player_OnShipDestroyed;
    FIELD(arg0, s32, 0xFC) |= 0x10000;
    temp_v0 = (u8 *)&D_8005BDA8 + arg1 * 0x1C0;
    FIELD(arg0, s32, 0x38) = temp_a1;
    FIELD(temp_v0, s32, 0x120) = 0xFF00;
    FIELD(temp_v0, s32, 0x128) = 0xFF00;
    FIELD(temp_v0, s32, 0x124) = 0xFF00;
    FIELD(temp_v0, s32, 0x130) = 0;
    FIELD(temp_v0, s32, 0x154) = 0;
    FIELD(temp_v0, s32, 0x158) = 0;
    FIELD(temp_v0, s16, 0x9A) = 0;
    FIELD(temp_v0, s16, 0x78) = 0;
    FIELD(temp_v0, s16, 0x6E) = 0;
    FIELD(temp_v0, s16, 0x60) = 0;
    FIELD(temp_v0, s16, 0x5C) = 0;
    FIELD(temp_v0, s16, 0x58) = 0;
    temp_v0_2 = FIELD(arg0, void *, 0);
    FIELD(temp_v0_2, s32, 0x3C) = 0;
    FIELD(temp_v0_2, s32, 0x38) = 0;
    FIELD(temp_v0_2, s32, 0x34) = 0;
    Player_CancelManeuvers(arg1, temp_a1);
    Weapon_ClearSlots(arg1);
    Weapon_SetupLoadout(arg1);
}
