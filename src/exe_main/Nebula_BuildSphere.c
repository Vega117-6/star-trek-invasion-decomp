#include "common.h"
/** Nebula_BuildSphere @ 0x8002E5A0 (SLUS_009.24) [confirmed]
 * Verified: 33 parallels (angle from -0x400 to +0x400, step 0x40) x 32 meridians (step 0x80) = 1056 SVECTOR
 * vertices of 8 bytes at 0x8005D924 (x=cos(lat)*sin(lon), y=sin(lat), z=cos(lat)*cos(lon), radius 0xFFF; table
 * 0x2100 long, ends at 0x8005FA24). Zeroes 0x8005FA42/44/46/48/54; identity matrices 0x8005FA58 and 0x8005D904
 * (the latter rotated by Math_RotateMatrixYXZ from angles 0x8005FA36/3A/3E if non-zero). Fills 16+16 random
 * speeds 0x50..0xF0 in 0x8005D8C0/0x8005D8E0 and 32+32 random phases 0x1E0..0x6E0 in 0x8005D7C0/D840 (copied to
 * D800/D880), used by the coloured sky in Sky_Draw. CORRECTION to the previous note: it IS called, by
 * Nebula_LoadSingle, Nebula_LoadFrames and Nebula_LoadBlended.
 */

extern u16 Math_RandRange(s32, s32);
extern void Math_RotateMatrixYXZ(void *, s16, s16, s16);
extern void Math_SetIdentityMatrix(void *);
extern s32 rcos(s32);
extern s32 rsin(s32);

extern u16 D_8005D7C0[];
extern u16 D_8005D840[];
extern u16 D_8005D8C0[];
extern u16 D_8005D8E0[];
extern u8 D_8005D904[];
extern u8 D_8005D924[];
extern u8 D_8005D926[];
extern u8 D_8005D928[];
extern s16 D_8005FA36;
extern s16 D_8005FA3A;
extern s16 D_8005FA3E;
extern s16 D_8005FA42[];
extern s16 D_8005FA44;
extern s16 D_8005FA46;
extern s16 D_8005FA48;
extern s32 D_8005FA54;

void Nebula_BuildSphere(void) {
    s32 row;
    s32 col;
    s32 lat;
    s32 lon;
    s32 c;
    s32 idx;
    s32 c2;
    s32 t;

    D_8005FA42[0] = 0;
    D_8005FA44 = 0;
    D_8005FA46 = 0;
    D_8005FA48 = 0;
    D_8005FA54 = 0;
    Math_SetIdentityMatrix((u8 *)D_8005FA42 + 0x16);
    Math_SetIdentityMatrix((u8 *)D_8005FA42 - 0x213E);
    if (D_8005FA36 != 0 || D_8005FA3A != 0 || (lat = -0x400, D_8005FA3E != 0)) {
        lat = -0x400;
        Math_RotateMatrixYXZ(D_8005D904, D_8005FA36, D_8005FA3A, D_8005FA3E);
    }
    for (row = 0; row < 0x21; row++, lat += 0x40) {
        for (lon = 0, col = 0; col < 0x20; col++, lon += 0x80) {
            c = rcos(lat);
            t = ((c * 0xFFF) >> 12) * rsin(lon);
            idx = (col * 8) + (row << 8);
            *(s16 *)(D_8005D924 + idx) = t >> 12;
            *(s16 *)(D_8005D926 + idx) = (rsin(lat) * 0xFFF) >> 12;
            c2 = rcos(lat);
            *(s16 *)(D_8005D928 + idx) = (((c2 * 0xFFF) >> 12) * rcos(lon)) >> 12;
        }
    }
    for (col = 0; col < 0x10; col++) {
        D_8005D8C0[col] = Math_RandRange(0x50, 0xF0);
        D_8005D8E0[col] = Math_RandRange(0x50, 0xF0);
    }
    for (col = 0; col < 0x20; col++) {
        D_8005D7C0[col] = Math_RandRange(0x1E0, 0x6E0);
        D_8005D840[col] = Math_RandRange(0x1E0, 0x6E0);
        D_8005D7C0[col + 0x20] = D_8005D7C0[col];
        D_8005D840[col + 0x20] = D_8005D840[col];
    }
}
