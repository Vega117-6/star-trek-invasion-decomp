/** Ai_UpdateCapitalAttack @ 0x80084AC8 (GAME.OVL) [confirmed]
 * Read: state obj+0xC0 0 picks a random point (Y/X rotation +-0x100) at 4*radius from the target obj+0xBC and
 * writes it to obj+0x8C; state 1 flies there with Ai_SteerTowards/Ai_MoveShip and fires
 * Ai_TryFireAtTarget(9999999,150); at distance <= 2*radius picks a new point.
 */
#include "common.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Order {
    u8 pad[0x1C];
    u8 *target;
    u8 *tpos;
} Order;

typedef struct Ship {
    u8 pad0[0x14];
    Vec3 pos;
    u8 pad1[0x8C - 0x20];
    Vec3 aim;
    u8 pad2[0xBC - 0x98];
    Order *order;
    u8 state;
    u8 pad3[0xF8 - 0xC1];
    s32 range;
} Ship;

extern u8 *D_8011B430;
extern s32 D_8005695C;

void Ai_FinishOrder(void);
void Ai_MoveShip(Ship *, s32);
void Ai_SteerTowards(Ship *, Vec3 *, s32, s32, s32);
void Ai_TryFireAtTarget(Ship *, s32, s32, u8 *);
void ApplyMatrixLV(s32 *, Vec3 *, Vec3 *);
s32 Math_ApproxDistance3(s32, s32, s32);
void Math_NormalizeVector(Vec3 *, Vec3 *);
void Math_RotateMatrixX(s32 *, s32 *, s32);
void Math_RotateMatrixY(s32 *, s32 *, s32);
void Math_SetIdentityMatrix(s32 *);
void Vec3_AddInPlace(Vec3 *, u8 *);
void Vec3_Sub(Vec3 *, u8 *, Vec3 *);

void Ai_UpdateCapitalAttack(Ship *ship) {
    s32 mat[8];
    u8 *target;
    u8 *tpos;
    Vec3 *aim;
    s32 scale;
    s32 dist;
    s32 lo;

    target = ship->order->target;
    D_8011B430 = (u8 *)ship + 0x54;
    if (target == 0) {
        Ai_FinishOrder();
        return;
    }
    switch (ship->state) {
    case 0:
        aim = &ship->aim;
        tpos = target + 0x14;
        Vec3_Sub(aim, tpos, &ship->pos);
        Math_NormalizeVector(aim, aim);
        Math_SetIdentityMatrix(mat);
        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        Math_RotateMatrixY(mat, mat, (D_8005695C & 0x1FF) - 0x100);
        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        Math_RotateMatrixX(mat, mat, (D_8005695C & 0x1FF) - 0x100);
        ApplyMatrixLV(mat, aim, aim);
        dist = ship->range * 4;
        ship->aim.x = (ship->aim.x * dist) >> 12;
        ship->aim.y = (ship->aim.y * dist) >> 12;
        ship->aim.z = (ship->aim.z * dist) >> 12;
        Vec3_AddInPlace(aim, tpos);
        D_8011B430[0x6C]++;
        return;
    case 1:
        Ai_SteerTowards(ship, &ship->aim, 0, 0, 0);
        Ai_MoveShip(ship, 0);
        dist = Math_ApproxDistance3(ship->pos.x - ship->aim.x, ship->pos.y - ship->aim.y, ship->pos.z - ship->aim.z);
        if (ship->range * 2 >= dist) {
            D_8011B430[0x6C] = 0;
        }
        Ai_TryFireAtTarget(ship, 0x98967F, 0x96, target);
        return;
    }
}
