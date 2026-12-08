#include "common.h"
/** MissionSelect_Update @ 0x8008B7DC (FRONTEND.OVL) [confirmed]
 * Frame of screen 1: left/right changes mission 0x800ABF4C among the unlocked ones, X launches (music res
 * 0x472), prints 'Insert Controller' for Dual Play, mission name, 'Cheats On', 'Completed'; returns 1 when the
 * launch is finished
 */

typedef struct CamLike {
    u8 pad0[8];
    s32 x8;
    s32 xC;
    s32 x10;
} CamLike;

typedef struct XaInfo {
    u8 pad0[0xE];
    u16 xE;
} XaInfo;

typedef struct MenuState {
    u8 pad0[0x10];
    XaInfo *info;
    u8 pad1[0x10];
    s32 x24;
    u8 pad2[8];
    s32 x30;
} MenuState;

typedef struct MissionName {
    char *name;
    s32 textIndex;
} MissionName;

typedef struct SpriteEntry {
    u8 pad0[4];
    s16 w;
    u8 pad1[10];
} SpriteEntry;

extern u8 *volatile D_800ABF48;
extern s32 D_800ABF40;
extern s32 D_80056BC0;
extern s32 D_800AF514, D_800AF518, D_800AF51C, D_800AF510, D_800AF614;
extern s16 D_8005BD8C;
extern s32 D_800AF610;
extern s32 D_800ABF4C[];
extern s32 D_800569BC;
extern s32 D_800ABF54;
extern s32 D_800AF570[];
extern s32 D_800AF578;
extern s32 D_800AF60C;
extern s32 D_800AF534, D_800AF5A8;
extern s16 D_80056B90;
extern char *D_80098510;
extern char D_80074C18[], D_80074C20[], D_80074C28[], D_80074C30[];
extern s16 D_8005C36A[];
extern char *D_80098900;
extern s32 D_80098904, D_80098908;
extern u8 *D_80056B68;
extern s32 D_800983B0, D_800983B4, D_800983BC;
extern MissionName D_80098298[];
extern char *D_80098460[];
extern s8 D_8005BBE8[];
extern char *D_800984EC;
extern char *D_800984F0;
extern s32 D_8005BD6C, D_8005BD70;
extern s32 D_800AF54C[];
extern s32 D_80056968, D_8005697C, D_80056964;

void Cam_Update(void *cam);
void Light_SetDirection(s32 i, s32 *v);
void SetBackColor(s32 r, s32 g, s32 b);
void Light_SetColor(s32 i, s32 r, s32 g, s32 b);
void Math_SetIdentityMatrix(s32 *m);
void Math_RotateMatrixYXZ(s32 *m, s32 x, s32 y, s32 z);
void StarMap_DrawBackground(s32 *m);
void Cheat_CheckCodeInput(s32 buttons);
void Fx_UpdateScreenFlash(void);
s32 MissionSelect_FindNextUnlocked(void);
s32 MissionSelect_FindPrevUnlocked(void);
void Snd_Play(s32 id, s32 vol);
void Cd_Cancel(s32 h);
s32 Xa_Play(s32 a, s32 b, s32 c, s32 d, s32 e);
void StarMap_DrawMissionRegions(void);
s32 sprintf(char *buf, char *fmt, ...);
s32 Text_GetWidth(char *s);
void Text_Draw(char *s, s32 x, s32 y);
void Gfx_AddSprite(void *spr, s32 x, s32 y, s32 color, s32 a, s32 b);
void strcpy(char *d, char *s);
void Text_SetFont(s32 f);
void Text_SetColor(s32 c);
void MissionSelect_DrawMedals(s32 x, s32 y);
void Math_ScaleMatrixRot(s32 *m, s32 *o, s32 s);
void Model_DrawAt(s32 model, void *p, s32 *m, s32 a, s32 b, s32 c, s32 d);
void MissionSelect_DrawShipModel(void);
void Math_RotateMatrixX(s32 *m, s32 *o, s32 a);
void StarMap_DrawSphere(s32 *m);

s32 MissionSelect_Update(MenuState *menu) {
    s32 buttons;
    s32 result;
    s32 mat[8];
    s32 dir[3];
    s32 x;
    s32 step;
    s32 *cur;
    s8 *p;
    s8 *buf;
    s32 flags, tmp;
    SpriteEntry *spr;
    s32 n, bit, tx;

    buttons = D_80056BC0;
    *(s32 *)(D_800ABF48 + 8) = 0;
    *(s32 *)(D_800ABF48 + 0xC) = 0;
    *(s32 *)(D_800ABF48 + 0x10) = 0;
    D_800ABF40 = 1;
    Cam_Update(D_800ABF48);
    result = 0;
    dir[0] = 0x320;
    dir[1] = 0;
    dir[2] = -0x5AA;
    Light_SetDirection(0, dir);
    SetBackColor(0x40, 0x40, 0x40);
    Light_SetColor(0, 0x80, 0x80, 0x80);
    Light_SetColor(1, 0, 0, 0);
    Light_SetColor(2, 0, 0, 0);
    Math_SetIdentityMatrix(mat);
    Math_RotateMatrixYXZ(mat, D_800AF514 >> 8, D_800AF518 >> 8, D_800AF51C >> 8);
    StarMap_DrawBackground(mat);
    if (D_8005BD8C == 0) {
        Cheat_CheckCodeInput(buttons);
    }
    Fx_UpdateScreenFlash();
    if (D_800AF610 == 0) {
        if ((buttons & 0x20) && *(s32 *)((u8 *)&D_800ABF48 + 4) < 0x22) {
            step = MissionSelect_FindNextUnlocked();
            if (step != 0 && D_800569BC - D_800ABF54 >= 5) {
                D_800ABF54 = D_800569BC;
                *(s32 *)((u8 *)&D_800ABF48 + 4) = *(s32 *)((u8 *)&D_800ABF48 + 4) + step;
                Snd_Play(0xBC, 0xF);
            }
        }
        if (buttons & 0x80) {
            if (D_800ABF4C[0] > 0) {
                step = MissionSelect_FindPrevUnlocked();
                if (step != 0 && D_800569BC - D_800ABF54 >= 5) {
                    D_800ABF54 = D_800569BC;
                    D_800ABF4C[0] = D_800ABF4C[0] + step;
                    Snd_Play(0xBC, 0xF);
                }
            }
        }
        if ((buttons & 0x4000) && D_800AF570[0] == 3 && D_800AF60C >= 0x10) {
            if (D_800ABF4C[0] < 0x1E || menu->x30 != 0) {
                D_800AF570[0] = 4;
                D_800AF578 = 0xF;
                D_800AF610 = 1;
                Snd_Play(0xD5, 0xF);
                if (menu->x24 != 0) {
                    Cd_Cancel(menu->x24);
                }
                menu->x24 = Xa_Play(0x472, menu->info->xE, 0, 1, 0);
            }
        }
    }
    if (D_800AF534 != 0 && D_800AF5A8 != 0) {
        StarMap_DrawMissionRegions();
    }
    if (D_800AF570[0] == 5) {
        result = 1;
    }
    if (D_80056B90 == 0) {
        D_800ABF40 = 0;
        if ((D_800569BC & 0xF) < 7) {
            char buf[40];
            sprintf(buf, D_80074C18, D_80098510);
            tx = D_8005C36A[0] - (Text_GetWidth(buf) >> 1);
            Text_Draw(buf, tx + 0x23, 0xB4);
            tx = D_8005C36A[0] - (Text_GetWidth(D_80098900) >> 1);
            Text_Draw(D_80098900, tx + 0x23, 0xC3);
            sprintf(buf, D_80074C20, D_80098904, D_80098908);
            tx = D_8005C36A[0] - (Text_GetWidth(buf) >> 1);
            Text_Draw(buf, tx + 0x23, 0xD2);
        }
    }
    if (D_800ABF4C[0] + 0xDA >= 0xF8) {
        Gfx_AddSprite(D_80056B68 + 0x20, 0x66, 0x2C, D_800983B0, 0, 0);
        if ((x = 0xAF, menu->x30 == 0) && D_800ABF40 != 0) {
            D_800ABF40 = 0;
            if ((D_800569BC & 0xF) < 7) {
                char buf2[40];
                sprintf(buf2, D_80074C28, D_80098510);
                tx = D_8005C36A[0] - (Text_GetWidth(buf2) >> 1);
            Text_Draw(buf2, tx + 0x23, 0xB4);
                tx = D_8005C36A[0] - (Text_GetWidth(D_80098900) >> 1);
            Text_Draw(D_80098900, tx + 0x23, 0xC3);
                sprintf(buf2, D_80074C30, D_80098904, D_80098908);
                tx = D_8005C36A[0] - (Text_GetWidth(buf2) >> 1);
            Text_Draw(buf2, tx + 0x23, 0xD2);
            }
        }
    } else {
        Gfx_AddSprite(D_80056B68 + 0x10, 0x66, 0x2C, D_800983B0, 0, 0);
        x = 0xD6;
    }
    spr = (SpriteEntry *)D_8005BBE8;
    buf = (s8 *)spr;
    strcpy((char *)buf, D_80098298[D_800ABF4C[0]].name);
    if (buf[0] != 0) {
        p = buf;
        do {
            s32 c = *p;
            
            flags = c - 0x30;
            if (c >= 0x41) { flags = c - 0x37; }
            spr = (SpriteEntry *)((flags * 16 + 0x730) + D_80056B68);
            Gfx_AddSprite(spr, x, 0x2C, D_800983B0, 0, 0);
            p++;
            tmp = x + 1;
            x = tmp + spr->w * 4;
        } while (*p != 0);
    }
    Text_SetFont(3);
    Text_SetColor(D_800983B4);
    Text_Draw(D_80098460[D_80098298[D_800ABF4C[0]].textIndex], 0x66, 0x3C);
    if (D_8005BD8C != 0) {
        Text_Draw(D_800984EC, 0x66, 0x48);
    }
    n = D_800ABF4C[0];
    if (n < 0x1E) {
        bit = 1; bit <<= n;
        step = D_8005BD6C;
        step &= bit;
        if (step) {
            Text_Draw(D_800984F0, 0x18C, 0x3C);
        }
    } else {
        n -= 0x1E;
        step = 1; step <<= n;
        bit = D_8005BD70;
        bit &= step;
        if (bit) {
            Text_Draw(D_800984F0, 0x18C, 0x3C);
        }
    }
    MissionSelect_DrawMedals(0x174, 0x27);
    cur = D_800AF54C;
    if (*cur != 0) {
        D_80056968 = 0x384;
        D_8005697C = 1;
        D_80056964 = D_800AF614;
        Math_SetIdentityMatrix(mat);
        Math_RotateMatrixYXZ(mat, D_800AF514 >> 8, D_800AF518 >> 8, D_800AF51C >> 8);
        Math_ScaleMatrixRot(mat, mat, D_800AF510);
        Model_DrawAt(*cur, cur - 5, mat, 0, 1, 0, 1);
        D_80056964 = 0;
        D_80056968 = 0;
        D_8005697C = 0;
    }
    MissionSelect_DrawShipModel();
    Math_SetIdentityMatrix(mat);
    Math_RotateMatrixYXZ(mat, D_800AF514 >> 8, D_800AF518 >> 8, D_800AF51C >> 8);
    Math_RotateMatrixX(mat, mat, D_800983BC);
    StarMap_DrawSphere(mat);
    return result;
}
