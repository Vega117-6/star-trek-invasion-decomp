/** Mission_ApplyDifficulty @ 0x8006E3D4 (GAME.OVL) [confirmed]
 * Called by Mission_LoadModels. Reads 8005bd5a: 1=nothing; 0=easy, scales +0xc,+0xe,+0x3c of hostile types (flag
 * +0x20&8) to 40% (75% for the CARDFR model, min 1); 2=hard, scales to 100..202% per mission/model (e.g.
 * 0xf2+TYCOCK 187%), default hostiles 200%, others 150%.
 */
#include "common.h"

typedef struct DiffEntry {
    char *name;
    u8 pad04[4];
    s16 f08;
    u8 pad0A[2];
    s16 f0C;
    s16 f0E;
    u8 pad10[0x10];
    u8 flags;
    u8 pad21[0x1B];
    s16 f3C;
    u8 pad3E[6];
} DiffEntry;

extern s16 D_8005BD5A[];
extern s32 D_8005BCF8;
extern u16 D_8011C2F8;
extern DiffEntry *D_8011C2FC;
extern char D_8006C268[];
extern char D_8006C270[];
extern char D_8006C278[];
extern char D_8006C280[];
extern char D_8006C288[];
extern char D_8006C290[];
extern char D_8006C298[];

s32 strcmp(char *a, char *b);

void Mission_ApplyDifficulty(void) {
    s16 i;
    s32 pct, scale;
    s32 lvl;
    s32 v, w;
    DiffEntry *e;
    s32 *p;

    switch (D_8005BD5A[0]) {
    case 0:
        for (i = 0; i < D_8011C2F8; i++) {
            e = &D_8011C2FC[i];
            if ((e->flags & 8) || (e->f08 < 0 && !(e->flags & 0x20))) {
                if (strcmp(e->name, D_8006C268) == 0) {
                    pct = 75;
                } else {
                    pct = 40;
                }
                scale = pct;
                e->f0C = e->f0C * scale / 100;
                e->f0E = e->f0E * scale / 100;
                if (e->f0E == 0) {
                    e->f0E = 1;
                }
                e->f3C = e->f3C * scale / 100;
                if (e->f3C == 0) {
                    e->f3C = 1;
                }
            }
        }
        break;
    case 1:
        break;
    case 2:
        if (D_8011C2F8 == 0) {
            break;
        }
        i = 0;
        p = (s32 *)((u8 *)D_8005BD5A - 0x62);
        do {
            e = &D_8011C2FC[i];
            if (D_8005BCF8 == 0xF2 && strcmp(e->name, D_8006C270) == 0) {
                pct = 0xBB;
            } else if (D_8005BCF8 == 0xF4 && strcmp(e->name, D_8006C270) == 0) {
                pct = 0xA5;
            } else if (*p == 0xE5 && strcmp(e->name, D_8006C278) == 0) {
                pct = 0xC3;
            } else if (*p == 0xE5 && strcmp(e->name, D_8006C280) == 0) {
                pct = 0xCA;
            } else if (D_8005BCF8 == 0xF5 && strcmp(e->name, D_8006C288) == 0) {
                pct = 0xC8;
            } else if (D_8005BCF8 == 0xF3 && strcmp(e->name, D_8006C290) == 0) {
                pct = 0x6E;
            } else if (strcmp(e->name, D_8006C268) == 0) {
                pct = 0x9B;
            } else if (strcmp(e->name, D_8006C298) == 0) {
                pct = 0x64;
            } else if (e->flags & 8) {
                pct = 0xC8;
            } else {
                pct = 0x96;
            }
            scale = pct;
            v = e->f0E * scale / 100;
            if (v > 0x7FFF) {
                v = 0x7FFF;
            }
            e->f0E = v;
            w = e->f0C * scale / 100;
            if (w > 0x7FFF) {
                w = 0x7FFF;
            }
            e->f0C = w;
            e->f3C = e->f3C * scale / 100;
            i++;
        } while (i < D_8011C2F8);
        break;
    }
}
