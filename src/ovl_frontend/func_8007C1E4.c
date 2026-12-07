/** Screen_Databank_Handler @ 0x8007C1E4 (FRONTEND.OVL) [confirmed]
 * Handler of screen 8 (descriptor 0x80097970): four submodes in 0x80093968 chosen with X on entries 0x95 (Dual
 * Player statistics, strings Dual Player Stats/High Scores), 0x94 (end credits from 0x80093974), 0x1FC
 * (Databank_Open/Update) and 0x12A (movies, Movie_Play, string Unlocked).
 */
#include "common.h"

typedef struct { s16 x, y, w, h; } RECT;
typedef struct { u32 tag; u32 code[15]; } DR_ENV;
typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;

typedef struct {
    u8 pad0[0x70];
    u32 *ot;
} RenderCtx;

typedef struct {
    u8 pad0[0x14];
    volatile s32 done;
    s32 unk18;
    s32 next;
    s32 music;
    s32 voice;
    s32 pages;
    u8 pad2C[0x3C - 0x2C];
    DRAWENV *env0;
    DRAWENV *env1;
} Screen;

typedef struct {
    u8 pad0[0x10];
    s16 sel;
    u8 busy;
    s8 next;
} ScreenHud;

/* page table entry (16 bytes) */
typedef struct {
    s32 picture;
    s32 page;
    s32 mask;
    s32 *movie;
} DbPage;

typedef struct {
    char name[4];
    s32 type;
    s32 score;
} HiScore;

typedef struct {
    s16 mode;
    u8 pad[0x16];
    u16 unlocked;
} Progress;

typedef struct {
    u8 pad0[0x8];
    s32 f8;
    s32 sector;
    s32 buffer;
    s32 pad14;
    s32 f18;
} MovieParams;

void SetDrawEnv(DR_ENV *dr, DRAWENV *env);
s32 Frontend_ReadMenuInput(void);
void Databank_Close(Screen *, ScreenHud *);
void Databank_FreeModels(void);
void Databank_ToggleWidgets(Screen *, ScreenHud *);
void Databank_HideWidgets(Screen *, ScreenHud *);
void Databank_UpdateFadeColors(void);
void Databank_Open(void);
void Databank_SetPage(s32);
void Databank_LoadPicture(s32);
void Databank_Update(s32);
void HiScores_LoadFromCard(s32);
s32 Xa_Play(s32, u16, s32, s32, s32);
void Xa_FadeOut(s32);
void Snd_Play(s32, s32);
void Cd_Cancel(s32);
void Cd_CancelAllAndWait(void);
void Cd_CallIdleHook(void);
void Text_SetColor(s32);
void Text_DrawCentered(char *, s32);
void Text_Draw(char *, s32, s32);
s32 Text_GetWidth(char *);
void Text_DrawScrolling(s32);
s32 sprintf(char *, char *, ...);
char *strcat(char *, char *);
void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
u16 GetTPage(s32, s32, s32, s32);
void SetDrawMode(DR_MODE *, s32, s32, s32, RECT *);
void AddPrim(void *, void *);
s32 Gfx_ScaleColor(s32, s32);
void Gfx_AddPrimByDepth(s32, void *);
s32 Mem_Alloc(s32);
void Mem_Free(s32);
s32 Res_GetSector(s32);
void Movie_Play(MovieParams *);

extern s32 D_800569B0;
extern s32 D_80056AA4;
extern u8 *D_80056B18;
extern s32 D_80056B1C;
extern Progress D_8005BD8C[];
extern char D_8005C300[];
extern s32 D_8005C304;
extern s32 D_8005C30C;
extern s32 D_8005C31C;
extern s32 D_8005C324;
extern HiScore D_8005C328[];
extern s16 D_8005C36A[];
extern RenderCtx *D_8005C468;
extern char D_8006C700[];
extern char D_8006C708[];
extern char D_8006C70C[];
extern char D_8006C720[];
extern char D_8006C72C[];
extern char D_8006C734[];
extern char D_8006C740[];
extern u16 D_800937F4;
extern MovieParams D_80093820;
extern s16 D_80093968;
extern char *D_80093974[];
extern DbPage D_80093B84[];
extern s16 D_80093BE4;
extern s16 D_80093BE6;
extern s16 D_80093BE8;
extern s32 D_80093BEC;
extern s32 D_80093BF0;
extern s32 D_80093BF4;
extern s32 D_80093BF8;
extern s16 D_80093BFC;
extern s32 D_80098460[];
extern char *D_800984B4[];
extern char *D_80098730;
extern s32 D_8009974C;
extern s32 D_80099750;
extern DRAWENV D_800AA960[2];
extern s32 D_800AAA98;
extern s32 D_800AAA9C;
extern s32 D_800AAAA0;
extern s16 D_800AAAA4;
extern s16 D_800AAAA6;
extern u16 D_800AAAA8;
extern char D_800AAAB0[];
extern s16 D_800AAAD0;
extern s32 D_800AAAD4;
extern s32 D_800AAAD8;
extern s32 D_800AAB08;
extern s32 D_800AAB0C;
extern char *D_800AB2F4;
extern s32 D_800AFAD0;

#define FADE (D_800AAAA0 < 0 ? 0 : D_800AAAA0)

void Screen_Databank_Handler(Screen *screen, ScreenHud *hud, s32 phase) {
    s32 input;
    s32 mode;
    s32 row;
    s16 i;
    s32 color;
    s32 f;
    s32 c1;
    s32 c2;
    s32 c3;
    s32 t;
    s16 y;
    s16 line;
    char *str;
    s32 *movie;
    char buf[0x38];

    if (phase == 0) {
        D_80093BF8 = 0;
        D_800AA960[0] = *screen->env0;
        D_800AA960[1] = *screen->env1;
        D_800AA960[0].clip.x += 0xDB;
        D_800AA960[1].clip.x += 0xDB;
        D_800AA960[0].clip.w -= 0xDB;
        D_800AA960[1].clip.w -= 0xDB;
        D_800AA960[0].clip.y += 40;
        D_800AA960[1].clip.y += 40;
        D_800AA960[0].clip.h -= 40;
        D_800AA960[1].clip.h -= 40;
        D_800AA960[0].isbg = 0;
        D_800AA960[1].isbg = 0;
        SetDrawEnv(&D_800AA960[0].dr_env, &D_800AA960[0]);
        SetDrawEnv(&D_800AA960[1].dr_env, &D_800AA960[1]);
        D_800AFAD0 = 0;
        return;
    }
    if (phase == 2) {
        D_800AA960[0] = *screen->env0;
        D_800AA960[1] = *screen->env1;
        D_800AA960[0].clip.y += 32;
        D_800AA960[1].clip.y += 32;
        D_800AA960[0].clip.h -= 32;
        D_800AA960[1].clip.h -= 32;
        D_800AA960[0].isbg = 0;
        D_800AA960[1].isbg = 0;
        SetDrawEnv(&D_800AA960[0].dr_env, &D_800AA960[0]);
        SetDrawEnv(&D_800AA960[1].dr_env, &D_800AA960[1]);
        return;
    }
    if (phase != 1) {
        return;
    }
    if (hud->busy != 0) {
        return;
    }
    if (hud->next != -1) {
        screen->next = hud->next;
        screen->done = 1;
        return;
    }

    input = Frontend_ReadMenuInput();
    if (input & 0x1000) {
        if (D_800AFAD0 == 0) goto cancel;
        if (D_80093968 != 0x100) goto cancel;
    }
    if (!(input & 0x4000)) goto confirm;
    if (D_80093968 == 0) goto confirm;
    if (D_80093968 == 0x200) goto confirm;
    if (D_80093968 == 0x100) goto confirm;
cancel:
    mode = D_80093968;
    D_8005C36A[0] = 0x100;
    if (mode == 0) {
        Databank_Close(screen, hud);
        hud->next = 2;
    } else {
        if (mode == 0x100) {
            Databank_FreeModels();
            if (D_80093968 == mode) goto play;
        }
        if (D_80093968 == 0x200) {
        play:
            screen->music = Xa_Play(0x2F, D_800937F4, 1, 0, 1);
        }
        Databank_ToggleWidgets(screen, hud);
    }
    Snd_Play(0xBB, 0xF);
    D_80093968 = 0;
    goto shown;
confirm:
    if (input & 0x4000) {
        D_8005C36A[0] = 0x168;
        if (hud->sel == 0x95 && D_80093968 == 0) {
            HiScores_LoadFromCard(1);
            D_80093968 = 1;
            Snd_Play(0xD5, 0xF);
            Databank_HideWidgets(screen, hud);
            D_80093BF8 = 0;
            Databank_UpdateFadeColors();
            D_80093BFC = 0;
        }
        if (hud->sel == 0x94 && D_80093968 == 0) {
            D_80093968 = 0x80;
            Snd_Play(0xD5, 0xF);
            Databank_HideWidgets(screen, hud);
            D_800AAAA6 = -0xF0;
        }
        if (hud->sel == 0x1FC && D_80093968 == 0) {
            D_80093968 = 0x100;
            Xa_FadeOut(3);
            Snd_Play(0xD5, 0xF);
            Databank_HideWidgets(screen, hud);
            Databank_Open();
            if (screen->music != 0) {
                Cd_Cancel(screen->music);
                screen->music = 0;
            }
            if (screen->voice != 0) {
                Cd_Cancel(screen->voice);
                screen->voice = 0;
            }
        }
        if (hud->sel == 0x12A && D_80093968 == 0) {
            D_80093968 = 0x200;
            Xa_FadeOut(3);
            Snd_Play(0xD5, 0xF);
            Databank_HideWidgets(screen, hud);
            D_800AAAD8 = 0;
            D_800AAA9C = 0;
            Databank_SetPage(D_80098460[D_80093B84[D_800AAAD8].page]);
            D_800AAAA0 = 0;
            D_800AAAD4 = 0;
            Databank_LoadPicture(D_80093B84[D_800AAAD8].picture);
            if (screen->music != 0) {
                Cd_Cancel(screen->music);
                screen->music = 0;
            }
            if (screen->voice != 0) {
                Cd_Cancel(screen->voice);
                screen->voice = 0;
            }
            D_800AAA98 = 0;
            for (i = 0; i < 6; i++) {
                if (D_8005BD8C[0].mode != 0 || (D_8005BD8C[0].unlocked & D_80093B84[i].mask)) {
                    D_800AAA98++;
                }
            }
        }
    } else if ((input & 0x10) && D_80093968 == 0) {
        switch (hud->sel) {
        case 0x1FC:
            hud->sel = 0x94;
            break;
        case 0x95:
            hud->sel = 0x12A;
            break;
        case 0x94:
            hud->sel = 0x95;
            break;
        case 0x12A:
            hud->sel = 0x1FC;
            break;
        }
        Snd_Play(0xD5, 0xF);
    } else if ((input & 0x40) && D_80093968 == 0) {
        switch (hud->sel) {
        case 0x1FC:
            hud->sel = 0x12A;
            break;
        case 0x12A:
            hud->sel = 0x95;
            break;
        case 0x95:
            hud->sel = 0x94;
            break;
        case 0x94:
            hud->sel = 0x1FC;
            break;
        }
        Snd_Play(0xD5, 0xF);
    }

shown:
    if (D_80093968 == 1) {
        Text_SetColor(D_80093BEC);
        if (D_80093BF8 != 0x100 && D_80093BFC == 0) {
            D_80093BF8 += 0x10;
            Databank_UpdateFadeColors();
            D_80093BFC = 0;
        } else {
            D_80093BFC++;
        }
        Text_DrawCentered(D_800984B4[16], 0x32);
        Text_SetColor(D_80093BF0);
        Text_DrawCentered(D_800984B4[17], 0x47);
        Text_DrawCentered(D_800984B4[18], 0x6A);
        Text_DrawCentered(D_800984B4[20], 0x8D);
        Text_DrawCentered(D_800984B4[21], 0xB0);
        Text_SetColor(D_80093BF4);
        sprintf(D_800AAAB0, D_8006C700, D_8005C300, D_8005C304);
        strcat(D_800AAAB0, D_8006C708);
        Text_DrawCentered(D_800AAAB0, 0x59);
        t = D_8005C30C;
        D_80093BE4 = t / 3600;
        D_80093BE6 = t / 60 - (t / 3600) * 60;
        D_80093BE8 = t % 60;
        sprintf(D_800AAAB0, D_8006C70C, D_8005C300 + 8, D_80093BE4, D_80093BE6, D_80093BE8);
        Text_DrawCentered(D_800AAAB0, 0x7C);
        sprintf(D_800AAAB0, D_8006C700, D_8005C300 + 0x18, D_8005C31C);
        Text_DrawCentered(D_800AAAB0, 0x9F);
        sprintf(D_800AAAB0, D_8006C720, D_8005C300 + 0x20, D_8005C324 / 60, (D_8005C324 % 60) / 6);
        Text_DrawCentered(D_800AAAB0, 0xC2);
        if (D_80093BFC > 400) {
            if (D_80093BF8 == 0) {
                D_80093968 = 2;
                D_80093BFC = 0;
                return;
            }
            D_80093BF8 -= 0x10;
            Databank_UpdateFadeColors();
        }
    }

    if (D_80093968 == 2) {
        Text_SetColor(D_80093BEC);
        if (D_80093BF8 != 0x100 && D_80093BFC == 0) {
            D_80093BF8 += 0x10;
            Databank_UpdateFadeColors();
            D_80093BFC = 0;
        } else {
            D_80093BFC++;
        }
        Text_DrawCentered(D_800984B4[22], 0x32);
        Text_Draw(D_800984B4[23], 0xEA, 0x4F);
        Text_Draw(D_800984B4[24], 0x13A, 0x4F);
        Text_Draw(D_800984B4[25], 0x194, 0x4F);
        for (i = 0; i < 5; i++) {
            Text_SetColor(D_80093BF4);
            row = i * 18 + 0x63;
            Text_Draw(D_8005C328[i].name, 0xEA, row);
            D_800AAAD0 = D_8005C36A[0];
            D_8005C36A[0] = 0x158;
            Text_SetColor(D_80093BF0);
            if (D_8005C328[i].type == 0x1C) {
                Text_Draw(D_800984B4[26], 0x13A, row);
            }
            if (D_8005C328[i].type == 0x1D) {
                Text_Draw(D_800984B4[27], 0x13A, row);
            }
            if (D_8005C328[i].type == 0x1E) {
                Text_Draw(D_800984B4[28], 0x13A, row);
            }
            D_8005C36A[0] = D_800AAAD0;
            Text_SetColor(D_80093BF4);
            sprintf(D_800AAAB0, D_8006C72C, D_8005C328[i].score);
            Text_Draw(D_800AAAB0, 0x194, row);
        }
        if (D_80093BFC > 400) {
            if (D_80093BF8 == 0) {
                D_80093968 = 1;
                D_80093BFC = 0;
                return;
            }
            D_80093BF8 -= 0x10;
            Databank_UpdateFadeColors();
        }
    }

    if (D_80093968 == 0x80) {
        color = 0xF0F0F0;
        for (i = 0; i < 15; i++) {
            Gfx_DrawRectF4(0xE6, i + 0x28, 0x11A, 1, color, 1, D_80056B1C);
            Gfx_DrawRectF4(0xE6, 0xF0 - i, 0x11A, 1, color, 1, D_80056B1C);
            color -= 0x101010;
        }
        {
            DR_MODE *dm = (DR_MODE *)D_80056B18;
            SetDrawMode(dm, 1, D_800569B0, GetTPage(0, 2, 0, 0), 0);
            AddPrim(D_8005C468->ot, dm++);
            D_80056B18 = (u8 *)dm;
        }
        Text_SetColor(0x808080);
        y = D_800AAAA6;
        if (y >= 0) {
            D_800AAAA4 = -(y % 14);
        } else {
            D_800AAAA4 = -y % 14;
            if (D_800AAAA4 != 0) {
                D_800AAAA4 -= 14;
            }
        }
        for (i = 0; i < 26; i++) {
            if (y >= 0) {
                line = y / 14;
                str = D_80093974[line];
                if (str == (char *)-1) {
                    goto cancel;
                }
                Text_DrawCentered(str, D_800AAAA4 - 5);
            }
            D_800AAAA4 += 14;
            y += 14;
        }
        D_800AAAA8++;
        if (!(D_800AAAA8 & 1)) {
            D_800AAAA6++;
        }
    }

    if (D_80093968 == 0x100) {
        Databank_Update(input);
    }

    if (D_80093968 != 0x200) {
        return;
    }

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
            D_800AAAD4 = 0;
            D_800AAAD8 = D_800AAA9C;
            Databank_SetPage(D_80098460[D_80093B84[D_800AAA9C].page]);
            Databank_LoadPicture(D_80093B84[D_800AAAD8].picture);
        }
        break;
    }

    D_800AAB08 = D_8009974C + (0x1E0 - D_8009974C) / 2 - Text_GetWidth(D_800AB2F4) / 2;
    D_800AAB0C = D_80099750;
    if (D_800AAAD4 == 2) {
        f = D_800AAAA0;
        if (f < 0) {
            f = 0;
            t = 0;
        }
        Text_DrawScrolling(Gfx_ScaleColor(0x325A78, f << 4));
    } else {
        Text_DrawScrolling(0x325A78);
    }

    if (D_800AAAD4 == 2) goto scale2;
    if (D_800AAAD4 == 0) {
    scale2:
        f = D_800AAAA0;
        if (f < 0) {
            f = 0;
            t = 0;
        }
        Text_SetColor(Gfx_ScaleColor(0x605068, f << 4));
    } else {
        Text_SetColor(0x605068);
    }
    sprintf(buf, D_8006C734, D_80098730, D_800AAA98, 6);
    Text_Draw(buf, D_8009974C + (0x1E0 - D_8009974C) / 2 - Text_GetWidth(buf) / 2, 0xCD);

    if ((input & 0x4000) && D_800AAAD4 == 1) {
        Cd_CancelAllAndWait();
        D_80093820.buffer = Mem_Alloc(0x36000);
        movie = D_80093B84[D_800AAAD8].movie;
        D_80093820.sector = Res_GetSector(movie[0]);
        D_80093820.f18 = movie[1];
        D_80093820.f8 = movie[2];
        Movie_Play(&D_80093820);
        Cd_Cancel(0);
        Mem_Free(D_80093820.buffer);
        Cd_CallIdleHook();
    }

    if ((D_800AAA98 >= 2 || D_8005BD8C[0].mode != 0) && D_800AAAD4 == 1 && D_80056AA4 == 0) {
        if (input & 0x20) {
            do {
                D_800AAA9C++;
                if (D_800AAA9C >= 6) {
                    D_800AAA9C -= 6;
                }
            } while (D_8005BD8C[0].mode == 0 && !(D_8005BD8C[0].unlocked & D_80093B84[D_800AAA9C].mask));
            D_800AAAD4 = 2;
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x80) {
            do {
                D_800AAA9C--;
                if (D_800AAA9C < 0) {
                    D_800AAA9C += 6;
                }
            } while (D_8005BD8C[0].mode == 0 && !(D_8005BD8C[0].unlocked & D_80093B84[D_800AAA9C].mask));
            D_800AAAD4 = 2;
            Snd_Play(0xD5, 0xF);
        }
    }

    f = D_800AAAA0;
    if (f < 0) {
        f = 0;
        t = 0;
    }
    *(s32 *)&((SPRT *)D_80056B18)->r0 = Gfx_ScaleColor(0x808080, f << 4);
    ((SPRT *)D_80056B18)->x0 = 0x102;
    ((SPRT *)D_80056B18)->y0 = 0x5A;
    ((SPRT *)D_80056B18)->w = 0xC0;
    ((SPRT *)D_80056B18)->h = 0x46;
    ((SPRT *)D_80056B18)->u0 = 0;
    ((SPRT *)D_80056B18)->v0 = 0;
    ((SPRT *)D_80056B18)->clut = 0x7FF0;
    ((u8 *)D_80056B18)[3] = 4;
    ((SPRT *)D_80056B18)->code = 0x64;
    Gfx_AddPrimByDepth(0, D_80056B18);
    D_80056B18 += sizeof(SPRT);
    D_80056B18[3] = 1;
    ((u32 *)D_80056B18)[1] = 0xE10004BD;
    Gfx_AddPrimByDepth(0, D_80056B18);
    D_80056B18 += 8;

    if (D_800AAA98 >= 2) {
        if (D_800AAAD4 == 2) goto scale3;
        if (D_800AAAD4 == 0) {
        scale3:
            f = D_800AAAA0;
            if (f < 0) {
                f = 0;
                t = 0;
            }
            Text_SetColor(Gfx_ScaleColor(0x808080, f << 4));
        } else {
            Text_SetColor(0x808080);
        }
        sprintf(buf, D_8006C740, 0x81);
        Text_Draw(buf, 0xE6, 0xCC);
        sprintf(buf, D_8006C740, 0x82);
        Text_Draw(buf, 0x1E0, 0xCC);
    }
}
