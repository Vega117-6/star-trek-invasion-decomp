#include "common.h"
/** Mission_UpdateResultsScreen @ 0x8009899C (GAME.OVL) [confirmed]
 * Callback obj+0x40 installed by Mission_Complete (0x800A06EC), Mission_Fail (0x800A0998) and Versus_EndRound
 * (0x800C9EB0). Draws the lines 'Accuracy', 'Enemy Kills', 'Overall Score', 'Rating', 'Secrets Found:' (table
 * 0x8004F6E8). Calls Mission_IsCompleted, Mission_CheckBonusObjective (which changes the code to 1, 0x800990B8)
 * and Mission_GetBonusStatus. Writes 0x8005BD10 = obj+0x60 or 8/11 (0x8009A1AC-0x8009A244). Ghidra does not
 * define it.
 */

#define ADDR(T, G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
typedef struct {
    char *label;
    s32 value;
    s16 highlight;
    u16 flags;
} ResultLine;

typedef struct {
    s32 time;            /* 0x00 */
    s16 lineCount[2];    /* 0x04 */
    s16 charCount[2];    /* 0x08 */
    s16 result;          /* 0x0C */
    s16 fade;            /* 0x0E */
    s32 color[3];        /* 0x10 */
    u8 pad1C[0x14];
    s16 record[2];       /* 0x30 */
    s16 restartSel[2];   /* 0x34 */
    u8 pad38[2];
    u16 bonusFlags[2];   /* 0x3A */
    u8 pad3E[2];
    s32 frames;          /* 0x40 */
    s16 tieDone;         /* 0x44 */
    u8 scored[2];        /* 0x46 */
} Results;

typedef struct Screen {
    u8 pad0[0x4C];
    void (*onDone)(struct Screen *);
    u8 pad50[4];
    s32 time;            /* 0x54 */
    u8 pad58[8];
    s16 mode;            /* 0x60 */
    u8 pad62[0x56];
    s32 timer;           /* 0xB8 */
} Screen;

typedef struct {
    u8 pad0[0x8C];
    s16 unk8C;
    u8 pad8E[0x12];
    s32 shots;           /* 0xA0 */
    s16 hits;            /* 0xA4 */
    s16 kills;           /* 0xA6 */
    s16 unkA8;
    u8 padAA[0x76];
    s32 unk120;
    u8 pad124[0x84];
    s32 unk1A8;
    u8 pad1AC[0x14];
} PlayerStats;

typedef struct { s16 v; u8 pad[0x2A]; } KillEntry;
typedef struct { KillEntry e[15]; } KillTable;

typedef struct { s16 a; s16 b; } RankName;

typedef struct { u8 pad[0xC]; s16 unkC; s16 unkE; } LevelInfo;

typedef struct { u8 pad[0x18C]; s32 unk18C; s32 unk190; } ShipInfo;
typedef struct {
    ShipInfo *info;
    u8 pad4[0x34];
    s32 unk38;
    s32 unk3C;
    u8 pad40[0xBC];
    s32 flags;           /* 0xFC */
} Ship;
typedef struct { u8 pad[4]; Ship *ship; } Camera;
typedef struct { u8 pad[8]; s32 buttons; } Pad;

typedef struct { s32 score[4]; s32 mission; } ScoreBlock;
typedef struct { s32 next; u8 pad[0x70]; s32 unlock[4]; } NextBlock;

void Color_StepFade(void *);
void Gfx_AddBlendSubtract(s32);
void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
s32 Menu_DrawRestartPrompt(s32, s32);
s32 Mission_CheckBonusObjective(s32, s32);
void Mission_GetBonusStatus(void);
s32 Mission_IsCompleted(s32);
void Score_CheckRecords(Results *, s32, s32, s32, s32, s32);
void Score_ResolveRecordTies(Results *);
s32 Ship_CountAliveWithFlag4000(void);
s32 Text_Draw(char *, s32, s32);
s32 Text_DrawCentered(char *, s32);
void Text_DrawSplitLine(char *, s32);
s32 Text_GetWidth(char *);
void Text_SetColor(s32);
void Text_SetFont(s32);
void Versus_StartNextRound(void);
s32 sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
s32 strlen(const char *);

extern char *D_8004F76C;
extern char *D_8004F7D8;
extern char *D_8004F7DC;
extern char *D_8004F7E0;
extern char *D_8004F7E4;
extern char *D_8004F7E8;
extern char *D_8004F7EC;
extern char *D_8004F7F0;
extern char *D_8004F7F8;
extern char *D_8004F7FC;
extern char *D_8004F800;
extern char *D_8004F804;
extern char *D_8004F80C;
extern char *D_8004F81C;
extern char *D_8004F864;
extern char *D_8004F868;
extern char *D_8004F890;
extern char *D_8004F6E8[];
extern char *D_8004F914;
extern char *D_8004F92C;
extern s32 g_FrameCounter;
extern char *D_80056B1C;
extern Camera *g_CurrentCamera;
extern Pad *D_80058C9C;
extern s16 D_80058D90;
extern s16 D_80058DCA[];
extern s16 D_80058DCC[];
#define D_80058DCC (D_80058DCC[0])
extern s16 D_80059052[];
extern s16 D_80059072;
extern char D_8005BBE8[];
extern ScoreBlock D_8005BCE8;
extern s32 D_8005BD00;
extern NextBlock D_8005BD10[];
extern u32 D_8005BD14;
extern s16 D_8005BD5A;
extern s16 D_8005BD64;
extern PlayerStats D_8005BDA8[];
extern s16 D_8005C368;
extern u16 D_8005C36A;
extern s16 D_8005C36C;
extern s16 D_80065FBC;
extern char D_8006C794[];
extern char D_8006C798[];
extern char D_8006C7A8[];
extern char D_8006C7B0[];
extern char D_8006C7B4[];
extern char D_8006C7B8[];
extern char D_8006C7C0[];
extern char D_8006C7C4[];
extern char D_8006C7CC[];
extern char D_8006C7D0[];
extern char D_8006C7D8[];
extern char D_8006C7E0[];
extern char D_8006C7E8[];
extern RankName D_801160E4[];
extern KillTable D_8011AC38[];
extern s16 D_8011C358;
extern s16 D_8011C36C;
extern s16 D_8011C542;
extern LevelInfo *D_8011C548[];
extern s16 D_8011C550;
extern s16 D_8011DAF6[];
extern u16 D_8011DAFA;
extern s32 D_8011DAFC;
extern s32 D_8011DB00[];
extern s16 D_8011DB08[];

void Mission_UpdateResultsScreen(Screen *self) {
    ResultLine lines[10];
    char ch[2];
    s16 y;
    Results *res;
    PlayerStats *stats;
    Ship *ship;
    LevelInfo *level;
    ResultLine *line;
    s32 accuracy;
    s32 bonus;
    s32 failed;
    s32 maxA;
    s32 maxB;
    s32 score;
    s32 mode;
    s32 count;
    s32 i;
    s16 centered;
    s32 sum;
    s32 n;
    s32 v;
    s32 value;
    s32 div;

    s16 x;
    s16 x2;

    s16 m;
    u16 versus;
    s16 textX;
    s16 lineH;
    s16 headH;
    s16 promptX;
    s16 promptY;
    s16 restart;
    s16 valueX;
    s16 rankX;
    RankName *rn;
    char *s;
    char *name;
    char *buf;
    char *text;
    s32 xr;
    s32 xv;
    s32 fade;
    s32 *color;
    s32 ty;
    s16 py;
    char *title;
    s32 col;
    s32 skip;

    skip = D_8011C36C;
    do {
        bonus = 0;
        promptX = 0;
        restart = 0;
        valueX = 0xE6;
    } while (0);
    rankX = 0;
    centered = 0;
    ch[0] = 0;
    ch[1] = 0;
    if (skip != 0) {
        return;
    }
    D_8011C542 = 1;
    D_80059072 = 1;
    D_80058D90 = 0;
    D_80065FBC = 0;
    ship = g_CurrentCamera->ship;
    stats = &D_8005BDA8[D_80058DCC];
    level = D_8011C548[D_80058DCC];
    if (ship->flags & 0x80000) {
        maxA = ship->info->unk18C;
        maxB = ship->info->unk190;
    } else {
        maxA = level->unkC;
        maxB = level->unkE;
    }
    textX = 0x87;
    promptY = 0xC8;
    res = (Results *)((u8 *)self + 0x54);
    if (self->mode == 4 || self->mode == 5 || self->mode == 6) {
        failed = 1;
        if (D_80058DCA[0] == 1) {
            restart = 1;
        }
    } else {
        failed = 0;
    }
    versus = 0;
    if (D_8011DAF6[0] != 0) {
        versus = D_8011DAFA;
    }
    if (D_80059052[0] != 0) {
        if (failed == 0) {
            if (D_80059052[D_80058DCC + 3] == 0) {
                failed = 1;
            }
        }
    }
    fade = res->fade;
    Gfx_DrawRectF4(0, 0, D_8005C368, D_8005C36C, fade + (fade << 8) + (fade << 16), 1, (s32)(D_80056B1C + 0x10));
    if (res->fade < 100 && D_80058DCC == 0) {
        res->fade += 2;
    }
    Gfx_AddBlendSubtract(4);
    count = 0;
    if (D_80058DCA[0] == 1) {
        y = 0x1E;
        lineH = 0xC;
        headH = 0x14;
    } else {
        y = 0xE;
        lineH = 0xB;
        headH = 0xF;
        if (D_8005BD64 == 1) {
            textX -= 0x77;
            promptX = -0x80;
            valueX -= 0x44;
            y = 0x5E;
            promptY -= 2;
        } else {
            promptY -= 0x64;
        }
    }
    if (D_8011DAF6[0] == 0) {
        if (stats->shots == 0) {
            accuracy = 0;
        } else {
            accuracy = stats->hits * 100 / stats->shots;
        }
        lines[count].label = D_8004F7E0;
        lines[count].value = accuracy;
        lines[count].flags = 1;
        count++;
        do {} while (0);
        lines[count].label = D_8004F7E4;
        lines[count].value = stats->kills;
        lines[count].flags = 0;
        count++;
        mode = D_80058DCA[0];
        if (mode == 1) {
            line = &lines[count];
            line->label = D_8004F7E8;
            line->value = Ship_CountAliveWithFlag4000();
            line->flags = 0;
            count++;
            sum = D_80058DCA[0];
            if (sum == 1) {
                lines[count].label = D_8004F7EC;
                lines[count].value = res->time;
                lines[count].flags = 4;
                count++;
                if (D_80058DCA[0] == sum) {
                    sum = 0;
                    for (i = 0; i < stats->unk8C; i++) {
                        sum += D_8011AC38[D_80058DCA[1]].e[i].v;
                    }
                    lines[count].value = sum;
                    lines[count].flags = 0;
                    lines[count].label = D_8004F7F0;
                    count++;
                }
            }
        }
        lines[count].label = D_8004F7F8;
        lines[count].value = ship->unk38 * 100 / maxA;
        lines[count].flags = 1;
        if (lines[count].value > 100) {
            lines[count].value = 100;
        }
        count++;
        lines[count].label = D_8004F7FC;
        lines[count].value = ship->unk3C * 100 / maxB;
        lines[count].flags = 1;
        if (lines[count].value > 100) {
            lines[count].value = 100;
        }
        count++;
        if (D_80058DCA[0] == 1) {
            lines[count].label = D_8004F800;
            lines[count].value = stats->unk120 * 100 / 0xFF00;
            lines[count].flags = 1;
            count++;
        }
        if (res->frames == 0) {
            if (Mission_IsCompleted(D_8005BCE8.mission) == 0) {
                score = stats->hits * 5;
                score += stats->kills * 250;
                score += D_8005BCE8.score[D_80058DCC];
                D_8005BCE8.score[D_80058DCC] = score;
            } else {
                score = D_8005BCE8.score[D_80058DCC];
            }
            if (failed == 0) {
                if (Mission_CheckBonusObjective(score, accuracy) != 0) {
                    res->result = 1;
                }
            }
        } else {
            score = D_8005BCE8.score[D_80058DCC];
        }
        lines[count].value = score;
        lines[count].flags = 0;
        lines[count].label = D_8004F804;
        count++;
    } else {
        lines[count].label = D_8004F914;
        lines[count].value = D_8011DAF6[D_80058DCC + 11];
        lines[count].flags = 0;
        lines[count].highlight = 0;
        count++;
        lines[count].label = D_8004F80C;
        lines[count].value = D_8011DAF6[D_80058DCC + 9];
        lines[count].flags = 0;
        if (res->bonusFlags[D_80058DCC] & 8) {
            lines[count].highlight = 1;
        } else {
            lines[count].highlight = 0;
        }
        count++;
        if (stats->shots == 0) {
            accuracy = 0;
        } else {
            accuracy = stats->hits * 100 / stats->shots;
        }
        lines[count].label = D_8004F7E0;
        lines[count].value = accuracy;
        lines[count].flags = 1;
        if (res->bonusFlags[D_80058DCC] & 2) {
            lines[count].highlight = 1;
        } else {
            lines[count].highlight = 0;
        }
        count++;
        bonus = D_8011DB08[D_80058DCC] * 108000 / D_8011DAFC;
        lines[count].label = D_8004F81C;
        lines[count].flags = 2;
        lines[count].value = bonus;
        if (res->bonusFlags[D_80058DCC] & 0x10) {
            lines[count].highlight = 1;
        } else {
            lines[count].highlight = 0;
        }
        count++;
        if (res->scored[D_80058DCC] == 0) {
            score = stats->unkA8 * 5000;
            score += stats->hits * 5;
            score += bonus * 12;
            if (score <= 0) {
                score = 0;
                n = 0;
            }
            D_8011DB00[D_80058DCC] += score;
            res->scored[D_80058DCC] = 1;
        } else {
            score = D_8011DB00[D_80058DCC];
        }
        if (score > 999999) {
            score = 999999;
        }
        lines[count].value = score;
        lines[count].flags = 0;
        lines[count].label = D_8004F804;
        if (res->bonusFlags[D_80058DCC] & 1) {
            lines[count].highlight = 1;
        } else {
            lines[count].highlight = 0;
        }
        count++;
    }
    Text_SetColor(0x808080);
    Text_SetFont(2);
    if (failed == 0) {
        color = res->color;
        if (D_80058DCC == 0) {
            Color_StepFade(color);
        }
        Text_SetColor((res->color[0] >> 8) + ((res->color[1] >> 8) << 8) + ((res->color[2] >> 8) << 16));
        if (D_8005BD00 != 0) {
            if (versus != 0) {
                title = D_8004F868;
            } else {
                title = D_8004F864;
            }
        } else {
            title = D_8004F7D8;
        }
        Text_DrawSplitLine(title, y);
        y += headH;
        for (i = 0; i < res->lineCount[D_80058DCC]; i++) {
            Text_SetColor(0xE05322);
            if (D_8011DAF6[0] != 0 && res->record[0] == 1 && lines[i].highlight != 0 && (g_FrameCounter & 8)) {
                Text_Draw(D_8006C794, textX - 0xE, y + 1);
            }
            if (centered) {
                Text_DrawCentered(lines[i].label, y);
            } else {
                Text_Draw(lines[i].label, textX, y);
            }
            Text_SetColor(0x808080);
            if (lines[i].flags & 4) {
                sprintf(D_8005BBE8, D_8006C798, (s16)(lines[i].value / 3600), (s16)(lines[i].value / 60 - lines[i].value / 3600 * 60), (s16)(lines[i].value % 60));
                if (centered) {
                    xv = Text_DrawCentered(D_8005BBE8, y + lineH + 1);
                } else {
                    xv = Text_Draw(D_8005BBE8, textX + valueX, y);
                }
            } else if (lines[i].flags & 2) {
                value = lines[i].value;
                m = value / 60;
                sprintf(D_8005BBE8, D_8006C7A8, m, (s16)((value - m * 60) / 6));
                if (centered) {
                    xv = Text_DrawCentered(D_8005BBE8, y + lineH + 1);
                } else {
                    xv = Text_Draw(D_8005BBE8, textX + valueX, y);
                }
            } else {
                sprintf(D_8005BBE8, D_8006C7B0, lines[i].value);
                if (centered) {
                    xv = Text_DrawCentered(D_8005BBE8, y + lineH + 1);
                } else {
                    xv = Text_Draw(D_8005BBE8, textX + valueX, y);
                }
            }
            if (lines[i].flags & 1) {
                if (centered) {
                    Text_Draw(D_8006C7B4, xv, y + lineH + 1);
                } else {
                    Text_Draw(D_8006C7B4, xv, y);
                }
            }
do { do { do { y += lineH; } while (0); } while (0); } while (0);
            if (centered) {
                y += lineH;
            }
        }
        n = res->lineCount[D_80058DCC];
        if (n < count) {
            x = 0x80 - (Text_GetWidth(lines[n].label) >> 1);
            for (i = 0; i < res->charCount[D_80058DCC]; i++) {
                ch[0] = lines[res->lineCount[D_80058DCC]].label[i];
                n = res->charCount[D_80058DCC];
                if (i == n - 1) {
                    col = 0xFF7030;
                } else if (i == n - 2) {
                    col = 0xF06028;
                    n = 0;
                } else {
                    col = 0xE05322;
                }
                Text_SetColor(col);
                if (centered) {
                    x = Text_Draw(ch, x, y);
                } else {
                    do { do { textX = Text_Draw(ch, textX, y); } while (0); } while (0);
                }
            }
            res->charCount[D_80058DCC]++;
            if (res->charCount[D_80058DCC] >= strlen(lines[res->lineCount[D_80058DCC]].label)) {
                res->charCount[D_80058DCC] = 0;
                res->lineCount[D_80058DCC]++;
            }
        } else {
            goto show;
        }
    } else {
        Text_DrawCentered(D_8004F7DC, y);
        Text_SetColor(0x808080);
        if (restart != 0 && res->lineCount[D_80058DCC] >= count && self->timer >= 91) {
            res->restartSel[D_80058DCC] = Menu_DrawRestartPrompt(res->restartSel[D_80058DCC], promptY - 0xF);
        }
        res->lineCount[D_80058DCC] = count;
    }
    if (res->lineCount[D_80058DCC] >= count) {
show:
        if (D_80058DCC == 0 && self->timer < 1800) {
            self->timer++;
        }
        if (D_80058DCA[0] == 1) {
            if (failed != 0) {
                goto records;
            }
            if (self->timer < 3) {
                goto bonusStatus;
            }
            Text_SetFont(2);
            x2 = D_8005BD14 >> 1;
            y += 0xC;
            if (D_8005BD5A == 2) {
                div = 35000;
            } else if (D_8005BD5A == 0) {
                div = 17000;
            } else {
                div = 20000;
            }
            do { do { x2 += score / div; } while (0); } while (0);
            if (x2 >= 20) {
                x2 = 19;
            } else if (x2 < 0) {
                x2 = 0;
                n = 0;
            }
            rn = &D_801160E4[x2];
            buf = D_8005BBE8;
            sprintf(buf, D_8006C7B8, D_8004F6E8[109]);
            if (rn->b == 12345) {
                name = D_8004F6E8[rn->a];
            } else {
                strcat(buf, D_8004F6E8[rn->a]);
                strcat(buf, D_8006C7C0);
                name = D_8004F6E8[rn->b];
            }
            strcat(buf, name);
            xr = D_8005C36A - ((s16)Text_GetWidth(D_8005BBE8) >> 1);
            Text_SetColor(0xE05322);
            sprintf(D_8005BBE8, D_8006C7C4, D_8004F6E8[109]);
            x2 = Text_Draw(D_8005BBE8, (s16)xr, y);
            rankX = xr;
            if (rn->b == 12345) {
                sprintf(D_8005BBE8, D_8006C7CC, D_8004F6E8[rn->a]);
            } else {
                sprintf(D_8005BBE8, D_8006C7D0, D_8004F6E8[rn->a], D_8004F6E8[rn->b]);
            }
            Text_SetColor(0x808080);
            Text_Draw(D_8005BBE8, x2, y);
        }
bonusStatus:
        if (failed == 0) {
            if (self->timer >= 3) {
                Mission_GetBonusStatus();
                if (D_8011C358 != 0) {
                    Text_SetColor(0xE05322);
                    ty = y + 0xC;
                    x = Text_Draw(D_8004F92C, rankX, ty);
                    sprintf(D_8005BBE8, D_8006C7D8, D_8011C550, D_8011C358);
                    Text_SetColor(0x808080);
                    Text_Draw(D_8005BBE8, x, ty);
                }
            }
        }
records:
        if (D_8005BD00 != 0) {
            if (versus != 0) {
                if (res->record[D_80058DCC] == 0) {
                    Score_CheckRecords(res, bonus, accuracy, 0x87, 100, D_80058DCC);
                } else if (res->record[0] != 0 && res->record[1] != 0 && res->tieDone == 0) {
                    Score_ResolveRecordTies(res);
                    do { res->tieDone = 1; } while (0);
                }
            }
        }
        if (res->lineCount[D_80058DCC] >= count && self->timer >= 91 && res->record[0] != 1 && res->record[1] != 1) {
            if (D_8011DAF6[0] != 0) {
                if (versus != 0) {
                    res->restartSel[D_80058DCC] = Menu_DrawRestartPrompt(res->restartSel[D_80058DCC], promptY - 0xC);
                }
            }
            py = promptY;
            if (failed != 0) {
                if (restart != 0) {
                    goto other;
                }
            }
            if (versus == 0) {
                s = D_8004F76C;
            } else {
other:
                s = D_8004F890;
            }
            sprintf(D_8005BBE8, D_8006C7E0, s);
            x = promptX + 0x100;
            v = Text_GetWidth(D_8005BBE8);
            x -= (s16)v >> 1;
            Text_SetColor(0x808080);
            x = Text_Draw(D_8006C7E8, x, py);
            Text_SetColor(0xFF7030);
            Text_Draw(s, x, py + 2);
            if (D_80058C9C->buttons & 0x4000) {
                D_80059072 = 0;
                if (D_8005BD00 != 0) {
                    if (versus != 0) {
                        if (*(s32 *)res->record != 0x20002) {
                            goto end;
                        }
                        if (res->restartSel[D_80058DCC] != 0) {
                            D_8005BD10[0].next = 8;
                        } else {
                            D_8005BD10[0].next = 0xB;
                        }
                    } else {
                        Versus_StartNextRound();
                    }
                    self->onDone(self);
                } else {
                    if (failed == 0) {
                        goto useResult;
                    }
                    if (restart == 0) {
                        goto useResult;
                    }
                    if (res->restartSel[D_80058DCC] != 0) {
                        D_8005BD10[0].next = 8;
                    } else {
useResult:
                        D_8005BD10[0].next = res->result;
                    }
                    { NextBlock *nb; s32 *u;
                    do {} while (0);
                    nb = ADDR(NextBlock, D_8005BD10[0]);
                    if (nb->next == 1 || nb->next == 2 || nb->next == 3) {
                        for (i = 0; i < D_80058DCA[0]; i++) {
                            D_8005BD10[0].unlock[i] |= D_8005BDA8[i].unk1A8;
                        }
                    } }
                }
            }
        }
    }
end:
    if (D_80058DCC == D_80058DCA[0] - 1) {
        res->frames++;
    }
    D_80065FBC = 1;
}
