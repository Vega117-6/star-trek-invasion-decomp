#include "common.h"
/** Fx_UpdateSpaceDebris @ 0x800905E0 (GAME.OVL) [confirmed]
 * Verified: for each element (n from 0x8011B7E4, 0x4C bytes) orients the matrix toward camera
 * (Math_LookAtMatrix), adds velocity, distance d from camera: d<30000 not drawn, 30000..75000 fade-in (factor
 * (d-30000)*4096/45000), 75000..125000 full color, 125000..210000 fade-out ((210000-d)*4096/85000),
 * 210000..250000 not drawn; beyond 250000, if counter +0x46 is 0, repositions at 250000 from camera in random
 * direction (LFSR 0x8005695C) and sets counter Rand(30,60); drawn with Model_DrawAt(model +0x4A, pos, matrix,
 * variant +0x48,0,1,0) with DAT_80056994=0x125, DAT_8005697C=1, DAT_80056AF4=DAT_800569BC<<6,
 * DAT_80056964=color. Called by Game_Main every frame.
 */

typedef struct Camera {
    s32 pad[2];
    s32 x;
    s32 y;
    s32 z;
} Camera;

typedef struct Debris {
    s32 x;
    s32 y;
    s32 z;
    s32 pad0C;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad1C;
    u8 matrix[0x20];
    s16 red;
    s16 green;
    s16 blue;
    s16 timer;
    s16 flags;
    s16 model;
} Debris;

s32 Gfx_ScaleColor(s32 color, s32 scale);
#define CAM (*(Camera * volatile *)&g_CurrentCamera)
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
void Math_LookAtMatrix(s32 *eye, s32 *up, void *out);
void Math_NormalizeVector(s32 *in, s32 *out);
s16 Math_RandRange(s32 lo, s32 hi);
void Model_DrawAt(s16 model, void *pos, void *matrix, s16 flags, s32 a, s32 b, s32 c);

extern s32 D_80056964;
extern s32 D_8005697C;
extern s32 D_80056994;
extern s32 D_80056AF4;
extern Debris *D_8011B7E0;
extern s32 D_8011B7E4;
extern Camera *g_CurrentCamera;
extern s32 g_FrameCounter;
extern s32 g_RandomSeed;

void Fx_UpdateSpaceDebris(void) {
    s32 look[3];
    s32 up[3];
    Debris *d;
    s32 i;
    s32 dist;
    s32 color;
    s32 n;
    s32 limit;
    s32 unused[2];

    d = D_8011B7E0;
    i = 0;
    if (D_8011B7E4 > 0) {
    limit = 0x33450;
    do {
        if (d->timer != 0) {
            d->timer--;
        }
        look[0] = g_CurrentCamera->x - d->x;
        look[1] = g_CurrentCamera->y - d->y;
        look[2] = g_CurrentCamera->z - d->z;
        up[0] = 0;
        up[1] = 0xFFF;
        up[2] = 0;
        Math_LookAtMatrix(look, up, d->matrix);
        W(d, 0) = d->x + d->vx;
        W(d, 4) = d->y + d->vy;
        W(d, 8) = d->z + d->vz;
        dist = Math_ApproxDistance3(g_CurrentCamera->x - d->x, g_CurrentCamera->y - d->y,
                                    g_CurrentCamera->z - d->z);
        if (dist > 0x3D08F) {
            if (d->timer == 0) {
                g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
                look[0] = (g_RandomSeed & 0x1FFF) - 0x1000;
                g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
                look[1] = (g_RandomSeed & 0x1FFF) - 0x1000;
                g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
                look[2] = (g_RandomSeed & 0x1FFF) - 0x1000;
                Math_NormalizeVector(look, look);
                W(d, 0) = CAM->x - ((look[0] * 0x3D090) >> 12);
                W(d, 4) = CAM->y - ((look[1] * 0x3D090) >> 12);
                W(d, 8) = CAM->z - ((look[2] * 0x3D090) >> 12);
                d->timer = Math_RandRange(0x1E, 0x3C);
            }
            color = 0;
        } else {
            if (dist > limit) {
                color = 0;
            } else {
                if (dist > 0x1E848) {
                    dist = limit - dist;
                    color = d->red + (d->green << 8) + (d->blue << 16);
                    color = Gfx_ScaleColor(color, (dist << 12) / 85000);
                } else if (dist < 0x7530) {
                    color = 0;
                } else if (dist <= 0x124F7) {
                    dist -= 0x7530;
                    color = d->red + (d->green << 8) + (d->blue << 16);
                    color = Gfx_ScaleColor(color, (dist << 12) / 45000);
                } else {
                    color = d->red + (d->green << 8) + (d->blue << 16);
                }
            }
        }
        if (color != 0) {
            D_80056994 = 0x125;
            D_80056964 = color;
            D_8005697C = 1;
            D_80056AF4 = g_FrameCounter << 6;
            Model_DrawAt(d->model, d, d->matrix, d->flags, 0, 1, 0);
            D_80056994 = 0;
            D_80056964 = 0;
            D_8005697C = 0;
        }
        d++;
        i++;
    } while (i < D_8011B7E4);
    }
}
