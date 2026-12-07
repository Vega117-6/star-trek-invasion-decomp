/** Weapon_StartTurretBurst @ 0x800947AC (GAME.OVL) [confirmed]
 * Read: if there is room in the pool, creates an object with update Weapon_UpdateTurretBurst (+0x48), saves
 * source/target/enable in +0x54/+0x5C/+0x58/+0x70, 3..6 shots (+0x68), interval 30/(4..8) frames (+0x64), 50%
 * lateral sweep +0x74..+0x80 from OuterProduct12; only caller Ai_FireTurretAtSet.
 */
#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern s16 D_80065FA4;
extern s16 D_80065FAA;
extern void Weapon_UpdateTurretBurst(void);
void *Obj_Create(s32, s32, s32, s32, s32);
s32 Math_RandRange(s32, s32);
void Math_NormalizeVector(s32 *, s32 *);
void OuterProduct12(s32 *, s32 *, s32 *);

void Weapon_StartTurretBurst(void *a, void *b, void *c, s32 d) {
    void *o;
    s32 dir[3];
    s32 up[3];
    s32 side[3];

    if (D_80065FA4 + 5 < D_80065FAA) {
        o = Obj_Create(0, 0, 0, 0, 1);
        F(o, void *, 0x48) = Weapon_UpdateTurretBurst;
        F(o, void *, 0x54) = a;
        F(o, void *, 0x5C) = b;
        F(o, void *, 0x58) = c;
        F(o, s32, 0x60) = 1;
        F(o, s32, 0x64) = 30 / Math_RandRange(4, 8);
        F(o, s32, 0x68) = Math_RandRange(3, 6);
        F(o, s32, 0x70) = d;
        F(o, s32, 0x6C) = Math_RandRange(0, 1);
        if (F(o, s32, 0x6C) == 1) {
            up[0] = -F(c, s16, 0x10E);
            up[1] = -F(c, s16, 0x114);
            up[2] = -F(c, s16, 0x11A);
            dir[0] = F(c, s32, 0x14) - F(b, s32, 0x14);
            dir[1] = F(c, s32, 0x18) - F(b, s32, 0x18);
            dir[2] = F(c, s32, 0x1C) - F(b, s32, 0x1C);
            Math_NormalizeVector(dir, dir);
            OuterProduct12(up, dir, side);
            Math_NormalizeVector(side, side);
            F(o, s16, 0x74) = -((side[0] * 1100) >> 12);
            F(o, s16, 0x76) = -((side[1] * 1100) >> 12);
            F(o, s16, 0x78) = -((side[2] * 1100) >> 12);
            F(o, s16, 0x7C) = (u32)(side[0] * 75) >> 10;
            F(o, s16, 0x7E) = (u32)(side[1] * 75) >> 10;
            F(o, s16, 0x80) = (u32)(side[2] * 75) >> 10;
        }
    }
}
