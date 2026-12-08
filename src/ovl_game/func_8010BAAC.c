#include "common.h"
/** Fx_SpawnSparks @ 0x8010BAAC (GAME.OVL) [confirmed]
 * Param (obj, N). Callers: Fx_SpawnShipExplosion and Player_Update. N halved (min 1) if 0x8011E104/0x8011E0E0 !=
 * 0. For each spark: d = normalize((obj pos - player pos 0x80115ED4)>>4) (with DAT_80058DCA == 2 and N even uses
 * player 2 0x80115ED8), r = random normalized vector, r = normalize(OuterProduct12(r,d)), i.e. perpendicular to
 * the line of sight, then Fx_SpawnSpark(obj,r). The reason for the cross product (sparks on the screen plane) is
 * a hypothesis.
 */

void Fx_SpawnSpark(void *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
s32 Math_RandRange(s32, s32);
void OuterProduct12(s32 *, s32 *, s32 *);
extern s16 D_80058DCA;
extern u8 *D_80115ED8;
extern u8 *D_80115ED4;
extern s32 D_8011E0E0;
extern s32 D_8011E104;

void Fx_SpawnSparks(u8 *src, s32 count) {
    s32 v[3];
    s32 d[3];
    s16 i;
    u8 *ref;

    if (D_8011E104 != 0 || D_8011E0E0 != 0) {
        count = count >> 1;
        if (count == 0) {
            count = 1;
        }
    }
    i = 0;
    if (count > 0) {
        do {
            if (D_80058DCA == 2 && !(count & 1)) {
                ref = D_80115ED8;
            } else {
                ref = D_80115ED4;
            }
            d[0] = (*(s32 *)(src + 0x14) - *(s32 *)(ref + 0x14)) >> 4;
            d[1] = (*(s32 *)(src + 0x18) - *(s32 *)(ref + 0x18)) >> 4;
            d[2] = (*(s32 *)(src + 0x1C) - *(s32 *)(ref + 0x1C)) >> 4;
            Math_NormalizeVector(d, d);
            v[0] = Math_RandRange(-0x1000, 0x1000);
            v[1] = Math_RandRange(-0x1000, 0x1000);
            v[2] = Math_RandRange(-0x1000, 0x1000);
            Math_NormalizeVector(v, v);
            OuterProduct12(v, d, v);
            Math_NormalizeVector(v, v);
            Fx_SpawnSpark(src, v);
            i = i + 1;
        } while (i < count);
    }
}
