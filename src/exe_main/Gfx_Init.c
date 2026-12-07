/** Gfx_Init @ 0x800296CC (SLUS_009.24) [confirmed]
 * Gfx_Init(width, height, H): writes 0x8005C368/36C (resolution), 0x8005C36A/36E (centre = half), 0x8005C370
 * (H), clears the letterbox border 0x8005C48A and copies 0x8005BD50/52 into 0x8005C480/82; then InitGeom,
 * Gfx_InitDoubleBuffer, SetGeomOffset(centre), SetGeomScreen(H), Light_InitDefaults; called from main,
 * Frontend_Main, Gfx_SetResolution.
 */
#include "common.h"

void InitGeom(void);
void Gfx_InitDoubleBuffer(void);
void SetGeomOffset(s32, s32);
void SetGeomScreen(s32);
void Light_InitDefaults(void);
extern u16 D_8005BD50;
extern u16 D_8005BD52;
extern s16 D_8005C368;
extern s16 D_8005C36A;
extern s16 D_8005C36C;
extern s16 D_8005C36E;
extern s16 D_8005C370;
extern u16 D_8005C480;
extern u16 D_8005C482;
extern s16 D_8005C48A;

void Gfx_Init(s32 width, s32 height, s32 projection) {
    D_8005C368 = width;
    D_8005C36A = width / 2;
    D_8005C36C = height;
    D_8005C36E = height / 2;
    D_8005C370 = projection;
    D_8005C48A = 0;
    D_8005C480 = D_8005BD50;
    D_8005C482 = D_8005BD52;
    InitGeom();
    Gfx_InitDoubleBuffer();
    SetGeomOffset(D_8005C36A, D_8005C36E);
    SetGeomScreen(D_8005C370);
    Light_InitDefaults();
}
