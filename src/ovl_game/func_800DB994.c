/** MuzzleFlash_Spawn @ 0x800DB994 (GAME.OVL) [confirmed]
 * Chooses among the 4 entries (stride 0x2c) the one already active for the same ship (+0) or the first free one;
 * +4=1 active, +6=0x14 (20 frames), +8/+0xa=0, 4 random angles 0..0xfff in +0xc..0x12, 4 random angular speeds
 * -50..0 in +0x14..0x1a, attachment position = Ship_GetHardpointPos(ship, index
 * *(DAT_8005bf04+DAT_80058dcc*0x1c0), +0x1c). Only caller Weapon_FireChargedEnhancedPolaron (800fa3a4).
 */
#include "common.h"

typedef struct {
    s32 owner;
    s16 active;
    s16 timer;
    s16 unk8;
    s16 unkA;
    s16 angle[4];
    s16 offset[4];
    s32 pos[4];
} MuzzleFlash;

typedef struct {
    s32 hardpoints;
    u8 pad[0x1BC];
} ShipDef;

s16 Math_RandRange(s32, s32);
void Ship_GetHardpointPos(s32, s32, void *);
extern s16 D_80058DCC;
extern ShipDef D_8005BF04[];
extern MuzzleFlash *D_8011E0FC;

void MuzzleFlash_Spawn(s32 owner) {
    MuzzleFlash *p;
    MuzzleFlash *end;
    MuzzleFlash *found;
    MuzzleFlash *q;
    s32 i;

    q = D_8011E0FC;
    found = 0;
    p = q;
    end = p + 4;
    do {
        if ((p->active != 0 && p->owner == owner) || (found == 0 && p->active == 0)) {
            found = p;
        }
        p++;
    } while ((s32)p < (s32)end);
    if (found != 0) {
        found->active = 1;
        found->timer = 0x14;
        found->owner = owner;
        found->unk8 = 0;
        found->unkA = 0;
        for (i = 0; i < 4; i++) {
            found->angle[i] = Math_RandRange(0, 0xFFF);
            found->offset[i] = Math_RandRange(-0x32, 0);
        }
        q = found;
        Ship_GetHardpointPos(owner, D_8005BF04[D_80058DCC].hardpoints, q->pos);
    }
}
