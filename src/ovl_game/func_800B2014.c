#include "common.h"
/** Weapon_FireTractorBeam @ 0x800B2014 (GAME.OVL) [confirmed]
 * Fire handler assigned to slot 'TRACTOR BEAM' by Weapon_BuildSecondaryList.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

typedef struct TractorPos {
    s32 w0;
    s32 w1;
} __attribute__((packed)) TractorPos;

s32 Tractor_Start(s32, TractorPos *, s32);
extern s16 D_80058DCC;
extern TractorPos D_8006C96C;
extern u8 D_8011E1D0[];
extern s16 D_8011E230;
extern s32 func_800E0D34;
extern void *D_80058C98;

void Weapon_FireTractorBeam(void *arg0) {
    TractorPos sp10;
    s32 temp_a2;
    u8 *temp_a0;
    void *temp_v0;
    TractorPos *temp_a1;

    sp10 = D_8006C96C;
    if (FIELD(arg0, s32, 0xFC) & 0x60000) {
        temp_a1 = &sp10;
        temp_a2 = D_80058DCC * 0xC8;
        temp_a0 = D_8011E1D0 + temp_a2;
        if (FIELD(temp_a0, s16, 0x5C) != 0) {
            if (FIELD(temp_a0, s16, 0x60) == 2) {
                *(s16 *)((u8 *)&D_8011E230 + temp_a2) = 0;
                return;
            }
            temp_v0 = FIELD(temp_a0, void *, 0);
            if ((temp_v0 != NULL) && (FIELD(temp_v0, s32, 0x40) != (s32) &func_800E0D34)) {
                goto block_6;
            }
        } else {
block_6:
            Tractor_Start(FIELD(D_80058C98, s32, 4), temp_a1, temp_a2);
        }
    }
}
