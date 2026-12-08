#include "common.h"
/** Game_SetupSplitViewport @ 0x8006E850 (GAME.OVL) [confirmed]
 * For viewport 1 sets 80058dcc=1, 80058c9c=0x8011a134 and camera P2 (Cam_Update); computes origin 0x8011a160/62
 * and half-screen size per 0x8005bd64, SetDefDrawEnv and AddPrim of the drawenv in OT+0x3078; caller Game_Main
 */

typedef struct ViewDef {
    u16 w;
    s16 ox;
    u16 h;
    s16 oy;
    u8 pad[8];
} ViewDef;

typedef struct Cam {
    u8 pad[4];
    volatile s32 val;
} Cam;

extern void Cam_Update(void *, void *);
extern void SetDefDrawEnv(void *, s16, s16, s16, s16);
extern void SetDrawEnv(void *, void *);
extern void SetGeomOffset(s16, s16);
extern s32 SetSp(s32);
extern void AddPrim(s32, void *);

extern s32 D_800569B0;
extern u8 *D_80056B18;
extern s32 D_80056B1C;
extern void *volatile D_80058C9C;
extern volatile s16 D_80058DCC;
extern s16 D_8005BD64;
extern ViewDef D_8005C368[];
extern ViewDef *D_8005C468;
extern s32 D_80115ED8;
extern s32 D_8011A0F8;
extern s32 D_8011A0FC;
extern u8 D_8011A134[];
extern s16 D_8011A160;
extern u16 D_8011A162;
extern u8 *D_8011A174;
extern s32 D_8011A1B0;
extern Cam *volatile D_80058C98;

void Game_SetupSplitViewport(s32 mode) {
    D_8011A1B0 = mode;
    if (mode == 1) {
        ViewDef *cur = D_8005C468;
        Cam *cam = D_80058C98;
        s32 val = D_80115ED8;
        s32 base = *(s32 *)((u8 *)cur + 0x70);
        D_80058DCC = 1;
        D_80058C9C = D_8011A134;
        cam->val = val;
        D_80056B1C = base + 0x3080;
        Cam_Update(D_80058C98, cam);
    }
    SetGeomOffset(D_8005C368[0].ox, D_8005C368[0].oy);
    D_8011A0FC = SetSp(D_8011A0F8);
    if (D_8005C468 == &D_8005C368[1]) {
        D_8011A162 = 0;
    } else {
        D_8011A162 = 0x100;
    }
    if (D_8005BD64 != 0) {
        if (D_8011A1B0 == 0) {
            D_8011A160 = 0;
        } else {
            D_8011A160 = (s32)(D_8005C368[0].w << 16) >> 17;
        }
    } else {
        D_8011A160 = 0;
        if (D_8011A1B0 != 0) {
            D_8011A162 += (s32)(D_8005C368[0].h << 16) >> 17;
        }
    }
    D_8011A174 = D_80056B18;
    if (D_8005BD64 != 0) {
        SetDefDrawEnv(D_80056B18, D_8011A160, D_8011A162, (s32)(D_8005C368[0].w << 16) >> 17, D_8005C368[0].h);
    } else {
        SetDefDrawEnv(D_80056B18, D_8011A160, D_8011A162, D_8005C368[0].w, (s32)(D_8005C368[0].h << 16) >> 17);
    }
    D_8011A174[0x16] = D_800569B0;
    SetDrawEnv(D_8011A174 + 0x1C, D_8011A174);
    AddPrim(D_80056B1C + 0x3078, D_8011A174 + 0x1C);
    D_8011A174 += 0x5C;
    D_80056B18 = D_8011A174;
    SetSp(D_8011A0FC);
}
