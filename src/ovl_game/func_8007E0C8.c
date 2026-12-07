/** Player_DrainWeaponEnergy @ 0x8007E0C8 (GAME.OVL) [confirmed]
 * Subtracts param_2 from state+0x128 (weapon energy, 0xff00=100%, minimum 0) and queues Voice_Queue 0x1b6 when
 * crossing below 35% or 0x236 below 10% (with 2 players table 80115f08); called by Player_UpdateWeapons and
 * Cloak_Update.
 */
#include "common.h"

void Voice_Queue(s16, s32, void *, u32);

extern s16 D_80058DCA;
extern s16 D_80115F08[];

void Player_DrainWeaponEnergy(u8 *arg0, s32 arg1) {
    s32 magic;
    s32 energy;
    s32 newEnergy;
    s32 percent;
    s32 percentNow;
    s32 sound;

    magic = 0x80808081;
    energy = *(s32 *)(arg0 + 0x128);
    newEnergy = energy - arg1;
    *(s32 *)(arg0 + 0x128) = newEnergy;
    percent = (energy * 100) / 65280;
    if (newEnergy < 0) {
        *(s32 *)(arg0 + 0x128) = 0;
    }
    percentNow = (*(s32 *)(arg0 + 0x128) * 100) / 65280;
    if (D_80058DCA == 1) {
        if (percent >= 0x23) {
            sound = 0x1B6;
            if ((u32)(percentNow - 0xB) < 0x18) {
                goto play;
            }
        }
    }
    if (percent < 0xA) {
        return;
    }
    if (percentNow >= 0xA) {
        return;
    }
    sound = 0x236;
    if (D_80058DCA == 2) {
        sound = D_80115F08[*(s16 *)(arg0 + 0xB6)];
    }
play:
    Voice_Queue(sound, percent, arg0, magic);
}
