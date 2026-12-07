/** Music_Play @ 0x80034250 (SLUS_009.24) [confirmed]
 * Read: param 0 = Xa_FadeOut(1); otherwise track from table 0x8004F638[(n-1)] (index 1..8) played with Xa_Play
 * in a loop; cancels the CD if needed.
 */
#include "common.h"

void Cd_Cancel(s32);
void Xa_FadeOut(s32);
s32 Xa_Play(s32, u16, s32, s32, s32);

extern s32 D_8004F638[];
extern s32 D_80056C90;
extern s32 D_80058CA8;
extern u16 D_8005BD1C;
extern s16 D_80066620;
extern s32 g_FrameCounter;

s32 Music_Play(s32 arg0) {
    s32 index;
    s32 value;

    index = arg0;
    if (index == 0) {
        Xa_FadeOut(1);
        D_80058CA8 = 0;
        return 1;
    }
    index -= 1;
    if (g_FrameCounter > 0) {
        if (D_80058CA8 != 0) {
            if (D_80056C90 != 0 || D_80066620 != 0) {
                Cd_Cancel(D_80058CA8);
            } else {
                Xa_FadeOut(1);
            }
        }
        value = Xa_Play(D_8004F638[index], D_8005BD1C, 1, 0, 1);
    } else {
        value = D_8004F638[index];
    }
    D_80058CA8 = value;
    return 1;
}
