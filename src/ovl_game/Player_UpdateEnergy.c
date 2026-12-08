#include "common.h"
/** Player_UpdateEnergy @ 0x80077958 (GAME.OVL) [confirmed]
 * Three reserves (+0x120 reserve, +0x124 maneuver, +0x128 weapons, 0xff00=100%): recharges maneuver if
 * 8005bd58!=2 (+0x15e, reserve -0x57) and weapons if !=1 (+0x15e, reserve -0x15e); voices 0x2f6 at zero reserve
 * and 0x7ee; in cutscene (8011daf6) +0x30 to maneuver. These are not shields.
 */

typedef struct PlayerEnergy {
    u8 pad0[0x11C];
    s32 locked;
    s32 energy;
    s32 chargeA;
    s32 chargeB;
    u8 pad12C[0x1B6 - 0x12C];
    s16 warned;
    u8 pad1B8[0x1C0 - 0x1B8];
} PlayerEnergy;

extern s16 D_80058DCC;
extern s16 D_80058DCA;
extern s16 D_8011DAF6;
extern s16 D_8005BD58;
extern PlayerEnergy D_8005BDA8[];
extern u8 D_80115EE0;
extern u8 D_80115EE1;
extern s32 D_800569BC;

extern void Voice_Queue(s32 id);

void Player_UpdateEnergy(void) {
    PlayerEnergy *player;
    s32 energy;
    s32 drained;

    player = &D_8005BDA8[D_80058DCC];
    energy = player->energy;
    drained = 0;
    if (D_8011DAF6 != 0) {
        if (player->locked == 0) {
            if (player->chargeA <= 0xFEFF) {
                player->chargeA += 0x30;
                if (player->chargeA > 0xFEFF) {
                    player->chargeA = 0xFF00;
                }
            }
            D_80115EE0 = 1;
        }
        return;
    }
    if (D_8005BD58 != 2 && player->locked == 0) {
        if (player->chargeA <= 0xFEFF) {
          if (energy != 0) {
            player->chargeA += 0x15E;
            drained = 1;
            if (player->chargeA > 0xFEFF) {
                player->chargeA = 0xFF00;
            }
            player->energy -= 0x57;
            if (player->energy <= 0) {
                player->energy = 0;
            }
            D_80115EE0 = 1;
          }
        }
    }
    if (D_8005BD58 != 1) {
        if (player->chargeB <= 0xFEFF) {
          if (player->energy != 0) {
            player->chargeB += 0x15E;
            drained = 1;
            if (player->chargeB > 0xFEFF) {
                player->chargeB = 0xFF00;
            }
            player->energy -= 0x15E;
            if (player->energy <= 0) {
                player->energy = 0;
            }
            D_80115EE1 = 1;
          }
        }
    }
    if (D_80058DCA == 1) {
        if (energy != 0) {
            if (player->energy == 0) {
                Voice_Queue(0x2F6);
            }
            if (drained != 0 && player->warned == 0 && D_800569BC >= 0x12D && player->energy * 100 / 0xFF00 >= 10) {
                Voice_Queue(0x7EE);
                player->warned = 1;
            }
        }
    }
}
