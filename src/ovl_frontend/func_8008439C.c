/** Screen_Debrief_Handler @ 0x8008439C (FRONTEND.OVL) [confirmed]
 * Pointed to by the descriptor of screen 24 (0x800980EC+0xC = 0x800980F8); on entry reads 0x8005BCF4 - 0xD9,
 * Trk_ResetTables, Debrief_LoadMedalModel and creates the object with Debrief_DrawRevealSprites. Not a function
 * in Ghidra (it lies inside 0x80084360).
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
    s32 time;
    s32 state;
    s16 x;
    s16 y;
    s16 w;
    u8 kind;
    u8 id;
} RevealSprite;

typedef struct {
    s32 count;
    s32 unk4;
    RevealSprite items[11];
} RevealData;

typedef struct Obj {
    u8 pad0[0x48];
    void (*draw)(struct Obj *);
    void (*destroy)(struct Obj *);
    u8 pad50[0x9C - 0x50];
    RevealData *data;
} Obj;

typedef struct {
    u8 pad0[0xE];
    u16 channel;
} ScreenAudio;

typedef struct {
    u8 pad0[0x10];
    ScreenAudio *audio;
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
    u8 pad0[0x12];
    s8 voiceState;
} ScreenHud;

void SetDrawEnv(DR_ENV *dr, DRAWENV *env);
void Game_ResetSession(void);
void Vram_SetClutArea(s32, s32, s32);
void Model_ResetAll(void);
void Model_FreeAll(void);
Obj *Obj_Create(s32, s32, s32, s32, s32);
void Text_SetFont(s32);
void Text_SetColor(s32);
s32 Text_GetWidth(char *);
void Text_Draw(char *, s32, s32);
void Vram_Reset(void);
void Vram_AddPages(s32);
void *Mem_Alloc(s32);
void Snd_Play(s32, s32);
void Cd_Cancel(s32);
s32 Xa_Play(s32, u16, s32, s32, s32);
void Debrief_LoadMedalModel(void);
s32 Frontend_ReadMenuInput(void);
void Debrief_DrawRevealSprites(Obj *);
void Debrief_DestroyRevealSprites(Obj *);
void Debrief_DrawMedal(void);
void Text_SetRevealSpeed(u16);
void Text_DrawScrolling(s32);
void Text_WordWrap(s8 *, char *);

extern s32 D_8005BCF4;
extern s32 D_8005BD10;
extern s16 D_8005BD5C;
extern u16 D_800937F4;
extern s32 D_80093DA4;

typedef struct { s32 xa[6]; } VoiceRow;
extern VoiceRow D_800940F4[];
typedef struct { u16 v[12]; } SpeedRow;
extern SpeedRow D_80093DAC[];
extern s16 D_80094438[][5];
extern s8 *D_80094598[][5];
extern s8 *D_800948FC;
extern s32 D_80094900;
extern char *D_8009852C[3];
extern DRAWENV D_800AA960[2];
extern s8 *D_800AAA28;
extern s32 D_800AAA84;
extern s32 D_800AAA8C;
extern s16 D_800AAAF8;
extern s16 D_800AAAFA;
extern s16 D_800AAAFC;
extern s32 D_800AAB04;
extern u16 D_800AAB06;
extern s32 D_800AAB08;
extern s32 D_800AAB0C;
extern char D_800AAB18[];
extern s8 *D_800AB2F4;
extern Obj *D_800AB2F8;
extern s32 D_800AB2FC;
extern s16 D_800ABF1E;
extern s16 D_800ABF2E;

void Screen_Debrief_Handler(Screen *screen, ScreenHud *hud, s32 phase) {
    s32 line;
    Obj *obj;
    RevealData *d;
    s32 color;
    s32 input;
    s32 xa;

    D_800AAAF8 = D_8005BCF4 - 0xD9;
    line = -1;

    if (phase == 0) {
        Model_ResetAll();
        Vram_SetClutArea(0x230, 0x46, 0xB9);
        if (D_8005BD10 < 4) {
            if (D_8005BD10 > 0) {
                Debrief_LoadMedalModel();
            }
        }
        D_800AB2FC = 0;
        D_800AA960[0] = *screen->env0;
        D_800AA960[1] = *screen->env1;
        D_800AA960[0].clip.y += 40;
        D_800AA960[1].clip.y += 40;
        D_800AA960[0].clip.h -= 40;
        D_800AA960[1].clip.h -= 40;
        D_800AA960[0].isbg = 0;
        D_800AA960[1].isbg = 0;
        SetDrawEnv(&D_800AA960[0].dr_env, &D_800AA960[0]);
        SetDrawEnv(&D_800AA960[1].dr_env, &D_800AA960[1]);

        if (D_8005BCF4 == 0xEF || D_8005BCF4 == 0xF0) goto special;
        if (D_8005BCF4 == 0xF2) goto special;
        if (D_8005BCF4 != 0xE5) goto none;
    special:
        if (D_8005BD10 == 4 || (D_8005BD10 == 5 || D_8005BD10 == 6)) {
            obj = Obj_Create(0, 0, 0, 0, 1);
            obj->draw = Debrief_DrawRevealSprites;
            obj->destroy = Debrief_DestroyRevealSprites;
            D_800AB2F8 = obj;
            d = Mem_Alloc(0xB8);
            obj->data = d;
            d->count = 1;
            d->unk4 = 0;
            d->items[0].time = 0x1E;
            d->items[0].kind = 0;
            d->items[0].id = 0x8F;
            d->items[0].x = 0xF;
            d->items[0].y = 0x72;
            d->items[0].state = 0;
            d->items[0].w = 0x5A;
            d->items[1].kind = 1;
            d->items[1].time = 0x5A;
            d->items[1].id = 0x8C;
            d->items[1].x = 0x43;
            d->items[1].y = 0x13;
            d->items[1].state = 0;
            d->items[1].w = 0xF0;
            d->items[2].kind = 2;
            d->items[2].time = 0x12C;
            d->items[2].id = 0x8E;
            d->items[2].x = 0x113;
            d->items[2].y = 0x1A;
            d->items[2].state = 0;
            d->items[2].w = 0xB4;
            d->items[3].time = 0xF0;
            d->items[3].kind = 2;
            d->items[3].id = 0x8B;
            d->items[3].x = 0x62;
            d->items[3].y = 0x41;
            d->items[3].state = 0;
            d->items[3].w = 0x12C;
            d->items[4].time = 0x1A4;
            d->items[4].kind = 2;
            d->items[4].id = 0x8D;
            d->items[4].state = 0;
            d->items[4].x = 0x4C;
            d->items[4].y = 0xC1;
            d->items[4].w = 0xD2;
            d->items[5].time = 0x1FE;
            d->items[5].kind = 1;
            d->items[5].id = 0x8E;
            d->items[5].x = 0x15;
            d->items[5].y = 0x66;
            d->items[5].state = 0;
            d->items[5].w = 0x168;
            d->items[6].time = 0x348;
            d->items[6].kind = 0;
            d->items[6].id = 0x8D;
            d->items[6].x = 0x1C;
            d->items[6].y = 0x19;
            d->items[6].state = 0;
            d->items[6].w = 0xF0;
            d->items[7].time = 0x3DE;
            d->items[7].kind = 0;
            d->items[7].id = 0x8F;
            d->items[7].x = 0x96;
            d->items[7].y = 0x10;
            d->items[7].state = 0;
            d->items[7].w = 0x5A;
            d->items[8].time = 0x4B0;
            d->items[8].kind = 2;
            d->items[8].id = 0x8B;
            d->items[8].x = 0x62;
            d->items[8].y = 0x74;
            d->items[8].state = 0;
            d->items[8].w = 0x12C;
            d->items[9].kind = 0;
            d->items[9].time = 0x564;
            d->items[9].x = 0x10A;
            d->items[9].id = 0x8F;
            d->items[9].y = 0xA;
            d->items[9].state = 0;
            d->items[9].w = 0x96;
            d->items[10].time = 0x636;
            d->items[10].kind = 1;
            d->items[10].id = 0x8B;
            d->items[10].x = 0xB3;
            d->items[10].y = 0xD;
            d->items[10].state = 0;
            d->items[10].w = 0x168;
        } else {
    none:
            D_800AB2F8 = NULL;
        }
    }

    if (phase == 2) {
        Model_FreeAll();
        Vram_Reset();
        Vram_AddPages(screen->pages);
        screen->music = Xa_Play(0x2F, D_800937F4, 1, 0, 1);
        if (D_800AB2F8 != NULL) {
            D_800AB2F8->destroy(D_800AB2F8);
            D_800AB2F8 = NULL;
        }
    }

    if (phase == 0) {
        if (screen->voice != 0) {
            hud->voiceState = 1;
        }
        if (D_80094900 == 0) {
            D_800AB2F4 = NULL;
            D_800AAB04 = 0x10000;
            D_800AAAFA = -1;
            D_800AAAFC = 3;
            if ((D_80094438[D_800AAAF8][0] >> D_8005BD10) & 1) {
                line = 0;
                D_800AB2F4 = D_80094598[D_800AAAF8][0];
            }
            if ((D_80094438[D_800AAAF8][1] >> D_8005BD10) & 1) {
                line = 1;
                D_800AB2F4 = D_80094598[D_800AAAF8][1];
            }
            if ((D_80094438[D_800AAAF8][2] >> D_8005BD10) & 1) {
                line = 2;
                D_800AB2F4 = D_80094598[D_800AAAF8][2];
            }
            if ((D_80094438[D_800AAAF8][3] >> D_8005BD10) & 1) {
                line = 3;
                D_800AB2F4 = D_80094598[D_800AAAF8][3];
            }
            if ((D_80094438[D_800AAAF8][4] >> D_8005BD10) & 1) {
                line = 4;
                D_800AB2F4 = D_80094598[D_800AAAF8][4];
            }
            if (D_800AB2F4 == NULL || *D_800AB2F4 == 0) {
                line = -1;
                D_800AB2F4 = D_800948FC;
            }
            Text_WordWrap(D_800AB2F4, D_800AAB18);
            D_800AB2F4 = (s8 *)D_800AAB18;
            if (screen->voice != 0) {
                Cd_Cancel(screen->voice);
            }
            xa = (line != -1) ? D_800940F4[D_800AAAF8].xa[line] : 0;
            if (xa != 0) {
                if (line != -1) {
                    screen->voice = Xa_Play(xa, screen->audio->channel, 0, 1, 0);
                    Text_SetRevealSpeed(D_80093DAC[D_800AAAF8].v[line * 2]);
                    goto voiced;
                }
            }
            {
                screen->voice = Xa_Play(0x5C6, screen->audio->channel, 0, 1, 0);
                Text_SetRevealSpeed(8);
            }
        voiced:;
        } else {
            D_80093DA4 = 0x30000;
        }
        D_80094900++;
    }

    if (phase == 2) {
        D_800AAA8C = 0;
    }

    if (phase == 1) {
        if (D_8005BCF4 == 0xF0) goto special2;
        if (D_8005BCF4 == 0xE5) goto special2;
        if (D_8005BCF4 == 0xEF) goto special2;
        if (D_8005BCF4 != 0xF2) goto normal;
    special2:
        if (D_8005BD10 == 4 || D_8005BD10 == 5 || D_8005BD10 == 6) {
            color = 0x20C020;
        } else {
    normal:
            color = 0x325A78;
        }
        D_800AAB08 = 0x68;
        D_800AAB0C = 0x2E;
        Text_DrawScrolling(color);
        Debrief_DrawMedal();
        if (D_800AAA84 != 0 && D_800AAA28[4] == 0) {
            Text_SetFont(3);
            Text_SetColor(0x325A78);
            Text_Draw(D_8009852C[0], 0x128 - (Text_GetWidth(D_8009852C[0]) >> 1), 0xAA);
            Text_Draw(D_8009852C[1], 0x128 - (Text_GetWidth(D_8009852C[1]) >> 1), 0xB9);
            Text_Draw(D_8009852C[2], 0x128 - (Text_GetWidth(D_8009852C[2]) >> 1), 0xC8);
        }
        input = Frontend_ReadMenuInput();
        if (input & 0x4000) {
            if (D_800AAB06 == 0x800 || D_800AB2FC != 0) {
                if (D_800AAA84 != 0 && D_800AAA28[4] == 0) {
                    D_8005BD5C = 0;
                    Game_ResetSession();
                    screen->next = 0;
                } else {
                    screen->next = 1;
                }
                Snd_Play(0xD5, 0xF);
                if (screen->music != 0) {
                    Cd_Cancel(screen->music);
                    screen->music = 0;
                }
                if (screen->voice != 0) {
                    Cd_Cancel(screen->voice);
                    screen->voice = 0;
                    hud->voiceState = 2;
                }
                screen->done = 1;
            } else {
                if (screen->voice != 0) {
                    Cd_Cancel(screen->voice);
                    screen->voice = 0;
                }
                D_80093DA4 = 0x30000;
                D_800AB2FC = 1;
                Snd_Play(0xBB, 0xF);
            }
        }
        if (input & 0x2000) {
            screen->next = 0xD;
            Snd_Play(0xD5, 0xF);
            D_800ABF1E = 0x18;
            if (screen->voice != 0) {
                Cd_Cancel(screen->voice);
                screen->voice = 0;
                hud->voiceState = 2;
            }
            screen->done = 1;
            D_800ABF2E = 0x14;
        }
    }
}
