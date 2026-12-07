/** Databank_Update @ 0x8008FC7C (FRONTEND.OVL) [confirmed]
 * Fade between entries (0x800AAAD4 state, 0x800AAAA0 level); left/right jumps to unlocked entries with sound
 * 0xD5, reloads the model and calls Databank_DrawEntry
 */
#include "common.h"

extern s32 D_800AAAD4;
extern s32 D_800AAAA0;
extern s32 D_80056BC0;
extern s32 D_800AF648;
extern s32 D_80099748;
typedef struct DbEntry {
    s32 model;
    u8 pad4[8];
    s16 name;
    s16 desc;
    u8 pad10[0x12];
    s8 avail;
    u8 pad23;
} DbEntry;
extern DbEntry D_80098914[];
extern s32 D_800AFB24;
extern s32 D_800AF674;
extern s32 D_800AFAF8;
extern s32 D_800AFAD0;
extern s32 D_800AFA98;
extern s32 D_800AFA80;
extern s32 D_800AFB20;
extern s32 D_800AAB04;
extern s32 D_80093DA4;
extern s32 D_800AB2F4;
extern s32 D_800AB2FC;
extern s32 D_80098734;
extern s32 D_80098460[];
extern char D_800AF698[];
extern char D_80075CD8[];
extern char D_80075CE8[];

void Databank_LoadEntryModel(s32 a);
void Databank_SetFade(s32 a);
void Snd_Play(s32 a, s32 b);
void Databank_SetEntryNumberText(void);
void Databank_UpdateAutoRotation(void);
void Databank_DrawEntry(s32 pad);
s32 sprintf(char *buf, char *fmt, ...);

void Databank_Update(s32 pad)
{
    s32 state;
    s32 fade;
    s32 idx;

    switch (D_800AAAD4) {
    case 0:
        D_800AAAA0 += 0x10;
        if (D_800AAAA0 >= 0xFF) {
            D_800AAAA0 = 0xFF;
            D_800AAAD4 = 1;
        }
        break;
    case 1:
        break;
    case 2:
        D_800AAAA0 -= 0x10;
        if (D_800AAAA0 < -0x2F) {
            D_800AAAA0 = 0;
            if (!(D_80056BC0 & 0xA0)) {
                {
                    s32 k = D_800AF648;
                    D_800AAAD4 = 0;
                    D_80099748 = k;
                    Databank_LoadEntryModel(D_80098914[k].model);
                }
            }
        }
        break;
    }

    fade = D_800AAAA0;
    if (fade < 0)
        fade = idx = 0;
    Databank_SetFade(fade);

    if (D_800AFB24 != 0) {
        D_800AFB24--;
    }
    if (D_800AF674 != 0) {
        D_800AF674--;
    }

    if ((pad & 0x80) || ((D_80056BC0 & 0x80) && D_800AFB24 == 0)) {
        if (D_800AFAF8 >= 2 && D_800AFAD0 == 0) {
            if ((pad & 0x80) || D_800AFA98 != 0) {
                do {
                    D_800AF648--;
                    if (D_800AF648 < 0) {
                        D_800AF648 = D_800AFA80 - 1;
                    }
                } while (D_80098914[D_800AF648].avail == 0);
            }
            D_800AAAD4 = 2;
            Snd_Play(0xD5, 0xF);
            if (pad & 0x80) {
                D_800AFB24 = 0x19;
            } else {
                D_800AFB24 = 0xC;
                goto tail;
            }
        }
    } else if ((pad & 0x20) || ((D_80056BC0 & 0x20) && D_800AF674 == 0)) {
        if (D_800AFAF8 >= 2 && D_800AFAD0 == 0) {
            if ((pad & 0x20) || D_800AFA98 != 0) {
                do {
                    D_800AF648++;
                    if (D_800AF648 >= D_800AFA80) {
                        D_800AF648 = 0;
                    }
                } while (D_80098914[D_800AF648].avail == 0);
            }
            D_800AAAD4 = 2;
            Snd_Play(0xD5, 0xF);
            if (pad & 0x20) {
                D_800AF674 = 0x19;
            } else {
                D_800AF674 = 0xC;
tail:
                Databank_SetEntryNumberText();
                D_800AFA98 = 1;
            }
        }
    }

    state = D_800AAAD4;
    if (state == 1) {
        if ((pad & 0x4000) && D_800AFAD0 == 0) {
            Snd_Play(0xD5, 0xF);
            D_800AFAD0 = state;
            D_800AFB20 = 0x1000;
        } else if ((pad & 0x5000) && D_800AFAD0 != 0) {
            Snd_Play(0xD5, 0xF);
            D_800AFAD0 = 0;
            Databank_UpdateAutoRotation();
            idx = D_80099748;
            if (D_80098914[idx].desc != -1) {
                sprintf(D_800AF698, D_80075CD8, idx + 1,
                        D_80098460[D_80098914[idx].name],
                        D_80098734,
                        D_80098460[D_80098914[idx].desc]);
            } else {
                sprintf(D_800AF698, D_80075CE8, idx + 1,
                        D_80098460[D_80098914[idx].name]);
            }
            D_800AAB04 = 0x10000;
            D_800AB2F4 = (s32)D_800AF698;
            D_80093DA4 = 0x10000;
            D_800AB2FC = 0;
            D_800AAAD4 = 0;
            D_800AAAA0 = 0;
            D_800AFB24 = 0x19;
            D_800AF674 = 0x19;
        }
    }

    if (D_800AAAA0 != 0) {
        Databank_DrawEntry(pad);
    }
}
