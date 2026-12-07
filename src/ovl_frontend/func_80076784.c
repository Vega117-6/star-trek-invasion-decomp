/** Debrief_LoadMedalModel @ 0x80076784 (FRONTEND.OVL) [confirmed]
 * Read: if bit (mission-0xD9) is set in 0x8005BD7C, for missions 0xDE/0xE2/0xE7/0xEF/0xF5 picks model
 * 0xC1/0xC2/0xC4/0xC3/0xC0, Cd_Pause, Trk_LoadByIndex, Cd_Resume; debriefing medal.
 */
#include "common.h"

extern s32 D_8005BCF4;
extern s32 D_8005BD68;
extern s32 D_8005BD7C;
extern s32 D_800AAA8C;
extern s32 D_800AFA88;
extern void *D_80056B68;

void Cd_Pause();
void Cd_Resume(void);
s32 Trk_LoadByIndex(s32 index, s32 mode);

void Debrief_LoadMedalModel(void) {
    s32 id;
    s32 medal;
    void *saved;
    u32 bit;
    s32 mask;

    id = D_8005BCF4;
    D_800AAA8C = 0;
    bit = id - 0xD9;
    medal = 0;
    mask = 1 << bit;
    if (D_8005BD7C & mask) {
        if (bit < 0x20U) {
            if (id == 0xDE) {
                medal = 0xC1;
            } else if (id == 0xE2) {
                medal = 0xC2;
            } else if (id == 0xE7) {
                medal = 0xC4;
            } else if (id == 0xEF) {
                medal = 0xC3;
            } else if (id == 0xF5) {
                medal = 0xC0;
            }
        }
    }
    if (medal != 0) {
        Cd_Pause();
        saved = D_80056B68;
        D_80056B68 = &D_800AFA88;
        D_800AAA8C = Trk_LoadByIndex(medal, 0);
        D_80056B68 = saved;
        Cd_Resume();
    }
    if ((D_8005BD7C & 0x10404220) == 0x10404220) {
        D_8005BD68 |= 0x02000000;
    }
}
