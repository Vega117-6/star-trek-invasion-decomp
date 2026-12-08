#include "common.h"
/** Asteroid_DrawAll @ 0x800C5984 (GAME.OVL) [confirmed]
 * First draws the backdrop sprites if da40!=0 (scratchpad SetSp), then for each node accumulates rotation
 * (+0x3A..+0x44), rotates the matrix with Math_RotateMatrixYXZ, every +0x48 steps re-orthogonalizes it, selects
 * the LOD (Model_SelectLod) and draws with Model_DrawAt storing the result in +0x58; called per viewport by
 * Game_Main.
 */

typedef struct Asteroid {
    u8 pad0[0xC];
    s32 texture;
    u8 pad10[4];
    u8 matrix[0x26];
    u16 accX;
    u16 accY;
    u16 accZ;
    u16 incX;
    u16 incY;
    u16 incZ;
    s16 modelId;
    u16 orthoCounter;
    u16 orthoReload;
    s16 lod[2];
    s16 timer[2];
    s16 mode;
    s16 pad56;
    s16 drawResult;
    s16 type;
    u8 pad5C[4];
    struct Asteroid *next;
} Asteroid;

extern s32 D_80056AD0;
extern s16 D_80058DCC[];
extern u8 D_8005C9B0[];
extern Asteroid *D_8011DA34;
extern s32 D_8011DA40;
extern s32 g_RandomSeed;
extern s32 D_8011A0FC;

s32 SetSp(s32);
void Asteroid_DrawBackdropSprites(void);
void Math_RotateMatrixYXZ(void *, s32, s32, s32);
void Math_OrthonormalizeMatrix(void *);
s32 Model_SelectLod(void *, void *, s32, s32);
s16 Model_DrawAt(s32, void *, void *, s32, s32, s32, s32);

void Asteroid_DrawAll(void) {
    Asteroid *a;
    s32 ax, ay, az;
    s32 mask;
    s32 seed;

    D_8011A0FC = SetSp(0x1F8003F0);
    if (D_8011DA40 != 0) {
        Asteroid_DrawBackdropSprites();
    }
    SetSp(D_8011A0FC);
    a = D_8011DA34;
    if (a != 0) {
        mask = -0x100;
        do {
            az = 0;
            ay = 0;
            ax = 0;
            a->accX += a->incX;
            if ((s16)a->accX & mask) {
                ax = (s16)a->accX >> 8;
                a->accX &= 0xFF;
            }
            a->accY += a->incY;
            if ((s16)a->accY & mask) {
                ay = (s16)a->accY >> 8;
                a->accY &= 0xFF;
            }
            a->accZ += a->incZ;
            if ((s16)a->accZ & mask) {
                az = (s16)a->accZ >> 8;
                a->accZ &= 0xFF;
            }
            if (ax == 0) { if (ay == 0) { if (az == 0) goto skip; } } {
                Math_RotateMatrixYXZ(a->matrix, ax, ay, az);
                a->orthoCounter--;
                if ((s16)a->orthoCounter <= 0) {
                    Math_OrthonormalizeMatrix(a->matrix);
                    a->orthoCounter = a->orthoReload;
                }
            }
            skip:
            if (a->mode == 1) {
                a->timer[D_80058DCC[0]]--;
                if (a->timer[D_80058DCC[0]] <= 0) {
                    a->lod[D_80058DCC[0]] = Model_SelectLod(D_8005C9B0 + a->type * 100, a, a->modelId, 0) + 1;
                    a->texture = D_80056AD0;
                    a->timer[D_80058DCC[0]] = ((-g_RandomSeed >> 3) ^ (g_RandomSeed << 5)) & 0xF;
                    g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
                    a->timer[D_80058DCC[0]] |= 3;
                }
            }
            a->drawResult = Model_DrawAt(a->type, a, a->matrix, a->modelId, 1, 0, a->lod[D_80058DCC[0]]);
            a = a->next;
        } while (a != 0);
    }
}
