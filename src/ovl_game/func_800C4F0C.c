/** Asteroid_SetFieldCounts @ 0x800C4F0C (GAME.OVL) [confirmed]
 * Brings the type 0 nodes (da88; +0x54=0, at 90000 from camera, scale 12..14) and type 1 (da8a; +0x54=1, in a
 * cube of 330000<<scale around the camera, beyond 15000) to the requested count with Asteroid_Spawn or
 * Asteroid_FreeNode; param_4 = direction object (-1 none).
 */
#include "common.h"

typedef struct { s32 x, y, z; } Vec3;
typedef struct Rock Rock;
struct Rock {
    u8 pad0[0x4C];
    s16 sizeA;
    s16 sizeB;
    u8 pad1[0x54 - 0x50];
    s16 kind;
    u8 pad2[0x60 - 0x56];
    Rock *next;
};
typedef struct Anchor {
    u8 pad0[0x14];
    s32 x, y, z;
} Anchor;
typedef struct Target {
    u8 pad0[0x8];
    s32 x, y, z;
    u8 pad1[0x1C - 0x14];
    Anchor *parent;
} Target;
typedef struct Player {
    u8 pad0[0x8];
    s32 x, y, z;
} Player;

typedef struct Field {
    Rock *list;
    u8 pad0[0x52 - 0x4];
    s16 spawnKind;
    s16 smallCount;
    s16 bigCount;
} Field;
extern Field D_8011DA34;
extern s16 D_8011DA86;
extern s16 D_8011DA88[];
extern s16 D_8011DA8A[];
extern s16 D_8011DAA8[];
extern s32 g_RandomSeed;
extern Player *g_CurrentCamera;

extern void Asteroid_FreeNode(Rock *r);
extern void VectorNormal(Vec3 *in, Vec3 *out);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern s32 Math_RandRangeSigned(s32 a, s32 b);
extern Rock *Asteroid_Spawn(Vec3 *pos, s32 a, s32 b, s32 c, Vec3 *dir, s32 d);
extern void Math_NormalizeVector(Vec3 *in, Vec3 *out);
extern s32 Math_Sqrt(s32 v);

void Asteroid_SetFieldCounts(s32 bigCount, s32 smallCount, s32 arg2, Target *target, s32 arg4) {
    s32 diffSmall;
    s32 diffBig;
    s32 i;
    s32 type;
    s32 size;
    Player *cam;
    s32 px, py, pz;
    s32 variant;
    s32 radius;
    s32 negRadius;
    s32 retry;
    s32 shift;
    s32 toSpawn;
    s32 dx, dy, dz;
    s32 a, b, c;
    Vec3 pos;
    Vec3 dir;
    Rock *node;
    Rock *next;
    Rock *rock;
    s32 scale;

    diffSmall = smallCount - D_8011DA88[0];
    diffBig = bigCount - D_8011DA34.bigCount;
    if (diffSmall < 0) {
        diffSmall = __builtin_abs(diffSmall);
        node = D_8011DA34.list;
        while (diffSmall != 0) {
            next = node->next;
            if (node->kind == 0) {
                Asteroid_FreeNode(node);
                diffSmall--;
                D_8011DA88[0]--;
            }
            node = next;
        }
    } else {
        scale = 0x15F90;
        for (i = 0; i < diffSmall; i++) {
            a = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
            *(volatile s32 *)&g_RandomSeed = a;
            pos.x = (a & 0x1FFF) - 0x1000;
            b = (-a >> 3) ^ (a << 5);
            *(volatile s32 *)&g_RandomSeed = b;
            pos.y = (b & 0x1FFF) - 0x1000;
            c = (-b >> 3) ^ (b << 5);
            *(volatile s32 *)&g_RandomSeed = c;
            pos.z = (c & 0x1FFF) - 0x1000;
            VectorNormal(&pos, &pos);
            { s32 tx, ty, qz, qx, tz;
            tx = pos.x * scale; ty = pos.y * scale;
            cam = *(Player *volatile *)&g_CurrentCamera;
            qz = *(volatile s32 *)&pos.z;
            qx = cam->x; tz = qz * scale;
            pos.x = qx + tx; pos.y = cam->y + ty; pos.z = cam->z + tz; }
            variant = Math_RandRange(12, 14);
            node = Asteroid_Spawn(&pos, 0, Math_RandRangeSigned(0x1C2, 0x294), variant, 0, D_8011DA86);
            if (node != 0) {
                node->kind = 0;
if (variant == 12) {
                    node->sizeA = 2;
                    node->sizeB = 2;
                } else {
                    node->sizeA = 1;
                    node->sizeB = 1;
                }
                D_8011DA88[0]++;
            }
        }
    }
    if (target != 0) if (target != (Target *)-1) {
        if (target->parent != 0) {
            dir.x = target->parent->x;
            dir.y = target->parent->y;
            dir.z = target->parent->z;
        } else {
            dir.x = target->x;
            dir.y = target->y;
            dir.z = target->z;
        }
        Math_NormalizeVector(&dir, &dir);
    }
    if (diffBig < 0) {
        diffBig = __builtin_abs(diffBig);
        node = D_8011DA34.list;
        while (diffBig != 0) {
            next = node->next;
            if (node->kind == 1) {
                Asteroid_FreeNode(node);
                diffBig--;
                D_8011DA34.bigCount--;
            }
            node = next;
        }
    } else {
        toSpawn = bigCount / 8;
        for (i = 0; i < bigCount; i++) {
            if (toSpawn != 0) {
                toSpawn--;
                shift = Math_RandRange(3, 4);
            } else {
                shift = Math_RandRange(-1, 2);
            }
            if (shift > 0) {
                radius = 0x50910 << shift;
            } else {
                radius = 0x50910 >> __builtin_abs(shift);
            }
            radius = radius * 15 / 16;
            retry = 1;
            negRadius = -radius;
            do {
                pos.x = g_CurrentCamera->x;
                pos.y = g_CurrentCamera->y;
                pos.z = g_CurrentCamera->z;
                pos.x += Math_RandRangeSigned(5000, radius);
                pos.y += Math_RandRangeSigned(5000, radius);
                pos.z += Math_RandRangeSigned(5000, radius);
                dx = pos.x - g_CurrentCamera->x;
                dy = pos.y - g_CurrentCamera->y;
                dz = pos.z - g_CurrentCamera->z;
                if (Math_Sqrt(dx * dx + dy * dy + dz * dz) >= 0x3A99) {
                    if (dx <= radius) {
                        if (dx >= negRadius) {
                            if (dy <= radius) {
                                if (dy >= negRadius) {
                                    if (dz <= radius) {
                                        if (dz >= negRadius) {
retry = dx = 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } while (retry);
            if (arg4 == 0x129) {
                type = D_8011DA86;
            } else {
                type = D_8011DAA8[Math_RandRange(0, 3)];
            }
            if (target != (Target *)-1) {
                Asteroid_Spawn(&pos, arg2, 0x800, shift, &dir, type);
            } else {
                Asteroid_Spawn(&pos, arg2, 0x800, shift, 0, type);
            }
            D_8011DA8A[0]++;
        }
    }
}
