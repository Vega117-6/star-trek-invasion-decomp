#include "common.h"
/** Gfx_UpdateAmbientColorFade @ 0x8006FADC (GAME.OVL) [confirmed]
 * Adds the 8.8 steps of 0x80058cd0/d4/d8 to the accumulators 0x80058cc4/c8/cc and the carry to 0x8005c484/86/88,
 * then SetBackColor (GTE ambient color); decrements 0x80058df6; caller Game_Main
 */

extern void SetBackColor(s16, s16, s16, s32);
extern s32 D_80058CC4[];
extern s32 D_80058CC8;
extern s32 D_80058CCC;
extern s32 D_80058CD0;
extern s32 D_80058CD4;
extern s32 D_80058CD8;
extern u16 D_80058DF6;
extern u16 D_8005C484[];
extern u16 D_8005C486[];
extern u16 D_8005C488[];

void Gfx_UpdateAmbientColorFade(void) {
    s32 var_a3;
    s32 temp_v0;
    s32 temp_a1;
    s32 temp_v0_2;
    s32 temp_a1_2;
    s32 temp_v0_3;
    s32 temp_a1_3;

    var_a3 = 0;
    temp_v0 = D_80058CC4[0] + D_80058CD0;
    temp_a1 = temp_v0 >> 8;
    D_80058CC4[0] = temp_v0;
    if (temp_a1 != 0) {
        var_a3 = 1;
        D_80058CC4[0] = temp_v0 & 0xFF;
        D_8005C484[0] += temp_a1;
    }
    temp_v0_2 = D_80058CC8 + D_80058CD4;
    temp_a1_2 = temp_v0_2 >> 8;
    D_80058CC8 = temp_v0_2;
    if (temp_a1_2 != 0) {
        var_a3 = 1;
        D_80058CC8 = temp_v0_2 & 0xFF;
        D_8005C486[0] += temp_a1_2;
    }
    temp_v0_3 = D_80058CCC + D_80058CD8;
    temp_a1_3 = temp_v0_3 >> 8;
    D_80058CCC = temp_v0_3;
    if (temp_a1_3 != 0) {
        var_a3 = 1;
        D_80058CCC = temp_v0_3 & 0xFF;
        D_8005C488[0] += temp_a1_3;
    }
    if (var_a3 != 0) {
        SetBackColor((s16)D_8005C484[0], (s16)D_8005C486[0], (s16)D_8005C488[0], var_a3);
    }
    D_80058DF6 -= 1;
}
