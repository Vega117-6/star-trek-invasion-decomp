#include "common.h"
/** Stars_Generate @ 0x8003BC64 (SLUS_009.24) [confirmed]
 * Verified: if 0x80056BE0==0 Mem_Alloc(0x80056A98*0x14) and 0x80056BE4=count. For each star: random direction in
 * a cube (xorshift 0x8005695C, components (rand&0xFFF)-0x800) normalised with VectorNormal (modulus 0x1000: +0
 * x, +2 y, +4 z shorts); +6 type = 0 (about 84%, Math_RandRange(0,100)<0x55) or 1 (twinkling); +8 colour =
 * Math_RandRange(0x1E,200)*0x10101 + 0x6A000000 (grey with semi-transparent TILE_1 code 0x6A); +0xC and +0x10
 * pointers to two cells of the 16x16-byte visibility cache at 0x80066DC8 (cell from ratan2 on x,z and on -y,z;
 * the second is the first shifted by 8 on both axes, i.e. the opposite direction). Record of 0x14 bytes. Only
 * caller: Stars_Init.
 */

typedef struct Vector {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Vector;

typedef struct Star {
    s16 x;
    s16 y;
    s16 z;
    s16 dim;
    u32 color;
    u8 *cell;
    u8 *cellOpposite;
} Star;

void *Mem_Alloc(s32 size);
void VectorNormal(Vector *in, Vector *out);
s32 ratan2(s32 y, s32 x);
s32 Math_RandRange(s32 lo, s32 hi);

extern s32 g_RandomSeed;
extern u8 D_80066DC8[];

Star *D_80056BE0;
s32 D_80056BE4;
s32 D_80056A98;

#define RAND_COORD() (((g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5)) & 0xFFF) - 0x800)

void Stars_Generate(void) {
    Vector v;
    s32 i;
    s32 angleA;
    s32 angleB;
    s32 col;
    s32 row;
    s32 gray;
    s32 idx;

    if (D_80056BE0 == 0) {
        D_80056BE0 = Mem_Alloc(D_80056A98 * sizeof(Star));
        D_80056BE4 = D_80056A98;
    }
    for (i = 0; i < D_80056A98; i++) {
        v.vx = RAND_COORD();
        v.vy = RAND_COORD();
        v.vz = RAND_COORD();
        VectorNormal(&v, &v);
        D_80056BE0[i].x = v.vx;
        D_80056BE0[i].y = v.vy;
        D_80056BE0[i].z = (v.vz << 12) >> 12;
        angleA = ratan2(D_80056BE0[i].x, D_80056BE0[i].z);
        angleB = ratan2(-D_80056BE0[i].y, D_80056BE0[i].z);
        if (angleA >= 0) {
            col = angleA / 256;
        } else {
            col = 15 - (__builtin_abs(angleA) / 256);
        }
        if (angleB >= 0) {
            row = 7 - angleB / 256;
        } else {
            row = 8 - angleB / 256;
        }
        idx = row * 16 + col;
        D_80056BE0[i].cell = &D_80066DC8[idx];
        col += 8;
        if (col >= 16) {
            col -= 16;
        }
        row += 8;
        if (row >= 16) {
            row -= 16;
        }
        idx = row * 16 + col;
        D_80056BE0[i].cellOpposite = &D_80066DC8[idx];
        gray = Math_RandRange(30, 200);
        D_80056BE0[i].color = gray + (gray << 8) + (gray << 16) + 0x6A000000;
        if (Math_RandRange(0, 100) < 85) {
            D_80056BE0[i].dim = 0;
        } else {
            D_80056BE0[i].dim = 1;
        }
    }
}
