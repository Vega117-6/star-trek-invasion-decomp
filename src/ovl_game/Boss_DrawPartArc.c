#include "common.h"
/** Boss_DrawPartArc @ 0x800FFB04 (GAME.OVL) [confirmed]
 * With probability 1/8 (xorshift 8005695C) and if Boss_IsPartAlive(i) and (j) draws Fx_DrawLightningBolt between
 * emitters i and j (array with stride 0x10); 10 calls in state 8 of Boss_Update with color 0xBB3388.
 */

extern s32 D_8005695C;
s32 Boss_IsPartAlive(void *boss, s32 part);
void Fx_DrawLightningBolt(void *a, void *b, s32 c, s32 d, s32 e, s32 f);

#define RAND() (D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5))

void Boss_DrawPartArc(void *boss, u8 *parts, s32 a, s32 b, s32 base) {
    if ((RAND() & 7) == 0 && Boss_IsPartAlive(boss, a) && Boss_IsPartAlive(boss, b)) {
        Fx_DrawLightningBolt(parts + a * 16, parts + b * 16, 8, 0x1FF, base + (RAND() & 0x7FFF), 0);
    }
}
