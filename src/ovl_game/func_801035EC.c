/** BorgTube_InitSphereMotion @ 0x801035EC (GAME.OVL) [confirmed]
 * Calls InitElementMotion and sets in the motion block +0x2c=0, +0x2d=0x10+rand&0x3f (speed), +0x2e=1, +0x4b=1,
 * +0x30=sphere Y; caller UpdateSphere state 0
 */
#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1c[0x54 - 0x1C];
    s32 unk54;
} Sphere;

typedef struct {
    u8 pad0[0x2C];
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 pad2f[0x30 - 0x2F];
    s32 unk30;
    s16 unk34;
    u8 unk36;
    u8 unk37;
    u8 pad38[0x48 - 0x38];
    u8 unk48;
    u8 unk49;
    u8 pad4a;
    u8 unk4B;
} Element;

typedef struct {
    u8 pad0[0xC];
    s8 unkC;
} Params;

void BorgTube_InitElementMotion(Element *, s32, Sphere *, s32, s32);
extern s32 g_RandomSeed;

void BorgTube_InitSphereMotion(Sphere *sphere, Element *elem, s32 arg2, Params *params) {
    s32 seed;
    s32 v;
    s32 m;

    m = sphere->unk54;
    BorgTube_InitElementMotion(elem, arg2, sphere, m, params->unkC);
    elem->unk2C = 0;
    seed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
    g_RandomSeed = seed;
    elem->unk2D = (seed & 0x3F) + 0x10;
    elem->unk2E = 1;
    v = sphere->unk18;
    elem->unk34 = 0;
    elem->unk36 = 0;
    elem->unk48 = 0;
    elem->unk49 = 0;
    elem->unk37 = 0;
    elem->unk4B = 1;
    elem->unk30 = v;
}
