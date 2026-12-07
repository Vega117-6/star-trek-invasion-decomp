/** Hud_UpdateIncomingWarning @ 0x8006DF10 (GAME.OVL) [confirmed]
 * For each player reads distance 0x8011a178[i] in 1..99999, sets 0x8011e62c[i] and queues voice
 * Voice_Queue(0x8f6) once (state flag +0x1B4); keeps the Snd_Play(0xf,0xf) loop in 0x80059024; caller Game_Main
 */
#include "common.h"

typedef struct WarnSlot {
    s16 warned;
    u8 pad2[0x1C0 - 2];
} WarnSlot;

extern s16 D_8011C36C;
extern s16 D_80058DCA;
extern s16 D_80058DCE[];
extern WarnSlot D_8005BF5C[];
extern u8 D_8011E62C[];
extern s32 D_8011A178[];
extern s32 D_80059024;
extern s32 D_80059020[];

void Voice_Queue(s32 id, s32 *src, s16 *ctx, s32 idx);
s32 Snd_Play(s32 a, s32 b);
void Snd_Stop(s32 h);

void Hud_UpdateIncomingWarning(void) {
    s32 count;
    s32 i;
    s32 any;

    if (D_8011C36C != 0) {
        count = 1;
    } else {
        count = D_80058DCA;
    }
    any = 0;
    for (i = 0; i < count; i++) {
        D_8011E62C[i] = 0;
        if ((u32)(D_8011A178[i] - 1) <= 0x1869E) {
            D_8011E62C[i] = 1;
            any = 1;
            if (D_8005BF5C[i].warned == 0 && D_80058DCE[0] == 0 && D_80058DCE[0x23] == 0 &&
                (D_80058DCE[-2] != 2 || D_80058DCE[0x24] == 0)) {
                Voice_Queue(0x8F6, &D_8011A178[i], D_80058DCE, i);
                D_8005BF5C[i].warned = 1;
                break;
            }
        }
    }
    if (D_80058DCE[0] != 0 || D_8011C36C != 0) {
        any = 0;
        if (D_80059024 != 0) {
            Snd_Stop(D_80059024);
            D_80059024 = 0;
        }
    }
    if (any != 0) {
        if (D_80059020[1] == 0) {
            D_80059020[1] = Snd_Play(0xF, 0xF);
        }
    } else if (D_80059020[1] != 0) {
        Snd_Stop(D_80059020[1]);
        D_80059020[1] = 0;
    }
}
