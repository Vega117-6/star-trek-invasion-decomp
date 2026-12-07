/** LoadScreen_Start @ 0x80071028 (GAME.OVL) [confirmed]
 * SetDispMask(0), Mem_AllocTop(0x3670) in 0x80056b88, Trk_LoadByIndex(0x8005bd04), Ship_Create of the model,
 * Sky_Init, light and Cam_Init, shuffles the 5 poses, LoadScreen_NextShot, Color_InitFade, two frames and
 * SetDispMask(1); caller Game_Main
 */
#include "common.h"

#define FIELD(p, type, off) (*(type *)((u8 *)(p) + (off)))

typedef struct Pair {
    s16 x;
    s16 y;
} Pair;

typedef struct Pair4 {
    s32 pad;
    s16 a;
    s16 b;
} Pair4;

typedef struct ShipParts {
    s32 head;
    s32 pad04;
    s16 a[8];
    s16 b[8];
} ShipParts;

typedef struct ShipObj {
    ShipParts *parts;
    u8 pad04[9];
    s8 tag;
    u8 pad0E[0xF2];
    u32 flags;
} ShipObj;

typedef struct LoadScreen {
    s32 pos[3];
    s32 pad0C;
    u8 mat[0x20];
    s32 dir[3];
    s32 pad3C;
    s32 cam[3];
    u8 pad4C[0x24];
    s16 f70;
    s16 f72;
    s32 pad74;
    s16 f78;
    s16 f7A;
    s32 pad7C;
    void *savedAlloc;
    ShipObj *ship;
    s16 trk;
    s16 f8A;
    s16 f8C;
    s16 f8E;
    u8 pad90[0x35A0];
    u8 fade[0x18];
    s16 f3648;
    s16 f364A;
    s16 f364C;
    s16 f364E;
    s16 f3650;
    u8 pad3652[4];
    s16 f3656;
    u8 pad3658[8];
    s16 mode;
    s16 f3662;
    u16 order[5];
} LoadScreen;

s32 ApplyMatrixLV(void *, void *, s32 *);
s32 Cam_Init(s32, void *);
s32 Color_InitFade(void *, s32, s32, s32, s32);
s32 Gfx_BeginFrame();
s32 Gfx_SetClearColor(s32, s32, s32);
s32 Gfx_SetLetterbox(s32);
s32 Gfx_SetResolution(s32, s32);
s32 Gfx_SetSyncMode(void *);
s32 Gfx_SubmitLoadScreenFrame();
s32 Light_SetColor(s32, s32, s32, s32);
s32 Light_SetDirection(s32, void *);
s32 LoadScreen_InitSky(s32);
s32 LoadScreen_NextShot();
s32 Math_SetIdentityMatrix(void *);
void *Mem_AllocTop(s32);
s32 Obj_SetupEngineMeshes(ShipObj *);
s32 SetBackColor(s32, s32, s32);
s32 SetDispMask(s32);
s32 SetFogFar(s32, s16);
s32 SetGeomOffset(s16, s32);
ShipObj *Ship_Create(s16, s32, s32, s32, s32);
s16 Trk_LoadByIndex(u16, s32);
s32 Vram_AddPages(s32);
s32 Vram_Reset();
s32 Vram_SetClutArea(s32, s32, s32);
extern Pair4 *D_800569E0;
extern Pair *D_800569E4;
extern s32 D_800569F0;
extern s32 D_80056A90;
extern void *D_80056B68;
extern LoadScreen *D_80056B88;
extern s16 D_80058DF8[];
extern u8 D_8005B538[];
extern s32 D_8005B540[];
extern s32 D_8005B544;
extern s32 D_8005B548;
extern s16 D_8005B5D0;
extern s32 D_8005BCF8[];
extern s32 D_8005BD04[];
extern s32 D_8005BD08;
extern s16 D_8005C36A;
extern s16 D_8005C36E;
extern s16 D_8005C370;
extern s16 D_80066F12;
extern s32 LoadScreen_VSyncDraw;
extern void *g_CurrentCamera;
extern s32 g_FrameCounter;
extern s32 g_RandomSeed;

void LoadScreen_Start(void) {
    LoadScreen *s;
    ShipObj *ship;
    ShipObj *ship2;
    s32 k;
    void *saved;
    s16 itmp;
    s16 i;
    s16 j;
    s32 sky;
    s32 a;
    s32 b;
    s32 n;
    s16 ia;
    s16 ib;
    void *p;
    u8 *q;
    u16 utmp;

    SetDispMask(0);
    D_80056B88 = Mem_AllocTop(0x3670);
    Gfx_SetResolution(0x140, 0xF0);
    Vram_Reset();
    Vram_AddPages(0xE0);
    Vram_SetClutArea(0x1E0, 0x1F4, 0xB);
    D_800569E4->x = 0x1E0;
    D_800569E4->y = 0xEB;
    D_800569F0 = 0;
    switch (D_8005BD04[0]) {
    case 0x58:
        D_80056A90 = 1;
        break;
    case 0x56:
        D_80056A90 = 2;
        break;
    case 0x22:
        D_80056A90 = 5;
        break;
    default:
        D_80056A90 = 0;
        break;
    }
    if (D_8005BD04[0] != 0) {
        if ((u32)(D_8005BD04[0] - 0xCD) >= 2U) {
            goto setMode0;
        }
        goto setMode1;
    }
    D_8005BD04[0] = 0xCD;
setMode1:
    D_80066F12 = 1;
    D_80056B88->mode = 1;
    goto modeDone;
setMode0:
    D_80056B88->mode = 0;
modeDone:
    D_80056B88->f78 = 0x2A0;
    D_80056B88->f7A = 0x60;
    D_80056B88->f70 = 0x200;
    D_80056B88->f72 = 0;
    D_80056B88->savedAlloc = D_80056B68;
    D_80056B68 = &D_80056B88->f70;
    D_80056B88->trk = Trk_LoadByIndex((u16)D_8005BD04[0], 1);
    saved = D_80056B88->savedAlloc;
    D_80056B88->f3662 = 0xFA;
    D_800569E0->b = 0;
    D_800569E0->a = 0;
    D_80058DF8[0] = 1;
    D_800569F0 = 1;
    D_80056B68 = saved;
    ship = Ship_Create(D_80056B88->trk, 0, 0, 0, 1);
    D_80056B88->ship = ship;
    ship->tag = -1;
    ship2 = D_80056B88->ship;
    i = 0;
    ship2->flags |= 0x04000000;
    s = D_80056B88;
    k = 0xFA0;
    do {
        s->ship->parts->a[i] = k;
        s->ship->parts->b[i] = k;
        itmp = i + 1;
        i = itmp;
    } while (itmp < 6);
    D_80056B88->ship->parts->head = 0x2BC;
    Obj_SetupEngineMeshes(D_80056B88->ship);
    sky = D_8005BD08;
    if (sky == 0) {
        sky = 0x13D;
    }
    LoadScreen_InitSky(sky);
    D_80056B88->dir[0] = 0xFFF;
    D_80056B88->dir[1] = 0;
    D_80056B88->dir[2] = 0;
    Light_SetDirection(0, D_80056B88->dir);
    Light_SetColor(0, 0x80, 0x80, 0xFF);
    SetBackColor(0x60, 0x60, 0x60);
    Gfx_SetClearColor(0, 0, 0);
    SetFogFar(5, D_8005C370);
    g_CurrentCamera = D_8005B538;
    Cam_Init(0, D_8005B538);
    D_8005B5D0 = 4;
    D_8005B540[0] = 0;
    D_8005B544 = 0;
    D_8005B548 = 0;
    Math_SetIdentityMatrix(D_8005B538 + 0x58);
    D_80056B88->pos[0] = 0;
    D_80056B88->pos[1] = 0;
    D_80056B88->pos[2] = 0;
    Math_SetIdentityMatrix(D_80056B88->mat);
    if ((u32)(D_8005BD04[0] - 0x16) < 2U) {
        D_80056B88->cam[0] = 0x1B58;
        D_80056B88->cam[1] = -0xFA0;
        D_80056B88->cam[2] = 0;
    } else {
        D_80056B88->cam[0] = 0x2328;
        D_80056B88->cam[1] = -0xFA0;
        D_80056B88->cam[2] = 0;
    }
    D_80056B88->f8E = 0;
    ApplyMatrixLV(D_80056B88->mat, D_80056B88->cam, D_8005B540);
    p = D_80056B88;
    D_8005B540[0] += FIELD(p, s32, 0);
    D_8005B544 += FIELD(p, s32, 4);
    D_8005B548 += FIELD(p, s32, 8);
    FIELD(p, s16, 0x8A) = 0;
    FIELD(p, s16, 0x8C) = 0;
    FIELD(p, s16, 0x364E) = 0;
    FIELD(p, s16, 0x364C) = 0;
    FIELD(p, s16, 0x364A) = 0;
    FIELD(p, s16, 0x3648) = 0;
    if (FIELD(p, s16, 0x3660) == 1) {
        FIELD(p, s16, 0x3650) = 6;
        FIELD(p, s32, 0x40) = 0;
        FIELD(p, s32, 0x44) = 0;
        FIELD(p, s32, 0x48) = 0x2EE0;
    } else {
        j = 0;
        q = p;
        for (; j < 5; j++) {
            FIELD(q + j * 2, s16, 0x3664) = j;
        }
        for (j = 0; j < ((g_FrameCounter + D_8005BCF8[0]) & 0x1F) + 0x20; j++) {
            a = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
            b = ((-a) >> 3) ^ (a << 5);
            ia = (a & 0x7FFFFFFF) % 5;
            ib = (b & 0x7FFFFFFF) % 5;
            utmp = D_80056B88->order[ia];
            g_RandomSeed = b;
            D_80056B88->order[ia] = D_80056B88->order[ib];
            D_80056B88->order[ib] = utmp;
        }
        FIELD(D_80056B88, s16, 0x3656) = 0;
        LoadScreen_NextShot();
    }
    Color_InitFade(D_80056B88->fade, 0xEBA864, 0x805035, 0xF, 0);
    Gfx_BeginFrame();
    Gfx_SubmitLoadScreenFrame();
    Gfx_BeginFrame();
    Gfx_SubmitLoadScreenFrame();
    SetDispMask(1);
    SetGeomOffset(D_8005C36A, D_8005C36E - 0x1E);
    Gfx_SetLetterbox(0x1E);
    Gfx_SetSyncMode(&LoadScreen_VSyncDraw);
}
