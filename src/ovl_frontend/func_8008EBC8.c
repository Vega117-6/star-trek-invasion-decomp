/** Databank_DrawEntry @ 0x8008EBC8 (FRONTEND.OVL) [confirmed]
 * Draws the databank entry model: automatic or manual rotation with arrows/L1/L2/R2 ('Interactive Mode', 'Use
 * Controller To Rotate View'), text and 'Unlocked %s %d/%d'
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct Row { s32 v; u8 pad[32]; } Row;
typedef struct RowH { u16 v; u8 pad[34]; } RowH;

extern s32 D_8005B538[];
extern s32 D_800AFAC8;
extern s32 D_800AFAD0;
extern s32 D_80056BC0;
extern s32 D_800AFAC0;
extern s32 D_800AFAC4;
extern MATRIX D_800AFAD8;
extern s32 D_80099748;
extern s32 D_800AFB20;
extern Row D_80098918[], D_8009891C[];
extern RowH D_80098934[];
extern s32 D_800AAAA0;
extern s32 D_80056964;
extern s32 D_800569BC;
extern s32 D_80056994;
extern s32 D_80056AF4;
extern s32 D_8009890C;
extern s32 D_80098910;
extern char *D_800988F4, *D_800988F8, *D_800988FC;
extern char D_80075CF0[], D_80075CF4[], D_80075D00[], D_80075D04[];
extern s32 D_8009974C;
extern s32 D_80099750;
extern s32 D_800AAB08;
extern s32 D_800AAB0C;
extern s32 D_800AAAD4;
extern s32 D_80098730;
extern s32 D_800AFAF8;
extern s32 D_800AFA80;

void Cam_Update(void *);
void Math_SetIdentityMatrix(MATRIX *);
void Math_RotateMatrixX(MATRIX *, MATRIX *, s32);
void Math_RotateMatrixY(MATRIX *, MATRIX *, s32);
void Math_RotateMatrixZ(MATRIX *, MATRIX *, s32);
void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void Math_OrthonormalizeMatrix(MATRIX *);
void Databank_UpdateAutoRotation(void);
s32 Gfx_ScaleColor(s32, s32);
int rand(void);
s32 Math_RandRange(s32, s32);
void Model_DrawAt(s32, VECTOR *, MATRIX *, s32, s32, s32, s32);
s32 rcos(s32);
void ApplyMatrixLV(MATRIX *, VECTOR *, VECTOR *);
void Math_ShiftMatrixRot(MATRIX *, MATRIX *, s32);
void Text_SetColor(s32);
int sprintf(char *, const char *, ...);
s32 Text_GetWidth(char *);
void Text_Draw(char *, s32, s32);
void Text_DrawScrolling(s32);

void Databank_DrawEntry(void) {
    VECTOR pos;
    VECTOR v;
    MATRIX m2;
    char buf[104];
    MATRIX m;
    s32 scale;
    s32 flags;
    s32 noLight;
    s32 moved;
    s32 i;
    s32 angle;
    s32 fade;
    s32 color;
    s32 x;

    Cam_Update(D_8005B538);
    if (D_800AFAC8 != 0) {
        if (D_800AFAD0 != 0) {
            Math_SetIdentityMatrix(&m);
            moved = 0;
            if (D_80056BC0 & 0x80) {
                Math_RotateMatrixY(&m, &m, -D_800AFAC0 * 3);
                moved = 1;
            }
            if (D_80056BC0 & 0x20) {
                Math_RotateMatrixY(&m, &m, D_800AFAC0 * 3);
                moved = 1;
            }
            if (D_80056BC0 & 0x10) {
                Math_RotateMatrixX(&m, &m, -D_800AFAC0 * 3);
                moved = 1;
            }
            if (D_80056BC0 & 0x40) {
                Math_RotateMatrixX(&m, &m, D_800AFAC0 * 3);
                moved = 1;
            }
            if (D_80056BC0 & 0x400) {
                Math_RotateMatrixZ(&m, &m, D_800AFAC0 * 3);
                moved = 1;
            }
            if (D_80056BC0 & 0x100) {
                Math_RotateMatrixZ(&m, &m, -D_800AFAC0 * 3);
                moved = 1;
            }
            if (moved) {
                MulMatrix0(&m, &D_800AFAD8, &D_800AFAD8);
                Math_OrthonormalizeMatrix(&D_800AFAD8);
            }
            if (D_80056BC0 & 0x200) {
                D_800AFB20 -= D_800AFAC4;
                if (D_800AFB20 < D_8009891C[D_80099748].v) {
                    D_800AFB20 = D_8009891C[D_80099748].v;
                }
            }
            if (D_80056BC0 & 0x800) {
                D_800AFB20 += D_800AFAC4;
                if (D_800AFB20 > 0x2000) {
                    D_800AFB20 = 0x2000;
                }
            }
            scale = (D_800AFB20 * D_80098918[D_80099748].v) >> 12;
        } else {
            Databank_UpdateAutoRotation();
            scale = D_80098918[D_80099748].v;
        }
        if (D_80098934[D_80099748].v & 0x80) {
            scale = scale * 15500 / 8192;
        }
        pos.vx = scale * 3000 / 10000;
        pos.vy = scale / 10;
        pos.vz = scale;
        flags = D_80098934[D_80099748].v;
        if (flags & 4) {
            noLight = 1;
        } else {
            noLight = 0;
        }
        if (flags & 0x10) {
            fade = D_800AAAA0; if (fade < 0) { fade = 0; i = 0; };
            D_80056964 = Gfx_ScaleColor(0x3030FF, fade << 4);
        } else if (flags & 0x20) {
            fade = D_800AAAA0; if (fade < 0) { fade = 0; i = 0; };
            D_80056964 = Gfx_ScaleColor(0xFF3030, fade << 4);
        }
        if (D_80098934[D_80099748].v & 0x40) {
            rand();
            rand();
            rand();
            D_80056994 = Math_RandRange(-60, 60) + 650;
            D_80056AF4 = D_800569BC << 6;
        }
        Model_DrawAt(D_8009890C, &pos, &D_800AFAD8, 0, 0, noLight, 1);
        if (D_80098910 != -1) {
            for (i = 0; i < 3; i++) {
                s32 t;
                s32 spin;
                v.vx = 0;
                v.vy = 0;
                t = D_800569BC << 4;
                spin = t & 0x1000;
                if (spin) {
                    v.vz = (rcos(t) >> 2) + 5000;
                } else {
                    v.vz = 0x1788;
                }
                Math_SetIdentityMatrix(&m2);
                if (spin) {
                    Math_RotateMatrixY(&m2, &m2, (i << 12) / 3);
                } else {
                    Math_RotateMatrixY(&m2, &m2, (i << 12) / 3 + ((D_800569BC << 4) & 0xFFF));
                }
                MulMatrix0(&D_800AFAD8, &m2, &m2);
                ApplyMatrixLV(&m2, &v, &v);
                v.vx += pos.vx;
                v.vy += pos.vy;
                v.vz += pos.vz;
                Math_ShiftMatrixRot(&m2, &m2, 1);
                Model_DrawAt(D_80098910, &v, &m2, 0, 0, noLight, 1);
            }
        }
        D_80056964 = 0;
        D_80056994 = 0;
    }
    if (D_800AFAD0 != 0) {
        if (D_800569BC % 15 < 8) {
            Text_SetColor(0x325A78);
            sprintf(buf, D_80075CF0, D_800988F4);
            Text_Draw(buf, D_8009974C + (0x1E0 - D_8009974C) / 2 - Text_GetWidth(buf) / 2, D_80099750);
        }
        Text_SetColor(0x605068);
        sprintf(buf, D_80075CF0, D_800988F8);
        Text_Draw(buf, D_8009974C + (0x1E0 - D_8009974C) / 2 - Text_GetWidth(buf) / 2, 200);
        sprintf(buf, D_80075CF0, D_800988FC);
        Text_Draw(buf, D_8009974C + (0x1E0 - D_8009974C) / 2 - Text_GetWidth(buf) / 2, 215);
    } else {
        D_800AAB08 = D_8009974C;
        D_800AAB0C = D_80099750;
        if (D_800AAAD4 == 2 && D_800AFAC8 != 0) {
            fade = D_800AAAA0; if (fade < 0) { fade = 0; i = 0; };
            Text_DrawScrolling(Gfx_ScaleColor(0x325A78, fade << 4));
        } else {
            Text_DrawScrolling(0x325A78);
        }
        if (D_800AAAD4 == 2) {
            goto scaled_605068;
        }
        if (D_800AAAD4 == 0) {
        scaled_605068:
            fade = D_800AAAA0; if (fade < 0) { fade = 0; i = 0; };
            Text_SetColor(Gfx_ScaleColor(0x605068, fade << 4));
        } else {
            Text_SetColor(0x605068);
        }
        sprintf(buf, D_80075CF4, D_80098730, D_800AFAF8, D_800AFA80);
        Text_Draw(buf, D_8009974C + (0x1E0 - D_8009974C) / 2 - Text_GetWidth(buf) / 2, 0xC3);
        sprintf(buf, D_80075CF0, D_800988F4);
        x = D_8009974C + (0x1E0 - D_8009974C) / 2 - Text_GetWidth(buf) / 2;
        Text_Draw(buf, x + 13, 0xD2);
        if (D_800AAAD4 == 2) {
            goto scaled_808080;
        }
        if (D_800AAAD4 == 0) {
        scaled_808080:
            fade = D_800AAAA0; if (fade < 0) { fade = 0; i = 0; };
            Text_SetColor(Gfx_ScaleColor(0x808080, fade << 4));
        } else {
            Text_SetColor(0x808080);
        }
        Text_Draw(D_80075D00, x - 13, 0xD1);
        sprintf(buf, D_80075D04, 0x81);
        Text_Draw(buf, 0xE6, 0xC2);
        sprintf(buf, D_80075D04, 0x82);
        Text_Draw(buf, 0x1E0, 0xC2);
        Text_SetColor(0x605068);
    }
}
