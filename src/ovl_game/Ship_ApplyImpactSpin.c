#include "common.h"
/** Ship_ApplyImpactSpin @ 0x800BA03C (GAME.OVL) [confirmed]
 * Only if ship+0xd<=0 and +0x100&0x200008==0: thrust on +0x2c/+0x30/+0x34 = dir*((dot-3000)*0x50>>12 >>
 * (scale+3)), rotation matrix +0xe0..+0xf0 from OuterProduct12 and spin +0xf4 = (0x448-..)*0x32/0x448<<8; called
 * from damage, collisions and Tractor_UpdateHeldObject.
 */

typedef struct {
    u8 pad0[0xD]; s8 scale; u8 pad0E[6];
    s32 x; s32 y; s32 z;
    u8 pad20[0xC];
    s32 vx; s32 vy; s32 vz;
    u8 pad38[0xA8];
    s16 m[9];
    u8 padF2[2];
    s16 spin;
    u8 padF6[0xA];
    u32 flags;
} Ship;

s32 Math_DotProduct(s32 *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
void Math_SetIdentityMatrix(void *);
void OuterProduct12(s32 *, s32 *, s32 *);

extern s16 D_80058DE4;
extern u8 *D_80117144;
extern s32 D_8011D778[];
extern s32 D_8011D788[];
extern s32 D_8011D7D0[];
extern s32 D_8011D848[];
extern s32 D_8011D870[];

void Ship_ApplyImpactSpin(Ship *ship, s32 *pos, s32 *dir) {
    s32 dot;
    s32 amt;
    s32 spin;
    s32 sh;

    if (ship->scale > 0 || (ship->flags & 0x200008)) return;
    Math_NormalizeVector(dir, D_8011D788);
    D_8011D778[0] = ship->x - pos[0];
    D_8011D778[1] = ship->y - pos[1];
    D_8011D778[2] = ship->z - pos[2];
    Math_NormalizeVector(D_8011D778, D_8011D778);
    dot = Math_DotProduct(D_8011D788, D_8011D778);
    dot -= 0xBB8;
    if (dot < 0) { dot = 0; sh = 0; }
    spin = ((0x448 - dot) * 0x32) / 1096;
    amt = (dot * 0x50) >> 12;
    sh = ship->scale;
    if (sh < -3) sh = -3;
    sh += 3;
    amt >>= sh;
    ship->vx += D_8011D788[0] * amt;
    ship->vy += D_8011D788[1] * amt;
    ship->vz += D_8011D788[2] * amt;
    D_8011D848[0] = pos[0] - ship->x;
    D_8011D848[1] = pos[1] - ship->y;
    D_8011D848[2] = pos[2] - ship->z;
    spin >>= sh;
    Math_NormalizeVector(D_8011D848, D_8011D848);
    Math_NormalizeVector(dir, D_8011D870);
    OuterProduct12(D_8011D870, D_8011D848, D_8011D7D0);
    Math_NormalizeVector(D_8011D7D0, D_8011D7D0);
    OuterProduct12(D_8011D870, D_8011D7D0, D_8011D848);
    ship->m[0] = D_8011D7D0[0];
    ship->m[3] = D_8011D7D0[1];
    ship->m[6] = D_8011D7D0[2];
    ship->m[1] = D_8011D848[0];
    ship->m[4] = D_8011D848[1];
    ship->m[7] = D_8011D848[2];
    ship->m[2] = D_8011D870[0];
    ship->m[5] = D_8011D870[1];
    ship->m[8] = D_8011D870[2];
    if ((D_8011D7D0[0] == 0 && D_8011D7D0[1] == 0 && D_8011D7D0[2] == 0)
        || (D_8011D848[0] == 0 && D_8011D848[1] == 0 && D_8011D848[2] == 0)
        || (D_8011D870[0] == 0 && D_8011D870[1] == 0 && D_8011D870[2] == 0)) {
        Math_SetIdentityMatrix(ship->m);
    }
    if (D_80058DE4 != 0 && *(s32 *)(D_80117144 + 0x678) != 1) {
        ship->spin = spin;
    } else {
        ship->spin = spin << 8;
    }
}
