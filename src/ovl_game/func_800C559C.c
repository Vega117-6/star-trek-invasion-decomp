/** Asteroid_Spawn @ 0x800C559C (GAME.OVL) [confirmed]
 * Allocates a node with Asteroid_AllocNode and sets model +0x5A, scale +0x46, position +0..8, short speed
 * +0x34..0x38 (random or along the unit vector param_5), rotation +0x3A..0x44, identity matrix +0x14 and radius
 * +0x10 = short of table 8005C9DA (step 100) shifted by +0x46; the type +0x54 is written by the callers.
 */
#include "common.h"

typedef struct Node {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[4];
    s32 f10;
    u8 pad14[0x20];
    s16 velX;
    s16 velY;
    s16 velZ;
    s16 rotA;
    s16 rotB;
    s16 rotC;
    s16 spinX;
    s16 spinY;
    s16 spinZ;
    s16 f46;
    s16 f48;
    s16 f4A;
    s16 f4C;
    s16 f4E;
    u8 pad50[4];
    s16 f54;
    u8 pad56[4];
    s16 f5A;
} Node;

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

extern u8 D_8005C9DA[];
Node *Asteroid_AllocNode(void);
s32 Math_RandRange(s32 lo, s32 hi);
s32 Math_RandRangeSigned(s32 lo, s32 hi);
int abs(int);
void Math_SetIdentityMatrix(void *m);

Node *Asteroid_Spawn(Vec3 *pos, s32 speed, s32 spin, s32 life, Vec3 *dir, s32 type) {
    Node *n;
    s32 v;
    s32 sh;
    s16 r;

    n = Asteroid_AllocNode();
    if (n == 0) {
        return 0;
    }
    n->f5A = type;
    n->f46 = life;
    if (life > 0) {
        n->f4A = Math_RandRange(-4, 4) + 15;
    } else {
        n->f4A = 60;
    }
    n->f48 = Math_RandRange(0, n->f4A);
    n->x = pos->x;
    n->y = pos->y;
    n->z = pos->z;
    if (dir != 0) {
        speed += Math_RandRange(-speed >> 3, speed);
        n->velX = (dir->x * speed) >> 12;
        n->velY = (dir->y * speed) >> 12;
        n->velZ = (dir->z * speed) >> 12;
    } else {
        n->velX = Math_RandRangeSigned(0, speed);
        n->velY = Math_RandRangeSigned(0, speed);
        n->velZ = Math_RandRangeSigned(0, speed);
    }
    r = Math_RandRange(-0xFFF, 0xFFF);
    n->rotC = r;
    n->rotB = r;
    n->rotA = r;
    if (spin != 0) {
        n->spinX = Math_RandRangeSigned(0, spin);
        n->spinY = Math_RandRangeSigned(0, spin);
        n->spinZ = Math_RandRangeSigned(0, spin);
    } else {
        n->spinZ = 0;
        n->spinY = 0;
        n->spinX = 0;
    }
    n->f4C = 0;
    n->f4E = 0;
    n->f54 = 1;
    Math_SetIdentityMatrix((u8 *)n + 0x14);
    v = *(s16 *)(D_8005C9DA + type * 100);
    n->f10 = v;
    sh = n->f46;
    if (sh >= 0) n->f10 = v << sh; else n->f10 = v >> abs(sh);
    return n;
}
