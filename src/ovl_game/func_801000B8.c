#include "common.h"
/** Boss_StartPartTumble @ 0x801000B8 (GAME.OVL) [confirmed]
 * Data+0x38=7 (timer), data+0x46=0xB (state obj+0x9A) and a random normalized direction (VectorNormal) saved in
 * data->+0x48 +4 (obj+0x9C+4); Obj_SetNodeSpin(boss,1,0,0x3FF); called from Boss_Update (states 1 and 10); used
 * by state 0xB to move the boss.
 */

void VectorNormal(s32 *, s32 *);
void Obj_SetNodeSpin(void *, s32, s32, s32);

extern s32 g_RandomSeed;

typedef struct {
    u8 pad0[0x38];
    s16 state;
    u8 pad3a[0x46 - 0x3A];
    u8 mode;
    u8 pad47;
    u8 *spin;
} BossPart;

typedef struct {
    u8 pad0[0x10E];
    s16 x;
    u8 pad110[4];
    s16 y;
    u8 pad116[4];
    s16 z;
} BossNode;

void Boss_StartPartTumble(BossNode *node, BossPart *part)
{
    s32 vec[3];
    s32 seed;
    s32 r0;
    s32 r1;
    s32 r2;

    part->state = 7;
    part->mode = 0xB;
    vec[0] = -node->x;
    seed = g_RandomSeed;
    vec[1] = -node->y;
    vec[2] = -node->z;
    vec[0] -= 0x100;
    r0 = (-seed >> 3) ^ (seed << 5);
    vec[0] += r0 & 0x1FF;
    vec[1] -= 0x100;
    r1 = (-r0 >> 3) ^ (r0 << 5);
    vec[1] += r1 & 0x1FF;
    r2 = (-r1 >> 3) ^ (r1 << 5);
    vec[2] -= 0x100;
    vec[2] += r2 & 0x1FF;
    *(volatile s32 *)&g_RandomSeed = r0;
    *(volatile s32 *)&g_RandomSeed = r1;
    *(volatile s32 *)&g_RandomSeed = r2;
    VectorNormal(vec, (s32 *)(part->spin + 4));
    Obj_SetNodeSpin(node, 1, 0, 0x3FF);
}
