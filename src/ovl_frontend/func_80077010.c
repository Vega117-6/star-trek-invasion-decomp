#include "common.h"
/** Frontend_Init @ 0x80077010 (FRONTEND.OVL) [confirmed]
 * Initializes GPU/GTE (SetFogFar, SetBackColor, SetDrawEnv x2), loads sprites (Frontend_LoadSprites res 0x131),
 * fills the context: ctx[0]=screen table 0x80098220, ctx[1]=widgets 0x800955D4, ctx[3]=rectangles 0x8009512C,
 * ctx[4]=options 0x800937E8
 */

typedef struct DEnv { s32 pad0[6]; u8 tag; u8 pad1[3]; s32 pad2[0x5C / 4 - 7]; } DEnv;
typedef struct Front {
    void *f0, *f4, *f8, *fC, *f10;
    s32 f14, f18, f1C, f20, f24, f28, f2C, f30;
    void *f34, *f38;
    DEnv *f3C;
    void *f40;
    s32 f44, f48;
} Front;
void Cam_Init(s32 a, void *b);
void Frontend_LoadFontAndVerify(void);
void Frontend_LoadSprites(void *p, s32 n);
void Gfx_AllocPrimBuffers(s32 n);
void Gfx_LoadFontAndVramImage(s32 a, s32 b, s32 c);
void Gfx_SetClearColor(s32 a, s32 b, s32 c);
void Gfx_SetResolution(s32 a, s32 b);
void Math_SetIdentityMatrix(void *p);
void MissionSelect_Init(void);
void SetBackColor(s32 a, s32 b, s32 c);
void SetDrawEnv(void *a, void *b);
void SetFogFar(s32 a, s32 b);
void Settings_LoadFromGlobals(void *p);
void Text_Init(s32 a);
void Text_SetColor(s32 a);
void Text_SetFont(s32 a);
void Vram_Reset(void);
extern s32 D_800569F0;
extern u8 D_8005B538[];
extern s32 D_8005B540, D_8005B544, D_8005B548;
extern s16 D_8005B5D0;
extern s16 D_8005C370[];
extern s32 D_8005C3E8[], D_8005C460[];
extern volatile s32 D_80069794[];
extern u8 D_800937E8[], D_80098220[], D_800955D4[], D_8009512C[];
extern DEnv D_800AA960[];
extern s32 D_800AAA68, D_800AAA88;
extern void *D_80058C98;

void Frontend_Init(Front *f) {
    DEnv **s3;
    s32 val;
    void *p;
    Gfx_LoadFontAndVramImage(0xE, 0xF, 0x40);
    Text_Init(3);
    Text_SetFont(3);
    Text_SetColor(0x404040);
    Gfx_SetResolution(0x200, 0xF0);
    Gfx_SetClearColor(0, 0, 0);
    SetFogFar(5, D_8005C370[0]);
    SetBackColor(0x60, 0x60, 0x60);
    Gfx_AllocPrimBuffers(0x10400);
    D_800569F0 = 0;
    D_80058C98 = D_8005B538;
    Cam_Init(0, D_8005B538);
    D_8005B5D0 = 4;
    D_8005B540 = 0;
    D_8005B544 = 0;
    D_8005B548 = 0;
    Math_SetIdentityMatrix(D_8005B538 + 0x58);
    Vram_Reset();
    do { s3 = (DEnv **)&f->f34; } while (0);
    Frontend_LoadSprites(f, 0x131);
    f->f0 = D_80098220;
    f->f4 = D_800955D4;
    f->fC = D_8009512C;
    f->f18 = -1;
    f->f10 = D_800937E8;
    f->f24 = 0;
    f->f20 = 0;
    f->f2C = D_80069794[0] + 0x708;
    p = (u8 *)D_8005C370 + 8;
    f->f3C = p;
    f->f34 = (u8 *)D_8005C370 + 0x64;
    val = D_8005C3E8[0];
    D_800AAA68 = 0;
    p = (u8 *)D_8005C370 + 0x80;
    f->f38 = (u8 *)D_8005C370 + 0xDC;
    f->f40 = p;
    f->f44 = val;
    D_800AAA88 = 0xF9FFF9FF;
    f->f48 = D_8005C460[0];
    D_800AA960[0] = *s3[2];
    D_800AA960[0].tag = 0;
    SetDrawEnv((u8 *)&D_800AA960[0] + 0x1C, &D_800AA960[0]);
    D_800AA960[1] = *s3[3];
    D_800AA960[1].tag = 0;
    SetDrawEnv((u8 *)&D_800AA960[1] + 0x1C, &D_800AA960[1]);
    Settings_LoadFromGlobals(f);
    MissionSelect_Init();
    Frontend_LoadFontAndVerify();
}
