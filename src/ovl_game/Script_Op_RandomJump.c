#include "common.h"
/** Script_Op_RandomJump @ 0x8009EC58 (GAME.OVL) [confirmed]
 * Opcode 81 (entry 0x80116294). Operands: u8 n, u16 default, n x {u16 offset, u8 threshold, pad}; jumps to the
 * first branch with rand()%100 < threshold (CUMULATIVE thresholds: 60/80/100), otherwise default. 67 uses in 15
 * DSMs. Renamed only for the Script_Op_ convention.
 */

s32 rand();

s32 Script_Op_RandomJump(u8 **ctx, s32 arg1, s32 arg2) {
    u8 *script;
    u8 n;
    u8 *hi;
    u8 *entry;
    u32 roll;
    u16 target;

    script = *ctx;
    n = script[0];
    hi = script + 3;
    target = 0xFFFF;
    arg1 = rand(); arg1 %= 100;
    if (n-- != 0) {
        roll = (u8)arg1;
        do {} while (0);
        entry = script + 4;
        do {
            if (roll < entry[1]) {
                target = entry[0] | (*hi << 8);
                goto done;
            }
            entry += 4;
            hi += 4;
        } while (n-- != 0);
    }
done:
    do {} while (0);
    if (target == 0xFFFF) {
        do { target = (*ctx)[2] | ((*ctx)[1] << 8); } while (0);
    }
    *ctx += target - 1;
    return arg2;
}
