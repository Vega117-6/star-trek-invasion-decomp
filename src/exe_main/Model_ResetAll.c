#include "common.h"
/** Model_ResetAll @ 0x8002A6D8 (SLUS_009.24) [confirmed]
 * Sets 0x800569E8=1, zeroes 0x9B 8-byte entries of the global mesh table 0x8005C4D8 (pointer=0, short +4=1,
 * short +6=0) and calls Model_ResetSlots. It is the pair of Model_FreeAll and concerns models, not the TRK
 * format. Called from Game_Main, MissionSelect_Open, Databank_Open, DualVessel_Open. Runs after Trk_ResetTables.
 */

s32 D_800569E8;
extern s32 D_8005C4D8;
extern s16 D_8005C4DC;
extern s16 D_8005C4DE;
void Model_ResetSlots(s32 arg0);

void Model_ResetAll(void) {
    s32 i;
    s32 one;

    D_800569E8 = 1;
    one = 1;
    i = 0;
    do {
        *(s32 *)((u8 *)&D_8005C4D8 + i) = 0;
        *(s16 *)((u8 *)&D_8005C4DC + i) = one;
        *(s16 *)((u8 *)&D_8005C4DE + i) = 0;
        i += 8;
    } while (i < 0x4D8);
    Model_ResetSlots(one);
}
