/** Weapon_StopFiring @ 0x8007A048 (GAME.OVL) [confirmed]
 * Read: WeaponCharge_Stop on the ship, clears +0x104 bit 0x20 (plasma burst state) unless the selected weapon is
 * 0xC, zeroes counters 8011A130/32, copies 8005BED0 to 8005BED4, Snd_Stop of loop 8005BF48.
 */
#include "common.h"

typedef struct Gun { u8 pad[0x104]; s32 flags; } Gun;
extern s32 D_800569BC;
extern u8 D_8005BDA8[];
extern s16 D_8005BE32;
extern Gun *D_80115ED4;
extern Gun *D_80115ED8;
extern u8 D_8011A5E8[];
extern u8 D_8011A130[];
extern u8 D_8011A132[];

void WeaponCharge_Stop(Gun *);
void Snd_Stop(s32);

void Weapon_StopFiring(s32 arg0) {
    u8 *ship;
    Gun *gun;
    s32 slot;
    s32 off;
    s32 snd;
    s32 stride;

    stride = arg0 * 7 << 6;
    ship = D_8005BDA8 + stride;
    if (D_800569BC != 0) {
        if (arg0 == 0) {
            WeaponCharge_Stop(D_80115ED4);
            if (*(s32 *)(D_8011A5E8 + (D_8005BE32 << 5)) != 0xC) {
                D_80115ED4->flags &= ~0x20;
            }
        } else {
            WeaponCharge_Stop(D_80115ED8);
            slot = (arg0 * 0xF) + *(s16 *)((u8 *)&D_8005BE32 + stride);
            if (*(s32 *)(D_8011A5E8 + (slot << 5)) != 0xC) {
                D_80115ED8->flags &= ~0x20;
            }
        }
        off = ((((arg0 * 2 + arg0) * 4) - arg0) * 4);
        *(s16 *)(D_8011A130 + off) = 0;
        *(s16 *)(D_8011A132 + off) = 0;
        snd = *(s32 *)(ship + 0x1A0);
        *(s32 *)(ship + 0x12C) = *(s32 *)(ship + 0x128);
        if (snd != 0) {
            Snd_Stop(snd);
            *(s32 *)(ship + 0x1A0) = 0;
        }
    }
}
