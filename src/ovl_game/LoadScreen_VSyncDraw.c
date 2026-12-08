#include "common.h"
/** LoadScreen_VSyncDraw @ 0x800705E4 (GAME.OVL) [confirmed]
 * Passed to Gfx_SetSyncMode by LoadScreen_Start (0x8007168C). Rotates model 0x8005BD04 and draws 'Loading...'
 * (0x8004F88C), 'MISSION OBJECTIVES' (0x8004F888) with the objectives from the .BUL (0x8011D938, count
 * 0x80058E10), or 'DEATHMATCH ARENA' / demo. Ghidra does not define it.
 */

typedef struct Vec {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Vec;

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Matrix {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} Matrix;

typedef struct Part {
    u8 pad00[0x24];
    s32 scale;
    u8 pad28[4];
} Part;

typedef struct Parts {
    s32 head;
    Part *list;
    u8 pad08[0xE];
    s16 count;
} Parts;

typedef struct Ship {
    Parts *parts;
    u8 pad04[0x10];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xEC];
    Matrix mat;
    u8 pad12C[0x2C];
    s16 f158;
    s16 f15A;
} Ship;

typedef struct LoadScreen {
    s32 pos[3];
    s32 pad0C;
    Matrix mat;
    s32 dir[4];
    s32 cam[4];
    Matrix view;
    u8 pad70[0x14];
    Ship *ship;
    s16 trk;
    s16 f8A;
    s16 f8C;
    s16 f8E;
    u8 pad90[0x35A0];
    s32 fade[3];
    u8 pad363C[0xC];
    s16 line;
    s16 chars;
    s16 f364C;
    s16 f364E;
    s16 shot;
    s16 timer;
    s16 tick;
    s16 f3656;
    u16 rndA;
    u16 rndB;
    u8 offA;
    u8 pad365D;
    u8 offB;
    u8 pad365F;
    s16 mode;
    s16 speed;
} LoadScreen;

typedef struct Camera {
    u8 pad00[8];
    Vec3 pos;
    u8 pad14[4];
    Vec3 prev;
    u8 pad24[0x34];
    Matrix mat;
} Camera;

void ApplyMatrixLV(void *, void *, void *);
void Cam_Update(void *);
void Color_StepFade(void *);
void Gfx_BeginFrame(void);
void Gfx_SubmitLoadScreenFrame(void);
void LoadScreen_DrawSky(void);
void LoadScreen_NextShot(void);
void Math_CopyMatrixRot(void *, void *);
void Math_LookAtMatrix(void *, void *, void *);
void Math_RotateMatrixY(void *, void *, s32);
void Math_RotateMatrixYXZ(void *, s32, s32, s32);
void Math_SetIdentityMatrix(void *);
void Obj_DrawEngineMeshes(void);
void Obj_DrawModel(Ship *);
void Stars_Draw(void);
void Text_Draw(char *, s32, s32);
void Text_DrawCentered(char *, s32);
s16 Text_GetWidth(char *);
void Text_SetColor(s32);
void Text_SetFont(s32);
s32 rcos(s32);
s32 rsin(s32);
s32 strlen(char *);

extern char *D_8004F888;
extern char *D_8004F88C;
extern char *D_8004F8D0;
extern char *D_8004F920;
extern s32 D_80056988;
extern LoadScreen *D_80056B88;
extern s16 D_80058DF8[];
extern s16 D_80058E10;
extern char D_80059AD8[];
extern Camera D_8005B538;
extern s32 D_8005BCFC;
extern s32 D_8005BD00;
extern s32 D_8005BD04;
extern s16 D_8005C372;
extern s32 D_80115E08;
extern char D_8011D938[][48];

void LoadScreen_VSyncDraw(void) {
    Vec diff;
    Vec up;
    Vec offset;
    Vec target;
    s16 i;
    s16 y;
    s16 k;

    if (D_80115E08 != 0 || D_80056B88->f8E != 0) {
        return;
    }
    if (D_80056B88->f8A == 0) {
        D_80115E08 = 1;
        Gfx_BeginFrame();
        {
            LoadScreen *s = D_80056B88;
            s->tick++;
            if (s->mode != 1) {
                if (--s->timer == 0) {
                    LoadScreen_NextShot();
                }
            }
        }
        switch (D_80056B88->shot) {
        case 6:
            target.x = 0;
            target.y = -1000;
            target.z = 0;
            Math_RotateMatrixY(&D_80056B88->mat, &D_80056B88->mat, 20);
            Math_SetIdentityMatrix(&D_80056B88->view);
            ApplyMatrixLV(&D_80056B88->view, D_80056B88->cam, &offset);
            break;
        case 0: {
            s32 step;
            s32 t;
            target.x = 0;
            target.y = -1000;
            target.z = 0;
            Math_RotateMatrixY(&D_80056B88->mat, &D_80056B88->view, D_80056B88->f8C);
            D_80056B88->f8C += 10;
            ApplyMatrixLV(&D_80056B88->view, D_80056B88->cam, &offset);
            t = 60 - D_80056B88->timer;
            step = 20;
            offset.y -= t * step;
            break;
        }
        case 1: {
            LoadScreen *s = D_80056B88;
            target.x = 0;
            target.y = -400;
            target.z = 0;
            offset.x = 0;
            offset.y = -400;
            offset.z = 0;
            switch (s->rndA & 3) {
            case 0:
                offset.x = s->cam[0];
                break;
            case 1:
                offset.x = -s->cam[0];
                break;
            case 2:
                offset.z = s->cam[0];
                break;
            case 3:
                offset.z = -s->cam[0];
                break;
            }
            break;
        }
        case 2: {
            LoadScreen *s = D_80056B88;
            offset.x = (60 - s->timer) * ((s->rndA & 0x3F) - 32);
            offset.y = -s->cam[0];
            offset.z = (60 - s->timer) * ((s->rndB & 0x3F) - 32);
            target.x = offset.x + s->offA - 128;
            target.y = offset.y + 1000;
            target.z = offset.z + s->offB - 128;
            break;
        }
        case 4:
            target.x = 0;
            target.y = -500;
            target.z = 0;
            Math_RotateMatrixY(&D_80056B88->mat, &D_80056B88->view, D_80056B88->f8C);
            D_80056B88->f8C += 2;
            ApplyMatrixLV(&D_80056B88->view, D_80056B88->cam, &offset);
            offset.y = 1100;
            break;
        case 3:
            target.x = 0;
            target.y = -500;
            target.z = 0;
            Math_RotateMatrixY(&D_80056B88->mat, &D_80056B88->view, D_80056B88->f8C);
            D_80056B88->f8C += 3;
            ApplyMatrixLV(&D_80056B88->view, D_80056B88->cam, &offset);
            offset.y = -2100;
            break;
        }
        {
            LoadScreen *s;
            D_8005B538.prev.x = D_8005B538.pos.x;
            D_8005B538.prev.y = D_8005B538.pos.y;
            D_8005B538.prev.z = D_8005B538.pos.z;
            diff.x = target.x - offset.x;
            diff.y = target.y - offset.y;
            diff.z = target.z - offset.z;
            s = D_80056B88;
            D_8005B538.pos.x = s->pos[0] + offset.x;
            D_8005B538.pos.y = s->pos[1] + offset.y;
            D_8005B538.pos.z = s->pos[2] + offset.z;
            up.x = -s->mat.m[0][1];
            up.y = -s->mat.m[1][1];
            up.z = -s->mat.m[2][1];
        }
        Math_LookAtMatrix(&diff, &up, &D_8005B538.mat);
        Cam_Update(&D_8005B538);
        if (D_80058DF8[1] != 0 && D_80056B88->mode == 1) {
            D_80056988 = 1;
        } else {
            D_80056988 = 0;
        }
        Math_CopyMatrixRot(&D_80056B88->mat, &D_80056B88->ship->mat);
        {
            LoadScreen *s = D_80056B88;
            s->ship->x = s->pos[0];
            s->ship->z = s->pos[2];
            if (s->mode != 1) {
                s32 roll;
                D_80056B88->ship->y = D_80056B88->pos[1] + (rsin(s->tick << 5) >> 5);
                roll = -rsin(D_80056B88->tick << 5) >> 7;
                Math_RotateMatrixYXZ(&D_80056B88->ship->mat, 0, roll, rcos(D_80056B88->tick << 5) >> 7);
            } else {
                s->ship->y = s->pos[1];
            }
        }
        if (D_8005BD04 == 0x24) {
            LoadScreen *s = D_80056B88;
            s->ship->f158 = 10;
            s->ship->f15A = 2;
        }
        Obj_DrawModel(D_80056B88->ship);
        {
            LoadScreen *s = D_80056B88;
            k = 0;
            if (s->ship->parts->count > 0) do {
                s->ship->parts->list[k].scale *= 2;
            } while (++k < s->ship->parts->count);
        }
        Obj_DrawEngineMeshes();
        {
            LoadScreen *s = D_80056B88;
            s->pos[0] += (s->mat.m[0][2] * s->speed) >> 12;
            s->pos[1] += (s->mat.m[1][2] * s->speed) >> 12;
            s->pos[2] += (s->mat.m[2][2] * s->speed) >> 12;
        }
        if (D_80058DF8[1] != 0) {
            Text_SetFont(2);
            Color_StepFade(D_80056B88->fade);
            {
                LoadScreen *s = D_80056B88;
                Text_SetColor((s->fade[0] >> 8) + ((s->fade[1] >> 8) << 8) + ((s->fade[2] >> 8) << 16));
            }
            Text_DrawCentered(D_8004F88C, (D_8005C372 << 4) + 0xA9);
            Text_SetFont(2);
            if (D_8005BD00 != 0) {
                Text_DrawCentered(D_8004F8D0, 8);
            } else if (D_8005BCFC != 0) {
                Text_DrawCentered(D_8004F920, 8);
            } else if (D_80058E10 != 0) {
                Text_DrawCentered(D_8004F888, 8);
                Text_SetFont(0x72);
                Text_SetColor(0xFFFFFF);
                y = 0x18;
                i = 0;
                do {
                    if (i == D_80056B88->line) {
                        char *str = D_8011D938[i];
                        char *buf;
                        s16 x = 0xA0 - (Text_GetWidth(str) >> 1);
                        s16 j;
                        s16 len;
                        buf = D_80059AD8;
                        for (j = 0; j < D_80056B88->chars; j++) {
                            buf[j] = D_8011D938[i][j];
                        }
                        buf[D_80056B88->chars] = 0;
                        Text_Draw(buf, x, y);
                        D_80056B88->chars++;
                        len = strlen(D_8011D938[i]);
                        if (D_80056B88->chars >= len) {
                            D_80056B88->line++;
                            D_80056B88->chars = 0;
                        }
                        break;
                    }
                    Text_DrawCentered(D_8011D938[i], y);
                    y += 8;
                } while (++i < D_80058E10);
            }
        }
    } else {
        Stars_Draw();
        if (D_80056B88->mode != 1) {
            LoadScreen_DrawSky();
        }
        Gfx_SubmitLoadScreenFrame();
    }
    D_80115E08 = 0;
    D_80056B88->f8A ^= 1;
}
