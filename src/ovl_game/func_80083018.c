/** Ship_GetNodeWorldPos @ 0x80083018 (GAME.OVL) [confirmed]
 * Read: ApplyMatrixLV(ship+0x10c, 8005c9c4[+0x160][node&0xff*0x3c+8]) + ship pos +0x14; caller Ai_UpdateAttack.
 */
#include "common.h"

void ApplyMatrixLV(void *m, void *in, void *out);
void Vec3_AddInPlace(void *dst, void *src);
struct NodeTable { u8 *p; s32 pad[24]; };
extern struct NodeTable D_8005C9C4[];

void Ship_GetNodeWorldPos(u8 *ship, u8 idx, s32 *out) {
    ApplyMatrixLV(ship + 0x10C, D_8005C9C4[*(s16 *)(ship + 0x160)].p + idx * 0x3C + 8, out);
    Vec3_AddInPlace(out, ship + 0x14);
}
