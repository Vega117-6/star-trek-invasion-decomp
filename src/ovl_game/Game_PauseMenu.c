#include "common.h"
/** Game_PauseMenu @ 0x800C2464 (GAME.OVL) [confirmed]
 * Called by Game_Main: if 80058e0c (pause requested) pauses audio/CD/vibration, loops with Pad_Update,
 * Sky_Draw/Stars_Draw, PauseMenu_DrawBackground/Main/Objectives, strings 'Confirm'/'Continue', exits at
 * 8011d8c0[2]&8 and restores volumes and Cd_Resume.
 */

typedef struct {
    s32 flags;
    s32 unk4;
    s32 pressed;
    u8 pad[0x20];
} PadState; /* 0x2C */

typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 pad8[4];
} AnalogState; /* 0xC */

typedef struct {
    s32 color;
    s32 flag;
    s32 matrix[8];
} ClearState;

typedef struct {
    s16 numPlayers; /* DCA */
    s16 unkDCC;
    s16 gameOver; /* DCE */
    u8 padD0[0xA];
    u16 pausedFlag; /* DDA */
    u8 padDC[0x30];
    s16 menuActive; /* E0C */
    s16 unkE0E;
    s16 objectiveCount; /* E10 */
} GameState;

typedef struct {
    PadState *pad;     /* 00 */
    s32 sound;         /* 04 */
    s32 cdA;           /* 08 */
    s32 cdB;           /* 0C */
    u8 pad10[0x10];
    u16 boxX;          /* 20 */
    u16 pad22;
    u16 boxW;          /* 24 */
    s16 showObjectives; /* 26 */
    u16 menuA;         /* 28 */
    u16 menuB;         /* 2A */
    u16 pad2C;
    u16 top;           /* 2E */
    u16 pad30;
    u16 lineHeight;    /* 32 */
    u8 pad34[6];
    s16 disabled;      /* 3A */
    u16 unk3C;         /* 3C */
    s16 unk3E;         /* 3E */
    s16 unk40;         /* 40 */
    s16 player;        /* 42 */
    s16 busyA;         /* 44 */
    s16 busyB;         /* 46 */
    u16 wasPaused;     /* 48 */
    s16 unk4A;         /* 4A */
    u16 cursor;        /* 4C */
    u16 itemCount;     /* 4E */
    s32 items;         /* 50 */
    s16 popMenu;       /* 54 */
    u16 pad56;
    s32 savedItems;    /* 58 */
    u16 savedCursor;   /* 5C */
    u16 savedCount;    /* 5E */
    u16 savedA;        /* 60 */
    u16 savedB;        /* 62 */
    s32 nextItems;     /* 64 */
    u16 nextCount;     /* 68 */
    u16 nextCursor;    /* 6A */
    u16 nextA;         /* 6C */
    u16 nextB;         /* 6E */
    s32 frame;         /* 70 */
    s32 lastInput;     /* 74 */
} PauseState;

typedef struct {
    u8 pad[0x70];
    s32 ot;
} RenderCtx;

void Cd_Cancel(s32);
void Cd_Pause(void);
void Cd_Resume(void);
void Game_ClearPaused(void);
void Game_SetPaused(void);
void Gfx_AddBlendAdd(s32);
void Gfx_AddBlendSubtract(s32);
void Gfx_BeginFrame(void);
void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
void Gfx_EndFrame(void);
void Gfx_PresentEmptyFrame(void);
void Gfx_SetLetterbox(s32);
void Math_SetIdentityMatrix(s32 *);
void Movie_SetAudioVolume(u16);
void Pad_CheckQuitCombo(void);
void Pad_StopVibration(void);
void Pad_Update(void);
void Pad_UpdateControlConfig(void);
void PauseMenu_DrawBackground(s32, s16, s16);
void PauseMenu_DrawMain(s32, s16, s16);
void PauseMenu_DrawObjectives(s32, s32);
void Sky_Draw(void);
void Snd_KeyOffAllVoices(void);
s32 Snd_Play(s32, s32);
void Snd_RestartAllLoops(void);
void Snd_SetChannelVolume(s32, s32, s32);
void Snd_SetSfxVolume(u16);
void Snd_Stop(s32);
void Stars_Draw(void);
s16 Text_Draw(char *, s32, s32);
s32 Text_GetWidth(char *);
void Text_SetColor(s32);
void Text_SetFont(s32);
void Weapon_StopFiring(s32);
void Xa_SetVolume(s32, u16);
void sprintf(char *, char *, ...);

extern char *D_8004F76C;
extern char *D_8004F890;
extern s32 D_80056B1C;
extern s16 D_80056B90;
extern s16 D_80056B92;
extern s32 D_80058CA8;
extern GameState D_80058DCA;
extern s16 D_80059064;
extern char D_8005BBE8[];
extern u16 D_8005BD18;
extern u16 D_8005BD1C;
extern u16 D_8005BD20;
extern s16 D_8005BD2C[];
extern u16 D_8005BD8C;
extern AnalogState D_8005C2E8[];
extern s16 D_8005C368;
extern u16 D_8005C36A[];
extern u16 D_8005C36C;
extern RenderCtx *D_8005C468;
extern ClearState D_8005FA50;
extern char D_8006CA60[];
extern char D_8006CA68[];
extern char D_80116DEC[];
extern PadState D_8011A108[];
extern s16 D_8011C36C;
extern s16 D_8011C53C;
extern PauseState D_8011D8C0;
extern char D_8011D938[][0x30];
extern s32 g_FrameCounter;

#define G D_80058DCA
#define P D_8011D8C0

void Game_PauseMenu(void) {
    s32 savedFrame;
    s16 height;
    s16 maxWidth;
    u16 savedBrightness;
    s32 i;
    s16 w;
    s16 x;
    s16 boxW;
    s32 y;
    char *title;
    AnalogState *analog;
    s32 player;
    s16 textY;
    s32 bits;

    if (G.gameOver != 0) {
        return;
    }
    P.unk4A = 0;
    for (i = 0; i < G.numPlayers; i++) {
        if (!(D_8011A108[i].pressed & 8) && D_80056B90 != 0) {
            if (D_80056B92 != 0 || G.numPlayers != 2) {
                continue;
            }
        }
        if (D_8011A108[i].flags & 1) {
            continue;
        }
        G.menuActive = 1;
        Snd_Play(0x30, 0xF);
        if (D_80056B90 == 0) {
            P.pad = &D_8011A108[0];
            P.player = 0;
            P.unk4A = 1;
        } else if (D_80056B92 == 0 && G.numPlayers == 2) {
            P.pad = &D_8011A108[1];
            P.player = 1;
            P.unk4A = 1;
        } else {
            P.pad = &D_8011A108[i];
            P.player = i;
        }
    }

    if (G.menuActive == 0 || P.disabled != 0) {
        return;
    }

    savedFrame = g_FrameCounter;
    Gfx_PresentEmptyFrame();
    savedBrightness = D_8005C36A[0];
    *(volatile u16 *)D_8005C36A = 0x100;
    D_80059064 = 0;
    Snd_SetSfxVolume(D_8005BD18);
    Snd_KeyOffAllVoices();
    Pad_StopVibration();
    Cd_Pause();
    P.wasPaused = G.pausedFlag;
    Game_ClearPaused();
    P.busyA = 0;
    P.cdA = 0;
    P.busyB = 0;
    P.cdB = 0;
    P.showObjectives = 0;
    P.popMenu = 0;
    P.frame = 0;
    P.lastInput = 0;
    P.sound = Snd_Play(0xE, 0xF);
    Snd_SetChannelVolume(P.sound, 0, 0);
    Text_SetFont(2);
    maxWidth = 0;
    for (i = 0; i < G.objectiveCount; i++) {
        w = Text_GetWidth(D_8011D938[i]);
        if (maxWidth < w) {
            maxWidth = w;
        }
    }
    P.items = (s32)D_80116DEC;
    P.menuB = 0;
    P.itemCount = 7;
    P.unk3C = D_8005BD8C;
    if (D_8005BD8C != 0) {
        P.itemCount = 7;
    } else {
        P.itemCount = 6;
    }
    P.cursor = P.itemCount;
    if (G.objectiveCount == 0) {
        P.cursor = P.itemCount - 1;
    }
    P.unk3E = 1;
    P.unk40 = 0;
    Snd_Play(0xA, 0xF);
    Gfx_SetLetterbox(0);

    while (G.menuActive != 0) {
            Pad_UpdateControlConfig();
            Pad_Update();
            player = P.player;
            if (D_8005BD2C[player] >= 3) {
                analog = &D_8005C2E8[player];
                if (P.frame - P.lastInput >= 6) {
                    if (analog->b6 >= 0x3D) {
                        bits = P.pad->pressed; do { } while (0); bits |= 0x10; P.pad->pressed = bits;
                    } else if (analog->b7 >= 0x3D) {
                        bits = P.pad->pressed; do { } while (0); bits |= 0x40; P.pad->pressed = bits;
                    } else if (analog->b4 >= 0x3D) {
                        P.pad->pressed |= 0x80;
                        P.pad->flags |= 0x80;
                    } else if (analog->b5 >= 0x3D) {
                        bits = P.pad->pressed; do { } while (0); bits |= 0x20; P.pad->pressed = bits;
                    } else {
                        goto skip;
                    }
                    P.lastInput = P.frame;
                }
            skip:
                if (analog->b4 >= 0x3D) {
                    P.pad->flags |= 0x80;
                }
                if (analog->b5 >= 0x3D) {
                    P.pad->flags |= 0x20;
                }
            }
            P.frame++;
            Gfx_BeginFrame();
            if (P.popMenu != 0) {
                P.popMenu = 0;
                P.savedB = P.menuB;
                P.savedItems = P.items;
                P.savedCount = P.itemCount;
                P.savedCursor = P.cursor;
                P.savedA = P.menuA;
                P.menuB = P.nextB;
                P.items = P.nextItems;
                P.itemCount = P.nextCount;
                P.cursor = P.nextCursor;
                P.menuA = P.nextA;
            }
            D_8005FA50.color = 0xFF0000;
            D_8005FA50.flag = 1;
            Math_SetIdentityMatrix(D_8005FA50.matrix);
            Sky_Draw();
            Stars_Draw();
            if (P.showObjectives != 0) {
                x = 0xF1 - (maxWidth >> 1);
                boxW = maxWidth + 0x1E;
                height = P.top + (u16)G.objectiveCount * P.lineHeight + 9;
                y = 0x3C;
            } else {
                x = P.boxX;
                boxW = P.boxW;
                height = P.top + P.cursor * P.lineHeight + 1;
                y = ((s16)D_8005C36C >> 1) - (height >> 1);
            }
            PauseMenu_DrawBackground(y, boxW, height);
            Text_SetFont(2);
            Text_SetColor(0x808080);
            textY = 0xCE;
            if (P.showObjectives != 0) {
                title = D_8004F76C;
            } else {
                title = D_8004F890;
            }
            sprintf(D_8005BBE8, D_8006CA60, title);
            Text_Draw(title, Text_Draw(D_8006CA68, 0x100 - ((s16)Text_GetWidth(D_8005BBE8) >> 1), textY), textY + 2);
            Gfx_DrawRectF4(0, 0, D_8005C368, (s16)D_8005C36C, 0x303030, 1, D_80056B1C + 0x10);
            Gfx_DrawRectF4(x, y, boxW + 1, height, 0x4A9090, 1, D_8005C468->ot + 0x10);
            Gfx_AddBlendSubtract(4);
            if (P.showObjectives != 0) {
                PauseMenu_DrawObjectives(0x100 - (maxWidth >> 1), y);
            } else {
                PauseMenu_DrawMain(y, P.itemCount, P.cursor);
            }
            if (P.busyA == 0 && P.cdA != 0) {
                Cd_Cancel(P.cdA);
                P.cdA = 0;
            }
            if (P.busyB == 0 && P.cdB != 0) {
                Cd_Cancel(P.cdB);
                P.cdB = 0;
            }
            if (P.pad->pressed & 8) {
                G.menuActive = 0;
                Snd_Play(0xA, 0xF);
            }
            Gfx_AddBlendAdd(4);
            g_FrameCounter = savedFrame;
            Gfx_EndFrame();
            Gfx_DrawRectF4(x - 2, y - 1, boxW + 4, 1, 0xFF4040, 0, D_8005C468->ot);
            Gfx_DrawRectF4(x - 2, y + height, boxW + 4, 1, 0xFF4040, 0, D_8005C468->ot);
            Gfx_DrawRectF4(x - 2, y - 1, 2, height + 2, 0xFF4040, 0, D_8005C468->ot);
            Gfx_DrawRectF4(x + boxW, y - 1, 2, height + 2, 0xFF4040, 0, D_8005C468->ot);
            Pad_CheckQuitCombo();
    }

    Snd_Stop(P.sound);
    if (P.cdA != 0) {
        Cd_Cancel(P.cdA);
        P.cdA = 0;
    }
    if (P.cdB != 0) {
        Cd_Cancel(P.cdB);
        P.cdB = 0;
    }
    if (D_80058CA8 != 0) {
        Xa_SetVolume(D_80058CA8, D_8005BD1C);
    }
    Movie_SetAudioVolume(D_8005BD20);
    Cd_Resume();
    Snd_RestartAllLoops();
    g_FrameCounter = savedFrame;
    Gfx_PresentEmptyFrame();
    D_8005C36A[0] = savedBrightness;
    g_FrameCounter = savedFrame;
    if ((s16)P.wasPaused != 0) {
        Game_SetPaused();
    }
    if (D_8011C36C != 0) {
        D_8011C53C = 2;
    }
    Weapon_StopFiring(0);
    if (G.numPlayers == 2) {
        Weapon_StopFiring(1);
    }
}
