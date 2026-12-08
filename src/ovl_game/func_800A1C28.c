#include "common.h"
/** Script_Cmd_TeleportTo @ 0x800A1C28 (GAME.OVL) [confirmed]
 * Command 24 (2 args): if arg0 is alive, copies position and orientation of arg1 (from the entity if created,
 * otherwise from the placed values +8/+0x14), zeroes speed (+0x28/+0x2c) and +0xf4; if player (flag 0x60000)
 * Player_ResetThrust and realigns 0x8005b580. 600 uses/38 files.
 */

typedef struct Ship {
    struct Ship *link;
    u8 pad04[0x14 - 4];
    s32 x;
    s32 y;
    s32 z;
    s32 px;
    s32 py;
    s32 pz;
    u8 pad2C[0xF4 - 0x2C];
    s16 fieldF4;
    u8 padF6[0xFC - 0xF6];
    u32 flags;
    u8 pad100[0x10C - 0x100];
    s16 m[9];
} Ship;

typedef struct Link {
    u8 pad0[0x28];
    s32 a;
    s32 b;
} Link;

typedef struct Obj {
    u8 pad0[0x1C];
    Ship *ship;
} Obj;

typedef struct Dest {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 ry;
    u16 rz;
    u16 pad1A;
} DestFake;

typedef struct Target {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 ry;
    u16 rz;
    u8 pad1A[2];
} TargetFake;

typedef struct Dst {
    u8 pad0[0x8];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 ry;
    u16 rz;
} DstFake;

typedef struct Tgt {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 ry;
    u16 rz;
    u8 pad1A[2];
    Obj *dummy;
} TgtFake;

typedef struct Node {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 ry;
    u16 rz;
} NodeFake;

typedef struct Dest2 {
    u8 pad0[0x8];
} Dest2Fake;

typedef struct Tp {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 ry;
    u16 rz;
    u8 pad1A[0x1C - 0x1A];
    Ship *ship;
} Tp;

typedef struct Out {
    s32 a;
    s32 b;
    s32 c;
    u8 pad[0xB0 - 12];
} Out;

extern s16 Ai_IsPlacedObjectAlive(Obj *obj);
extern void Math_CopyMatrixRot(s16 *src, s16 *dst);
extern void Math_SetIdentityMatrix(s16 *m);
extern void Math_RotateMatrixYXZ(s16 *m, u16 a, u16 b, u16 c);
extern void Player_CancelManeuvers(s32 which);
extern s16 D_80059044;
extern Out D_8005B580[];

s32 Script_Cmd_TeleportTo(void *ctx, s32 *args) {
    Obj *obj;
    Tp *dest;
    Ship *s;
    Link *link;
    s16 *mat;
    u32 flags;
    s32 idx;
    s32 mask;

    obj = (Obj *)args[0];
    dest = (Tp *)args[1];
    if (Ai_IsPlacedObjectAlive(obj)) {
        s = obj->ship;
        s->fieldF4 = 0;
        if (dest->ship != 0) {
            s->x = dest->ship->x;
            s->y = dest->ship->y;
            s->z = dest->ship->z;
            Math_CopyMatrixRot(dest->ship->m, s->m);
        } else {
            s->x = dest->x;
            s->y = dest->y;
            mat = s->m;
            s->z = dest->z;
            Math_SetIdentityMatrix(mat);
            Math_RotateMatrixYXZ(mat, dest->rx, dest->ry, dest->rz);
        }
        s->px = s->x;
        s->py = s->y;
        s->pz = s->z;
        link = (Link *)s->link;
        if (link != 0) {
            link->a = 0;
            link->b = 0;
        }
        flags = s->flags;
        if (flags & 0x60000) {
            mask = 0x20000;
            idx = (flags & mask) == 0;
            Player_CancelManeuvers(idx);
            if (D_80059044 == 0) {
                D_8005B580[idx].a = -s->m[1];
                D_8005B580[idx].b = -s->m[4];
                D_8005B580[idx].c = -s->m[7];
            }
        }
    }
    return 1;
}
