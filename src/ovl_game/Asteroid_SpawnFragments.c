#include "common.h"
/** Asteroid_SpawnFragments @ 0x800C5CE0 (GAME.OVL) [confirmed]
 * If da84+N+10<201 creates N type 2 nodes (+0x54=2) with speed param_3 +-25 percent, scale -4 or -3, life
 * +0x56=param_4, fast rotation +0x40..44 in 1000..3000 and +0x48=300; callers Asteroid_OnDestroyed,
 * Asteroid_OnHit and Proj_DefaultImpact.
 */

typedef struct Frag {
    u8 pad0[0x40];
    s16 vx;
    s16 vy;
    s16 vz;
    u8 pad46[2];
    s16 spin;
    u8 pad4A[2];
    s16 hp0;
    s16 hp1;
    u8 pad50[4];
    s16 mode;
    s16 owner;
} Frag;

extern Frag *Asteroid_Spawn(s32, s32, s32, s32, s32, s32);
extern s32 Math_RandRange(s32, s32);
extern s16 Math_RandRangeSigned(s32, s32);
extern s16 D_8011DA84;
extern signed short D_8011DA86;
extern signed short D_8011DAA8[];
extern s32 D_8005695C;

void Asteroid_SpawnFragments(s32 arg0, s32 count, s32 size, s32 owner, s32 kind) {
    s32 i;
    s32 pos;
    s32 type;
    Frag *f;

    if (D_8011DA84 + count + 10 < 201) {
        for (i = 0; i < count; i++) {
            pos = size + Math_RandRange(-size >> 2, size >> 2);
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            if (kind == 0x129) {
                type = D_8011DA86;
            } else {
                type = D_8011DAA8[Math_RandRange(0, 3)];
            }
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            f = Asteroid_Spawn(arg0, pos, 0, (D_8005695C & 1) - 4, 0, type);
            if (f != 0) {
                f->mode = 2;
                f->owner = owner;
                f->hp0 = 5;
                f->hp1 = 5;
                f->vx = Math_RandRangeSigned(1000, 3000);
                f->vy = Math_RandRangeSigned(1000, 3000);
                f->vz = Math_RandRangeSigned(1000, 3000);
                f->spin = 300;
            }
        }
    }
}
