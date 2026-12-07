/** Cheat_CheckCodeInput @ 0x8008D388 (FRONTEND.OVL) [confirmed]
 * Recognizes the 9-button sequence 0x80074C64, then L1+R1 and L2+R2: enables the cheats (0x8005BD8C=1) and
 * unlocks all missions (0x8005BD68=0x3FFFFFFF), sound 0xBA
 */
#include "common.h"

typedef struct CodeSeq {
    u32 buttons[9];
} CodeSeq;

extern CodeSeq D_80074C64;
extern s32 D_800AF638[];
extern s32 D_800AF63C[];
extern s32 D_800AF640;
extern s32 D_800AF644;
extern s32 D_800569BC;
extern u32 D_80056BA4;
extern s32 D_80056AA4;
extern s16 D_8005BD8C;
extern s32 D_8005BD68;

extern void Fx_AddScreenFlash(s32 r, s32 g, s32 b);
extern void Snd_Play(s32 id, s32 volume);
extern void Cheat_ResetInput(void);

void Cheat_CheckCodeInput(u32 pad) {
    CodeSeq codes = D_80074C64;
    s32 state;
    s32 dispatch;
    s32 idx;
    u32 rest;

    state = D_800AF638[0];
    if (state != 0) {
        if (D_800569BC - D_800AF644 < 4) {
            return;
        }
        D_800AF644 = D_800569BC;
    }
    do {
        dispatch = state;
    } while (0);
    switch (dispatch) {
    case 0:
        idx = D_800AF640;
        if (D_80056BA4 & codes.buttons[idx]) {
            D_800AF640 = idx + 1;
            if (D_800AF640 < 9) {
                return;
            }
            D_800AF638[0] = 1;
            D_800AF63C[0] = 0;
            return;
        }
        if (D_80056BA4 == 0) {
            return;
        }
        Cheat_ResetInput();
        return;
    case 1:
        rest = pad & ~0x400;
        rest &= ~0x800;
        if ((pad & 0xC00) == 0xC00) {
            D_800AF638[0] = 2;
            D_800AF63C[0] = 0;
            return;
        }
        break;
    case 2:
        rest = pad & ~0x100;
        rest &= ~0x200;
        if ((pad & 0x300) == 0x300) {
            if (D_80056AA4 == 0) {
                D_8005BD8C = 1;
                D_8005BD68 = 0x3FFFFFFF;
            }
            Fx_AddScreenFlash(0xFF, 0xFF, 0xFF);
            Snd_Play(0xBA, 0xF);
            return;
        }
        break;
    default:
        return;
    }
    if (rest != 0 && D_800AF63C[0] >= 4) {
        Cheat_ResetInput();
        return;
    }
    D_800AF63C[0]++;
    if (D_800AF63C[0] >= 0xF) {
        Cheat_ResetInput();
    }
}
