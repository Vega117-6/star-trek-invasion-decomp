#include "common.h"
/** BorgTube_SpawnPickup @ 0x80104ED4 (GAME.OVL) [confirmed]
 * With type name param_3 ('PICKUP Weapon X', passed by ActivateElement for type 0x8000) creates the ship in
 * 8011fd90 only once with Mission_SpawnDerelict, moves it to Model_NodeToWorld, rotates Y 0x400 and installs
 * OnPickupDestroyed
 */

typedef struct Mat { s16 m[3][3]; s16 pad; s32 t[3]; } Mat;
typedef struct Svec { s16 x, y, z, pad; } Svec;
typedef struct PNode { u8 pad0[0x24]; u8 local[0x34]; void *model; s32 owner; s32 link; } PNode;
typedef struct Derelict {
    u8 p0[0x14]; s32 pos[3]; u8 p1[0x30]; void (*onDestroyed)(void); void *tube; void *node;
    u8 p2[0x38]; void *tube2; void *node2; u8 p3[0x70]; Mat mat;
} Derelict;
extern Derelict *D_8011FD90;
extern void BorgTube_OnPickupDestroyed(void);
extern void *Mission_FindObjectByShipTypeName(void *name);
extern Derelict *Mission_SpawnDerelict(void *obj);
extern void Model_NodeToWorld(void *a, void *b, void *c, s32 *out);
extern void RotMatrixYXZ(Svec *r, Mat *m);
extern void MulMatrix0(Mat *a, Mat *b, Mat *out);
void BorgTube_SpawnPickup(void **tube, u8 *node, void *name) {
    Derelict *d = D_8011FD90;
    s32 pos[3];
    Mat m;
    Svec rot;
    void *obj;
    s32 z;
    if (d == 0) {
        obj = Mission_FindObjectByShipTypeName(name);
        if (obj == 0) {
            return;
        }
        d = Mission_SpawnDerelict(obj);
        D_8011FD90 = d;
    }
    Model_NodeToWorld(*tube, node + 0x24, *(void **)(node + 0x58), pos);
    rot.z = 0;
    rot.x = 0;
    rot.y = 0x400;
    RotMatrixYXZ(&rot, &m);
    MulMatrix0(&d->mat, &m, &d->mat);
    d->pos[0] = pos[0];
    d->pos[1] = pos[1];
    z = pos[2];
    d->onDestroyed = BorgTube_OnPickupDestroyed;
    d->tube = tube;
    d->node = node;
    d->tube2 = tube;
    d->node2 = node;
    d->pos[2] = z;
    *(s32 *)(node + 0x60) = 0;
    *(Derelict **)(node + 0x5C) = d;
}
