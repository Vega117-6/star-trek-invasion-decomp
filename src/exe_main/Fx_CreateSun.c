/** Fx_CreateSun @ 0x800244C8 (SLUS_009.24) [confirmed]
 * creates a sun (max 3: if 0x800569A4<3), Mem_Alloc(0x374) into 0x8005BBC0[n]: normalised direction at +0x298
 * (shorts); 4 rings of 17 points of 8 bytes (offsets 0, 0x88, 0x110, 0x198; radii size/2*0x28, 0x50, 0x7d, 0xb9
 * >>12, y corrected for aspect with 0x8005C36C/0x8005C368); 22 radius points at +0x240 (angle step 0xBA);
 * size/15 at +0x36E; flag +0x364 (param_5); +0x366 = 0 or 2 (param_6, ring mode); +0x36C = type param_1; colours
 * in BGR: type 0 yellow-orange (+0x224=0x21DCFF, +0x234=0x092EA5, +0x230=0xFFFFFF), type !=0 blue
 * (+0x224=0xDFCA74, +0x234=0x933B05, +0x230=0xFFAAAA); then Light_SetDirection/Light_SetColor on light n
 * (param_4 = light colour); only caller Script_Cmd_SetLight; the old note 'white/blue or pinkish' is imprecise.
 */
#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} SunPoint;

typedef struct {
    SunPoint ring0[17];         /* 0x000 */
    SunPoint ring1[17];         /* 0x088 */
    SunPoint ring2[17];         /* 0x110 */
    SunPoint ring3[17];         /* 0x198 */
    u32 colorA[4];              /* 0x220 */
    u32 colorB[4];              /* 0x230 */
    s16 sc[22][2];              /* 0x240 */
    s16 dir[3];                 /* 0x298 */
    s16 pad29e;
    s16 u[2][2];                /* 0x2A0 */
    s16 w[2][2];                /* 0x2A8 */
    u8 pad2b0[0x360 - 0x2B0];
    s32 arg7;                   /* 0x360 */
    u16 arg5;                   /* 0x364 */
    s16 arg6;                   /* 0x366 */
    s16 pad368;
    s16 alpha;                  /* 0x36A */
    u16 type;                   /* 0x36C */
    s16 unitSize;               /* 0x36E */
    s16 f370;
    s16 f372;
} Sun;

extern Sun *D_8005BBC0[];
s32 D_800569A4;
extern s16 D_8005C36C;
extern s16 D_8005C368;

extern void *Mem_Alloc(s32 size);
extern void Math_NormalizeVector(s32 *src, s32 *dst);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern void Light_SetDirection(s32 index, s32 *dir);
extern void Light_SetColor(s32 index, s32 r, s32 g, s32 b);

void Fx_CreateSun(s32 type, s32 *dir, s32 size, s32 color, s32 arg5, s32 arg6, s32 arg7)
{
    s32 vec[3];
    s16 d16[3];
    s32 x, y, z;
    s32 half;
    s32 r0, r1, r2, r3, inner;
    s32 scale;
    s32 angle;
    s32 i;

    if (D_800569A4 < 3) {
        D_8005BBC0[D_800569A4] = Mem_Alloc(0x374);
        Math_NormalizeVector(dir, vec);
        x = vec[0];
        y = vec[1];
        z = vec[2];
        d16[0] = x;
        d16[1] = y;
        d16[2] = z;
        half = size >> 1;
        r0 = (half * 40) >> 12;
        r1 = (half * 80) >> 12;
        r2 = (half * 125) >> 12;
        r3 = (half * 185) >> 12;
        D_8005BBC0[D_800569A4]->unitSize = size / 15;
        scale = ((D_8005C36C + 0x32) << 8) / D_8005C368;
        inner = r0 * 15 / 16;
        D_8005BBC0[D_800569A4]->arg5 = (u16)arg5;
        angle = 0;
        for (i = 0; i < 22; i++) {
            D_8005BBC0[D_800569A4]->sc[i][0] = (inner * rsin(angle)) >> 12;
            D_8005BBC0[D_800569A4]->sc[i][1] = (inner * rcos(angle) * scale) >> 20;
            angle += 0xBA;
        }
        angle = 0;
        for (i = 0; i < 17; i++) {
            D_8005BBC0[D_800569A4]->ring0[i].x = (r0 * rsin(angle)) >> 12;
            D_8005BBC0[D_800569A4]->ring0[i].y = (r0 * rcos(angle) * scale) >> 20;
            D_8005BBC0[D_800569A4]->ring0[i].z = 0;
            D_8005BBC0[D_800569A4]->ring1[i].x = (r1 * rsin(angle)) >> 12;
            D_8005BBC0[D_800569A4]->ring1[i].y = (r1 * rcos(angle) * scale) >> 20;
            D_8005BBC0[D_800569A4]->ring1[i].z = 0;
            D_8005BBC0[D_800569A4]->ring2[i].x = (r2 * rsin(angle)) >> 12;
            D_8005BBC0[D_800569A4]->ring2[i].y = (r2 * rcos(angle) * scale) >> 20;
            D_8005BBC0[D_800569A4]->ring2[i].z = 0;
            D_8005BBC0[D_800569A4]->ring3[i].x = (r3 * rsin(angle)) >> 12;
            D_8005BBC0[D_800569A4]->ring3[i].y = (r3 * rcos(angle) * scale) >> 20;
            D_8005BBC0[D_800569A4]->ring3[i].z = 0;
            angle += 0x100;
        }
        D_8005BBC0[D_800569A4]->type = type;
        if (type == 0) {
            D_8005BBC0[D_800569A4]->alpha = 0xFF;
            D_8005BBC0[D_800569A4]->colorB[0] = 0xFFFFFF;
            D_8005BBC0[D_800569A4]->colorA[0] = 0xFFFFFF;
            D_8005BBC0[D_800569A4]->colorB[1] = 0x92EA5;
            D_8005BBC0[D_800569A4]->colorA[1] = 0x21DCFF;
            D_8005BBC0[D_800569A4]->colorB[2] = 0x40642;
            D_8005BBC0[D_800569A4]->colorA[2] = 0x33B9C;
            D_8005BBC0[D_800569A4]->colorB[3] = 0;
            D_8005BBC0[D_800569A4]->colorA[3] = 0x20443;
        } else {
            D_8005BBC0[D_800569A4]->alpha = 0xFF;
            D_8005BBC0[D_800569A4]->colorB[0] = 0xFFAAAA;
            D_8005BBC0[D_800569A4]->colorA[0] = 0xFFAAAA;
            D_8005BBC0[D_800569A4]->colorB[1] = 0x933B05;
            D_8005BBC0[D_800569A4]->colorA[1] = 0xDFCA74;
            D_8005BBC0[D_800569A4]->colorB[2] = 0x660123;
            D_8005BBC0[D_800569A4]->colorA[2] = 0x8F3906;
            D_8005BBC0[D_800569A4]->colorB[3] = 0;
            D_8005BBC0[D_800569A4]->colorA[3] = 0x600923;
        }
        for (i = 0; i < 2; i++) {
            D_8005BBC0[D_800569A4]->u[i][0] = 0;
            D_8005BBC0[D_800569A4]->u[i][1] = 0;
            D_8005BBC0[D_800569A4]->w[i][0] = 0;
            D_8005BBC0[D_800569A4]->w[i][1] = 0;
        }
        {
            s32 x;
            x = __builtin_abs(dir[0]) | __builtin_abs(dir[1]) | __builtin_abs(dir[2]);
            x >>= 14;
            while (x) x >>= 1;
        }
        D_8005BBC0[D_800569A4]->dir[0] = d16[0];
        D_8005BBC0[D_800569A4]->dir[1] = d16[1];
        D_8005BBC0[D_800569A4]->dir[2] = d16[2];
        if (arg6 != 0) {
            D_8005BBC0[D_800569A4]->arg6 = 2;
        } else {
            D_8005BBC0[D_800569A4]->arg6 = 0;
        }
        D_8005BBC0[D_800569A4]->arg7 = arg7;
        D_8005BBC0[D_800569A4]->f370 = 0;
        D_8005BBC0[D_800569A4]->f372 = 0;
        vec[0] = dir[0];
        vec[1] = dir[1];
        vec[2] = dir[2];
        Light_SetDirection(D_800569A4, vec);
        Light_SetColor(D_800569A4, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF);
        D_800569A4++;
    }
}
