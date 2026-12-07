#include "common.h"

s32 Borg_InitBeamPhase(void);
s32 Borg_InitWavePhase(void);
s32 Borg_InitSpinPhase(void);
s32 Borg_UpdateBeamPhase(s32 *);
s32 Borg_UpdateWavePhase(s32 *);
s32 Borg_UpdateSpinPhase(s32 *);
void Borg_UpdateRingPods(void);
extern s32 D_80117FC8;
extern u16 D_801206B8;
extern s16 D_801206BA;
extern s32 D_801206BC[];

void func_80107BBC(void) {
    s32 any;
    s32 i;
    s16 ph;

    if (!(D_80117FC8 & 1)) {
        Borg_UpdateRingPods();
        return;
    }
    D_801206BC[0] -= 1;
    switch (D_801206BA) {
    case 0:
        if ((any = Borg_UpdateBeamPhase(D_801206BC)) != 0) {
            D_801206BA = 1;
            D_801206B8 = 2;
        }
        break;
    case 1:
        any = 0;
        i = 0;
        for (; i < 6; i++) {
            if (D_801206BC[i - 0x91C / 4] != 0) {
                any = 1;
            }
        }
        if (any != 0) {
            ph = D_801206B8;
            D_801206BA = ph;
            if (ph == 0) {
                Borg_InitBeamPhase();
            } else if (ph == 2) {
                Borg_InitWavePhase();
            } else if (ph == 3) {
                Borg_InitSpinPhase();
            }
        }
        break;
    case 2:
        if ((any = Borg_UpdateWavePhase(D_801206BC)) != 0) {
            D_801206BA = 1;
            D_801206B8 = 3;
        }
        break;
    case 3:
        if ((any = Borg_UpdateSpinPhase(D_801206BC)) != 0) {
            D_801206BA = 1;
            D_801206B8 = 0;
        }
        break;
    }
}
