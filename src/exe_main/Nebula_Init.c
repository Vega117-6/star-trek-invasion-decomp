#include "common.h"
/** Nebula_Init @ 0x8002E398 (SLUS_009.24) [confirmed]
 * Verified: zeroes the buffer pointers 0x8005FA24 (colours) and 0x8005D900 (frame buffer), the angles
 * 0x8005FA36/3A/3E and flags 0x8005FA4A/54/80/84/86; Math_SetIdentityMatrix on 0x8005FA58 and 0x8005FA88; min
 * row 0x8005FA4C=0x20, max 0x8005FA4E=0; 0x8005FA88 = (m00<<3)/5 and, if 0x8005C372==1 (PAL), 0x8005FA90 =
 * m11*0x100/0xF0 (same aspect correction as Cam_Update). Called only from Game_Main (OVL 0x8006CFEC).
 */

void Math_SetIdentityMatrix(s16 *);
extern s16 D_8005C372;
extern s32 D_8005D900;
extern s32 D_8005FA24;
extern s16 D_8005FA36;
extern s16 D_8005FA3A;
extern s16 D_8005FA3E;
extern s16 D_8005FA4A;
extern s16 D_8005FA4C;
extern s16 D_8005FA4E;
extern s32 D_8005FA54;
extern s16 D_8005FA80;
extern s16 D_8005FA84;
extern s16 D_8005FA86[];
extern s16 D_8005FA88[];
extern s16 D_8005FA90;

void Nebula_Init(void) {
    D_8005FA86[0] = 0;
    D_8005FA24 = 0;
    D_8005FA4A = 0;
    D_8005D900 = 0;
    D_8005FA3E = 0;
    D_8005FA3A = 0;
    D_8005FA36 = 0;
    D_8005FA80 = 0;
    D_8005FA84 = 0;
    D_8005FA54 = 0;
    Math_SetIdentityMatrix((s16 *)((u8 *)D_8005FA86 - 0x2E));
    D_8005FA4C = 0x20;
    D_8005FA4E = 0;
    Math_SetIdentityMatrix(D_8005FA88);
    D_8005FA88[0] = (D_8005FA88[0] * 8) / 5;
    if (D_8005C372 == 1) {
        D_8005FA90 = (D_8005FA90 << 8) / 240;
    }
}
