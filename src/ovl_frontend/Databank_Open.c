#include "common.h"
/** Databank_Open @ 0x8008F8FC (FRONTEND.OVL) [confirmed]
 * Scans entry table 0x80098910 (stride 0x24, end -1), marking as unlocked (+0x26) those whose masks in
 * 0x8005BD74/78/7C/0x8005C364 are satisfied or that have cheats; counts in 0x800AFAF8 and loads current entry
 * 0x80099748
 */

typedef struct Row { s32 v; u8 pad[32]; } Row;
typedef struct RowB { s8 v; u8 pad[35]; } RowB;
extern Row D_80098914[], D_80098924[], D_80098928[], D_8009892C[], D_80098930[];
extern RowB D_80098936[];
extern s32 D_8009890C;
extern s32 D_80099748;
extern s32 D_8005BD74[];
extern s32 D_8005C364[];
extern s32 D_800AAAA0;
extern s32 D_800AAAD4;
extern s32 D_800AF648;
extern s32 D_800AF670;
extern s32 D_800AF674;
extern s32 D_800AFA80;
extern s32 D_800AFAC0;
extern s32 D_800AFAC4;
extern s32 D_800AFAC8;
extern s32 D_800AFAF8;
extern s32 D_800AFB24;

void Model_ResetAll(void);
void Vram_SetClutArea(s32, s32, s32);
void Databank_LoadEntryModel(s32);
void Databank_SetFade(s32);

void Databank_Open(void) {
    D_800AFA80 = 0;
    D_800AFAF8 = 0;
    if (D_80098914[0].v != -1) {
        do {
            if (*(s16 *)&D_8005BD74[6] != 0 || D_80098924[D_800AFA80].v == -1 || (D_80098924[D_800AFA80].v & D_8005BD74[0])
                || D_80098928[D_800AFA80].v == -1 || (D_80098928[D_800AFA80].v & D_8005BD74[1]) || (D_8009892C[D_800AFA80].v & D_8005BD74[2])
                || (D_80098930[D_800AFA80].v & D_8005C364[0])) {
                D_80098936[D_800AFA80].v = 1;
                D_800AFAF8 += 1;
            } else {
                D_80098936[D_800AFA80].v = 0;
            }
            D_800AFA80 += 1;
        } while (D_80098914[D_800AFA80].v != -1);
    }
    Model_ResetAll();
    Vram_SetClutArea(0x230, 0x46, 0xB9);
    D_800AFAC0 = 0xA;
    D_800AFAC4 = 0xBE;
    D_800AF670 = 0;
    D_8009890C = 1;
    D_800AFAC8 = 1;
    if (D_80098936[D_80099748].v == 0) {
        D_80099748 = 0;
        if (D_80098936[0].v == 0) {
            do {
                D_80099748 += 1;
                if (D_800AFA80 - 1 < D_80099748) {
                    D_80099748 = 0;
                }
            } while (D_80098936[D_80099748].v == 0);
        }
    }
    D_800AAAA0 = 0;
    D_800AAAD4 = 0;
    D_800AF648 = D_80099748;
    Databank_LoadEntryModel(D_80098914[D_80099748].v);
    Databank_SetFade(0x100);
    D_800AFB24 = 0x19;
    D_800AF674 = 0x19;
}
