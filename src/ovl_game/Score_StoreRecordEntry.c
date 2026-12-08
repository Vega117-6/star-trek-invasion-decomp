#include "common.h"
/** Score_StoreRecordEntry @ 0x8009B238 (GAME.OVL) [confirmed]
 * Read in part: writes initials and value into the records 0x8005C300..324 and inserts them in order into the
 * top 5 (0x8005C330, step 0xC) with strcpy; called by Score_UpdateEnterInitials.
 */

extern char *strcpy(char *, const char *);

typedef struct ScoreInput {
    s16 idx[3];
    u8 pad06[0x28];
    s16 flags;
    u8 pad2E[2];
    s16 value;
    s32 score;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
} ScoreInput;

typedef struct Rec { char c[4]; s32 value; s32 score; } Rec;

extern s32 D_800569B4[];
extern Rec D_8005C328[];
extern char D_8005C300[];
extern s32 D_8005C304;
extern char D_8005C308[];
extern s32 D_8005C30C;
extern char D_8005C318[];
extern s32 D_8005C31C;
extern char D_8005C320[];
extern s32 D_8005C324;

void Score_StoreRecordEntry(ScoreInput *p, u8 *table)
{
    s16 i;
    s16 j;

    if (p->flags != 0) {
        D_800569B4[0] = 1;
    }
        if (p->flags & 1) {
            for (i = 0; i < 5; i++) {
                if (p->score < D_8005C328[i].score) {
                    continue;
                }
                for (j = 4; j >= i; j--) {
                    strcpy(D_8005C328[j].c, D_8005C328[j - 1].c);
                    D_8005C328[j].score = D_8005C328[j - 1].score;
                    D_8005C328[j].value = D_8005C328[j - 1].value;
                }
                for (j = 0; j < 3; j++) {
                    if (table[p->idx[j]] == 0x83) {
                        D_8005C328[i].c[j] = 0x20;
                    } else {
                        D_8005C328[i].c[j] = table[p->idx[j]];
                    }
                }
                D_8005C328[i].score = p->score;
                D_8005C328[i].value = p->value;
                break;
            }
        }
        if (p->flags & 2) {
            for (j = 0; j < 3; j++) {
                if (table[p->idx[j]] == 0x83) {
                    D_8005C300[j] = 0x20;
                } else {
                    D_8005C300[j] = table[p->idx[j]];
                }
            }
            D_8005C304 = p->f44;
        }
        if (p->flags & 4) {
            for (j = 0; j < 3; j++) {
                if (table[p->idx[j]] == 0x83) {
                    D_8005C308[j] = 0x20;
                } else {
                    D_8005C308[j] = table[p->idx[j]];
                }
            }
            D_8005C30C = p->f38;
        }
        if (p->flags & 8) {
            for (j = 0; j < 3; j++) {
                if (table[p->idx[j]] == 0x83) {
                    D_8005C318[j] = 0x20;
                } else {
                    D_8005C318[j] = table[p->idx[j]];
                }
            }
            D_8005C31C = p->f3C;
        }
        if (p->flags & 0x10) {
            for (j = 0; j < 3; j++) {
                if (table[p->idx[j]] == 0x83) {
                    D_8005C320[j] = 0x20;
                } else {
                    D_8005C320[j] = table[p->idx[j]];
                }
            }
            D_8005C324 = p->f40;
        }
}
